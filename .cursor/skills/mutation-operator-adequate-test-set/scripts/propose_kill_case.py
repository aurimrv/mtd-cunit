#!/usr/bin/env python3
"""Ask an LLM for one scenario that can distinguish a mutant from the original."""

from __future__ import annotations

import json
import re
import sys
import time
from pathlib import Path
from typing import Any


class ProposalError(RuntimeError):
    """LLM replied, but the scenario could not be parsed. Carries generation time."""

    def __init__(self, message: str, generation_ms: float | None = None) -> None:
        super().__init__(message)
        self.generation_ms = generation_ms

sys.path.insert(0, str(Path(__file__).resolve().parent))
from inspect_mutant import inspect
from llm_client import chat_completion, completion_text, usage_report


def _coerce_call(call: str, calls: list[str]) -> str:
    if call in calls:
        return call
    found = [name for name in calls if re.search(rf"\b{re.escape(name)}\b", call)]
    if len(found) == 1:
        return found[0]
    return call

JSON_BLOCK_RE = re.compile(r"```(?:json)?\s*(\{.*?\})\s*```", re.S)


def _extract_json_object(text: str) -> dict[str, Any]:
    text = text.strip()
    m = JSON_BLOCK_RE.search(text)
    if m:
        text = m.group(1)
    else:
        start = text.find("{")
        end = text.rfind("}")
        if start >= 0 and end > start:
            text = text[start : end + 1]
    data = json.loads(text)
    if not isinstance(data, dict):
        raise ValueError("LLM JSON root must be an object")
    return data


def _original_source(program_dir: Path, function: str) -> str:
    # Prefer a .c file matching program name; fall back to first non-muta .c
    cands = sorted(program_dir.glob("*.c"))
    preferred = [
        p
        for p in cands
        if not p.name.startswith("muta")
        and not p.name.startswith("__")
        and "runner" not in p.name
    ]
    for path in preferred:
        try:
            text = path.read_text(encoding="utf-8", errors="replace")
        except OSError:
            continue
        if re.search(rf"\b{re.escape(function)}\s*\(", text):
            return text[:12000]
    if preferred:
        return preferred[0].read_text(encoding="utf-8", errors="replace")[:12000]
    return ""


def _mutant_source(program_dir: Path, session: str, mutant_id: int) -> str:
    for name in (f"muta{mutant_id}_{session}.c", f"muta{mutant_id}_{session}"):
        p = program_dir / name
        if p.exists():
            return p.read_text(encoding="utf-8", errors="replace")[:12000]
    return ""


