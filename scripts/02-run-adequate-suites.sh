#!/usr/bin/env bash
# Run operator-adequate suites for each program listed in --programs-file.
#
# Requires repo-root .env with LLM_GEN_MODELS, API_KEYS, API_URLS
# (see .env.example). Each model entry is one kill attempt per mutant.
# Tests are kept only when they kill the target; otherwise rolled back.
# A kept test is then run on the other live mutants of that operator.
set -euo pipefail

log() {
  printf '%s %s\n' "$(date --rfc-3339=ns | tr ' ' T)" "$*"
}

ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
PROGRAMS_DIR=""
PROGRAMS_FILE=""
PROJECT=""
OPS_LIST="${ROOT}/scripts/unit-operators-list.txt"
SKILL="${ROOT}/.cursor/skills/mutation-operator-adequate-test-set/scripts"

usage() {
  cat <<EOF
Usage: 02-run-adequate-suites.sh \\
         --programs-dir <path> \\
         --programs-file <path> \\
         [--project <name>] \\
         [--operators-list <path>]

--project selects one name from --programs-file. The other names are not run.

Requires .env (or DOTENV_PATH) with:
  LLM_GEN_MODELS, API_KEYS, API_URLS [, LLM_EQUIV_MODEL]
EOF
}

while [ "$#" -gt 0 ]; do
  case "$1" in
    --programs-dir)
      PROGRAMS_DIR=$2; shift 2 ;;
    --programs-file)
      PROGRAMS_FILE=$2; shift 2 ;;
    --project)
      PROJECT=$2; shift 2 ;;
    --operators-list)
      OPS_LIST=$2; shift 2 ;;
    -h|--help)
      usage; exit 0 ;;
    *)
      echo "error: unknown argument: $1" >&2
      usage
      exit 1
      ;;
  esac
done

if [ -z "$PROGRAMS_DIR" ] || [ -z "$PROGRAMS_FILE" ]; then
  echo "error: --programs-dir and --programs-file are required" >&2
  usage
  exit 1
fi

if [ ! -f "${ROOT}/.env" ] && [ -z "${DOTENV_PATH:-}" ]; then
  echo "error: missing ${ROOT}/.env (copy from .env.example)" >&2
  exit 1
fi

export PATH="${PROTEUMIMHOME:-/home/auri/Documents/testingtools/ProteumIM64/bin}:${PATH}"
export DOTENV_PATH="${DOTENV_PATH:-${ROOT}/.env}"
PROGRAMS_DIR="$(cd "$PROGRAMS_DIR" && pwd)"

mapfile -t PROG_LINES <"$PROGRAMS_FILE"
matched=0
for raw in "${PROG_LINES[@]}"; do
  PROG="${raw%%#*}"
  PROG="$(echo "$PROG" | tr -d '[:space:]')"
  [ -z "$PROG" ] && continue
  if [ -n "$PROJECT" ] && [ "$PROG" != "$PROJECT" ]; then
    continue
  fi
  matched=1

  PROG_DIR="${PROGRAMS_DIR}/${PROG}"
  SESSION="S_${PROG}"
  LOG_DIR="${PROG_DIR}/mutants/adequate-run-logs"
  mkdir -p "$LOG_DIR"

  log "########## PROGRAM ${PROG} ##########"
  log "Ordering alive mutant lists..."
  printf '%s\n' "$PROG" >"${LOG_DIR}/programs.txt"
  "${ROOT}/scripts/01-ordering-alive-mutants.sh" \
    --programs-dir "$PROGRAMS_DIR" \
    --programs-file "${LOG_DIR}/programs.txt" \
    --order ascending \
    --operators-list "$OPS_LIST"

  cd "$PROG_DIR"
  bash -c "$(cat compile_cunit.txt)"
  bash compile_cunit_instrum.txt

  mapfile -t OP_LINES <"$OPS_LIST"
  for line in "${OP_LINES[@]}"; do
    line="${line%%#*}"
    line="$(echo "$line" | tr -d '[:space:]')"
    [ -z "$line" ] && continue
    case "$line" in
      *,*) ;;
      *) continue ;;
    esac
    code="${line%%,*}"
    op="${line#*,}"
    case "$code" in
      ''|*[!0-9]*) continue ;;
    esac
    alive_file="${PROG_DIR}/mutants/${op}.txt"
    [ -f "$alive_file" ] || continue
    n="$(grep -c '^[0-9]' "$alive_file" 2>/dev/null || true)"
    n="$(echo "$n" | head -n1 | tr -d '[:space:]')"
    if [ -z "$n" ] || [ "$n" -eq 0 ]; then
      if [ -f "${PROG_DIR}/mutants/${op}_execution_status.json" ]; then
        log "SKIP ${PROG}/${op} (no alive; status exists)"
      else
        log "SKIP ${PROG}/${op} (no mutants)"
      fi
      continue
    fi
    log "===== START ${PROG}/${op} (alive=${n}) ====="
    python3 "${SKILL}/run_operator.py" \
      --program-dir "$PROG_DIR" \
      --operator "$op" \
      --session "$SESSION" \
      --dotenv-dir "$ROOT" \
      --skip-if-done \
      </dev/null \
      2>&1 | tee "${LOG_DIR}/${op}.log"
    log "===== END ${PROG}/${op} ====="
    python3 "${SKILL}/summarize_status.py" --program-dir "$PROG_DIR" </dev/null >/dev/null || true
  done

  python3 "${SKILL}/summarize_status.py" --program-dir "$PROG_DIR"
  log "Done ${PROG}. Summary: ${PROG_DIR}/mutants/adequate-suite-summary.json"
done

if [ -n "$PROJECT" ] && [ "$matched" -eq 0 ]; then
  echo "error: ${PROJECT} is not listed in ${PROGRAMS_FILE}" >&2
  exit 1
fi
