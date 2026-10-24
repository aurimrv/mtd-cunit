#!/usr/bin/env python3
"""Minimal OpenAI-compatible chat completions client (API_URLS + API_KEYS)."""

from __future__ import annotations

import json
import urllib.error
import urllib.parse
import urllib.request
from typing import Any


def chat_completion(
    *,
    api_url: str,
    api_key: str,
    model: str,
    messages: list[dict[str, str]],
    temperature: float = 0.2,
    timeout_s: float = 120.0,
) -> dict[str, Any]:
    """
    POST {api_url}/chat/completions (api_url may already end with /v1).
    Returns parsed JSON; raises RuntimeError on HTTP/parse failure.
    """
    base = api_url.rstrip("/")
    if base.endswith("/chat/completions"):
        url = base
    else:
        url = f"{base}/chat/completions"

    body: dict[str, Any] = {
        "model": model,
        "messages": messages,
        "temperature": temperature,
    }
    # OpenRouter returns prompt/completion cost only when accounting is requested.
    if "openrouter.ai" in base:
        body["usage"] = {"include": True}
    data = json.dumps(body).encode("utf-8")
    req = urllib.request.Request(
        url,
        data=data,
        method="POST",
        headers={
            "Content-Type": "application/json",
            "Authorization": f"Bearer {api_key}",
        },
    )
    try:
        with urllib.request.urlopen(req, timeout=timeout_s) as resp:
            raw = resp.read().decode("utf-8", errors="replace")
    except urllib.error.HTTPError as exc:
        err_body = exc.read().decode("utf-8", errors="replace")[:800]
        raise RuntimeError(f"LLM HTTP {exc.code} from {url}: {err_body}") from exc
    except urllib.error.URLError as exc:
        raise RuntimeError(f"LLM request failed for {url}: {exc}") from exc

    try:
        parsed = json.loads(raw)
    except json.JSONDecodeError as exc:
        raise RuntimeError(f"LLM returned non-JSON: {raw[:400]}") from exc
    return parsed


def completion_text(response: dict[str, Any]) -> str:
    choices = response.get("choices") or []
    if not choices:
        raise RuntimeError(f"LLM response missing choices: {response!r}"[:500])
    msg = choices[0].get("message") or {}
    content = msg.get("content")
    if not isinstance(content, str) or not content.strip():
        raise RuntimeError("LLM response missing message.content")
    return content


def _num(value: Any) -> int | float | None:
    if isinstance(value, bool) or value is None:
        return None
    if isinstance(value, (int, float)):
        return value
    try:
        return float(value)
    except (TypeError, ValueError):
        return None


def _api_base(api_url: str) -> str:
    base = api_url.rstrip("/")
    suffix = "/chat/completions"
    if base.endswith(suffix):
        base = base[: -len(suffix)]
    return base


def _fetch_generation(api_url: str, api_key: str, generation_id: str) -> dict[str, Any]:
    """OpenRouter generation record. Used when the completion omits cost."""
    url = f"{_api_base(api_url)}/generation?id={urllib.parse.quote(generation_id)}"
    req = urllib.request.Request(
        url,
        method="GET",
        headers={"Authorization": f"Bearer {api_key}"},
    )
    try:
        with urllib.request.urlopen(req, timeout=30) as resp:
            raw = resp.read().decode("utf-8", errors="replace")
    except (urllib.error.HTTPError, urllib.error.URLError, TimeoutError):
        return {}
    try:
        parsed = json.loads(raw)
    except json.JSONDecodeError:
        return {}
    data = parsed.get("data") if isinstance(parsed, dict) else None
    return data if isinstance(data, dict) else {}


def _tokens_from_usage(usage: dict[str, Any]) -> dict[str, Any]:
    prompt_details = usage.get("prompt_tokens_details") or {}
    completion_details = usage.get("completion_tokens_details") or {}
    prompt = _num(usage.get("prompt_tokens"))
    completion = _num(usage.get("completion_tokens"))
    if prompt is None:
        prompt = _num(usage.get("native_tokens_prompt"))
    if prompt is None:
        prompt = _num(usage.get("tokens_prompt"))
    if completion is None:
        completion = _num(usage.get("native_tokens_completion"))
    if completion is None:
        completion = _num(usage.get("tokens_completion"))
    total = _num(usage.get("total_tokens"))
    if total is None and prompt is not None and completion is not None:
        total = prompt + completion
    cached = _num(prompt_details.get("cached_tokens"))
    if cached is None:
        cached = _num(usage.get("native_tokens_cached"))
    reasoning = _num(completion_details.get("reasoning_tokens"))
    if reasoning is None:
        reasoning = _num(usage.get("native_tokens_reasoning"))
    if prompt is None and completion is None and total is None:
        return {
            "input": None,
            "output": None,
            "total": None,
            "cached": None,
            "reasoning": None,
            "source": "unavailable",
        }
    return {
        "input": prompt,
        "output": completion,
        "total": total,
        "cached": cached,
        "reasoning": reasoning,
        "source": "provider",
    }


def _cost_from_usage(usage: dict[str, Any]) -> dict[str, Any]:
    details = usage.get("cost_details") or {}
    total = _num(usage.get("cost"))
    if total is None:
        total = _num(usage.get("total_cost"))
    prompt_cost = _num(details.get("upstream_inference_prompt_cost"))
    completion_cost = _num(details.get("upstream_inference_completions_cost"))
    if total is None and prompt_cost is None and completion_cost is None:
        return {"input": None, "output": None, "total": None, "source": "unavailable"}
    return {
        "input": prompt_cost,
        "output": completion_cost,
        "total": total,
        "source": "provider",
    }


def usage_report(
    response: dict[str, Any],
    *,
    api_url: str,
    api_key: str,
) -> tuple[dict[str, Any], dict[str, Any]]:
    """Token and USD cost records from one chat completion."""
    usage = dict(response.get("usage") or {})
    if _num(usage.get("cost")) is None and _num(usage.get("total_cost")) is None:
        generation_id = response.get("id")
        if isinstance(generation_id, str) and generation_id:
            extra = _fetch_generation(api_url, api_key, generation_id)
            for key, value in extra.items():
                usage.setdefault(key, value)
    return _tokens_from_usage(usage), _cost_from_usage(usage)


def usage_tokens(response: dict[str, Any]) -> dict[str, Any]:
    usage = response.get("usage") or {}
    return _tokens_from_usage(usage if isinstance(usage, dict) else {})