def propose_kill_case(
    *,
    program_dir: Path,
    session: str,
    mutant_id: int,
    model: str,
    api_key: str,
    api_url: str,
    prior_failures: list[dict[str, Any]] | None = None,
) -> dict[str, Any]:
    insp = inspect(program_dir, session, mutant_id)
    if not insp.get("inspect_usable", True):
        raise RuntimeError(
            f"insufficient mutation context for mutant {mutant_id}: "
            f"{insp.get('inspect_error')}"
        )
    fn = insp.get("detected_function")
    if not fn:
        raise RuntimeError(f"no detected function for mutant {mutant_id}")
    calls = list(insp.get("calls") or [])
    if not calls:
        raise RuntimeError(f"scenario_dispatch.c has no callable functions in {program_dir}")

    signatures = list(insp.get("signatures") or [])
    get_on = insp.get("get_on") or ""
    op = insp.get("operator") or ""
    original = _original_source(program_dir, fn)
    mutated = _mutant_source(program_dir, session, mutant_id) or (
        insp.get("build_view") or ""
    )[:12000]

    prior = prior_failures or []
    system = (
        "You invent ONE scenario to kill a Proteum mutant. "
        "Reply with a single JSON object and no markdown. "
        'Keys: "steps" (array of {"call", "args", "bind"}), "observe" '
        '(array of channel names), "rationality" (string). '
        "steps[].call must be exactly one name from calls, not an extern declaration. "
        "args keys are the parameter names. "
        "int[] and double[] values are JSON arrays of numbers; char[] values are strings; "
        "a single char is a one-character string; scalars are numbers. "
        'A step may set "bind" to a name. That keeps a pointer returned by the call. '
        'Later steps pass that pointer as the string "@name". '
        "scenario_new_<Type> allocates a zeroed struct when the program does not return one; "
        "bind it and pass @name. "
        "A parameter named fname, filename, path, or file, in any case, is file contents, not a filesystem path. "
        "observe may contain only return, stdout, and stderr. "
        "A void function that takes one array reports that array on the return channel."
    )
    user = {
        "program": program_dir.name,
        "operator": op,
        "mutant_id": mutant_id,
        "function": fn,
        "calls": calls,
        "signatures": signatures,
        "observe_channels": ["return", "stdout", "stderr"],
        "get_on": get_on,
        "original_source": original,
        "mutated_source": mutated,
        "prior_failed_scenarios": prior,
        "instructions": (
            "Reach Get on: and make original vs mutant differ on a channel in observe. "
            "Use several steps when a later call needs a pointer or array built by an earlier call. "
            "Bind pointer results and pass them as @name. "
            "Do not repeat prior_failed_scenarios."
        ),
    }
    started = time.perf_counter()
    resp = chat_completion(
        api_url=api_url,
        api_key=api_key,
        model=model,
        messages=[
            {"role": "system", "content": system},
            {"role": "user", "content": json.dumps(user, ensure_ascii=False)},
        ],
    )
    generation_ms = (time.perf_counter() - started) * 1000.0
    try:
        text = completion_text(resp)
        tokens, cost = usage_report(resp, api_url=api_url, api_key=api_key)
        parsed = _extract_json_object(text)
        steps = parsed.get("steps")
        observe = parsed.get("observe")
        if not isinstance(steps, list) or not steps:
            raise ProposalError("LLM JSON missing steps", generation_ms)
        for step in steps:
            if isinstance(step, dict) and isinstance(step.get("call"), str):
                step["call"] = _coerce_call(step["call"], calls)
        if not isinstance(observe, list) or not observe:
            raise ProposalError("LLM JSON missing observe", generation_ms)
    except ProposalError:
        raise
    except (RuntimeError, ValueError, json.JSONDecodeError) as exc:
        raise ProposalError(str(exc), generation_ms) from exc
    rationality = str(parsed.get("rationality") or "").strip()
    if not rationality:
        rationality = f"Scenario aimed at Get on: `{get_on}`"

    return {
        "function": fn,
        "scenario": {"steps": steps, "observe": observe},
        "rationality": rationality,
        "llm_name": model,
        "tokens": tokens,
        "cost_usd": cost,
        "generation_ms": generation_ms,
        "inspection": {
            "detected_function": fn,
            "get_on": get_on,
            "operator": op,
        },
    }


def propose_equivalence_rationality(
    *,
    program_dir: Path,
    session: str,
    mutant_id: int,
    model: str,
    api_key: str,
    api_url: str,
    prior_failures: list[dict[str, Any]],
) -> dict[str, Any]:
    insp = inspect(program_dir, session, mutant_id)
    fn = insp.get("detected_function") or "unknown"
    get_on = insp.get("get_on") or ""
    op = insp.get("operator") or ""
    original = _original_source(program_dir, fn)
    mutated = _mutant_source(program_dir, session, mutant_id) or (
        insp.get("build_view") or ""
    )[:8000]
    system = (
        "You explain why a Proteum mutant may be a possible equivalent under "
        "the scenario runner (return, stdout, stderr). Write 4–8 sentences covering: what changed "
        "(Get on:), why observable behaviour may match, what was tried, and "
        "residual doubt. Do NOT say only that it survived N attempts."
    )
    user = {
        "program": program_dir.name,
        "operator": op,
        "mutant_id": mutant_id,
        "function": fn,
        "get_on": get_on,
        "original_source": original[:6000],
        "mutated_source": mutated[:6000],
        "failed_attempts": prior_failures,
    }
    resp = chat_completion(
        api_url=api_url,
        api_key=api_key,
        model=model,
        messages=[
            {"role": "system", "content": system},
            {"role": "user", "content": json.dumps(user, ensure_ascii=False)},
        ],
    )
    tokens, cost = usage_report(resp, api_url=api_url, api_key=api_key)
    return {
        "text": completion_text(resp).strip(),
        "tokens": tokens,
        "cost_usd": cost,
    }
