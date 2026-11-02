#!/usr/bin/env bash
# Remove Proteum sessions and generated scenarios. --programs-file selects
# every listed program. --program selects one program and ignores the file.
# Program sources, scenario_dispatch.c, compile lines, and the T001 example
# are kept.

set -euo pipefail

PROGRAMS_DIR=""
PROGRAMS_FILE=""
ONLY_PROGRAM=""

usage() {
  cat <<EOF
Usage: clean-programs.sh \\
         --programs-dir <path> \\
         (--programs-file <path> | --program <name>)

  --programs-dir    Root directory of programs under test
  --programs-file   Program directory names, one per line
  --program         Clean only this program. When set, --programs-file is ignored.

For each selected name PROG, this removes the same artifacts as a from-scratch
reset: mutants/, runner, runner_instr, S_PROG.*, __PROG*, muta*_S_PROG,
mutants.txt, script-*, report-*, testset_*.txt, leftover
equivalents_*.txt in the program root, and generated scenarios.
scenarios/T001.* and golden/T001.trace are kept. testset.txt is emptied.
EOF
}

while [ "$#" -gt 0 ]; do
  case "$1" in
    --programs-dir)
      [ "$#" -ge 2 ] || { echo "error: --programs-dir requires a value" >&2; exit 1; }
      PROGRAMS_DIR=$2
      shift 2
      ;;
    --programs-file)
      [ "$#" -ge 2 ] || { echo "error: --programs-file requires a value" >&2; exit 1; }
      PROGRAMS_FILE=$2
      shift 2
      ;;
    --program)
      [ "$#" -ge 2 ] || { echo "error: --program requires a value" >&2; exit 1; }
      ONLY_PROGRAM=$2
      shift 2
      ;;
    -h|--help)
      usage
      exit 0
      ;;
    *)
      echo "error: unknown argument: $1" >&2
      usage
      exit 1
      ;;
  esac
done

if [ -z "$PROGRAMS_DIR" ]; then
  echo "error: --programs-dir is required" >&2
  usage
  exit 1
fi
if [ -z "$ONLY_PROGRAM" ] && [ -z "$PROGRAMS_FILE" ]; then
  echo "error: --programs-file or --program is required" >&2
  usage
  exit 1
fi
if [ ! -d "$PROGRAMS_DIR" ]; then
  echo "error: programs directory not found: $PROGRAMS_DIR" >&2
  exit 1
fi
if [ -z "$ONLY_PROGRAM" ] && [ ! -f "$PROGRAMS_FILE" ]; then
  echo "error: programs file not found: $PROGRAMS_FILE" >&2
  exit 1
fi

PROGRAMS_DIR="$(cd "$PROGRAMS_DIR" && pwd)"

clean_one() {
  local prog_dir=$1
  local name=$2
  rm -rf "$prog_dir/mutants" "$prog_dir/runner" "$prog_dir/runner_instr"
  rm -f "$prog_dir"/S_"${name}".* \
        "$prog_dir"/__"${name}"* \
        "$prog_dir"/muta*_S_"${name}" \
        "$prog_dir"/muta*_S_"${name}".c \
        "$prog_dir"/mutants.txt \
        "$prog_dir"/script-* \
        "$prog_dir"/report-* \
        "$prog_dir"/testset_*.txt \
        "$prog_dir"/equivalents_*.txt
  if [ -d "$prog_dir/scenarios" ]; then
    find "$prog_dir/scenarios" -type f ! -name 'T001.*' -delete
  fi
  if [ -d "$prog_dir/golden" ]; then
    find "$prog_dir/golden" -type f ! -name 'T001.trace' -delete
  fi
  : > "$prog_dir/testset.txt"
}

PROG_LINES=()
if [ -n "$ONLY_PROGRAM" ]; then
  PROG_LINES=("$ONLY_PROGRAM")
else
  mapfile -t PROG_LINES <"$PROGRAMS_FILE"
fi
cleaned=0
for raw in "${PROG_LINES[@]}"; do
  name="${raw%%#*}"
  name="$(echo "$name" | tr -d '[:space:]')"
  [ -z "$name" ] && continue
  case "$name" in
    *[!A-Za-z0-9._-]*)
      echo "error: invalid program name: $name" >&2
      exit 1
      ;;
  esac
  prog_dir="${PROGRAMS_DIR}/${name}"
  if [ ! -d "$prog_dir" ]; then
    echo "error: program directory not found: $prog_dir" >&2
    exit 1
  fi
  clean_one "$prog_dir" "$name"
  echo "cleaned $name"
  cleaned=$((cleaned + 1))
done

echo "Done: ${cleaned} program(s) in ${PROGRAMS_DIR}"
