#!/bin/bash

#####################################################################
# 03-mark-dataflow-anomalous.sh
#   --programs-dir <path> --programs-file <path>
#
# Post-process existing Proteum sessions. Mutants of operators listed in
# dataflow-operators-list.txt are built with exemuta -build-one and
# compiled with the uninitialized checks. A hit is recorded in
# mutants/<OP>_anomalous.txt and marked with muta -anomalous. Alive lists
# (mutants/<OP>.txt) are left as they are. Mutant .c and .o files are
# removed. Trap operators are not in the list.
#
# muta -anomalous changes only mutants whose Proteum status is Alive.
# Dead and Equivalent mutants are still recorded in the file.
#####################################################################

set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
PROGRAMS_DIR=""
PROGRAMS_FILE=""
DF_OPS_LIST="${SCRIPT_DIR}/dataflow-operators-list.txt"

usage() {
  cat <<EOF
Usage: 03-mark-dataflow-anomalous.sh \\
         --programs-dir <path> \\
         --programs-file <path> \\
         [--dataflow-operators <path>]

  --programs-dir         Root directory of programs under test
  --programs-file        File listing program directory names (one per line)
  --dataflow-operators   Operators checked for an undefined use
                         (default: scripts/dataflow-operators-list.txt)

Each program must already have a Proteum session (S_<name>.IND).
An id already present in mutants/<OP>_anomalous.txt is skipped, so a
stopped run can be started again.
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
    --dataflow-operators)
      [ "$#" -ge 2 ] || { echo "error: --dataflow-operators requires a value" >&2; exit 1; }
      DF_OPS_LIST=$2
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

if [ -z "$PROGRAMS_DIR" ] || [ -z "$PROGRAMS_FILE" ]; then
  echo "error: --programs-dir and --programs-file are required" >&2
  usage
  exit 1
fi
if [ ! -d "$PROGRAMS_DIR" ]; then
  echo "error: programs directory not found: $PROGRAMS_DIR" >&2
  exit 1
fi
if [ ! -f "$PROGRAMS_FILE" ]; then
  echo "error: programs file not found: $PROGRAMS_FILE" >&2
  exit 1
fi

EXPER_HOME="$(cd "$PROGRAMS_DIR" && pwd)"

if [ ! -f "$DF_OPS_LIST" ]; then
  echo "error: data-flow operator list not found: $DF_OPS_LIST" >&2
  exit 1
fi
declare -A DF_OP=()
while IFS= read -r line || [ -n "${line:-}" ]; do
  line="${line%%#*}"
  line="$(echo "$line" | tr -d '[:space:]')"
  [ -z "$line" ] && continue
  acronym="${line##*,}"
  [ -z "$acronym" ] && continue
  DF_OP["$acronym"]=1
done < "$DF_OPS_LIST"

gcc_flags=(
  -c -O1 -Wall
  -Werror=uninitialized -Werror=maybe-uninitialized
  -Wno-implicit-int -Wno-builtin-declaration-mismatch
)
clang_flags=(
  -c -std=gnu89
  -Wuninitialized -Wconditional-uninitialized
  -Werror=uninitialized -Werror=sometimes-uninitialized
  -Werror=conditional-uninitialized
  -Wno-incompatible-library-redeclaration
)

while IFS= read -r raw || [ -n "${raw:-}" ]; do
  prog="${raw%%#*}"
  prog="$(echo "$prog" | tr -d '[:space:]')"
  [ -z "$prog" ] && continue

  session="S_${prog}"
  prog_dir="${EXPER_HOME}/${prog}"
  if [ ! -d "$prog_dir" ]; then
    echo "error: program directory not found: $prog_dir" >&2
    exit 1
  fi
  if [ ! -f "$prog_dir/${session}.IND" ]; then
    echo "error: $prog has no Proteum session ($session.IND)" >&2
    exit 1
  fi

  cd "$prog_dir"
  echo "anomaly post-process $prog"
  : > script-anomaly-post.out
  inventory=$(mktemp)
  muta -l "$session" > mutants.txt
  awk '
    match($0, /^MUTANT # ([0-9]+)/, m) { cur = m[1]; status = ""; next }
    match($0, /Status ([A-Za-z]+)/, s) { status = s[1]; next }
    match($0, /Operator: [0-9]+ \(([^)]+)\)/, a) {
      print cur, a[1], status
    }
  ' mutants.txt > "$inventory"

  while read -r mid op status; do
    [ -z "${mid:-}" ] && continue
    if [ -z "${DF_OP[$op]+x}" ]; then
      continue
    fi
    anom_file="mutants/${op}_anomalous.txt"
    mkdir -p mutants
    if [ -f "$anom_file" ] && grep -qx "$mid" "$anom_file"; then
      echo "skip $prog $op #$mid (already recorded)" >> script-anomaly-post.out
      continue
    fi

    src="muta${mid}_${session}.c"
    obj="muta${mid}_${session}.o"
    exemuta -build-one -x "$mid" "$session" >/dev/null
    if [ ! -f "$src" ]; then
      echo "error: $prog mutant $mid: exemuta -build-one did not create $src" >&2
      rm -f "$inventory"
      exit 1
    fi

    detected=no
    gcc_log=$(mktemp)
    clang_log=$(mktemp)
    gcc "${gcc_flags[@]}" "$src" >"$gcc_log" 2>&1 || true
    if grep -q "uninitialized" "$gcc_log"; then
      detected=gcc
    fi
    clang "${clang_flags[@]}" "$src" >"$clang_log" 2>&1 || true
    if grep -q "uninitialized" "$clang_log"; then
      if [ "$detected" = gcc ]; then
        detected=both
      else
        detected=clang
      fi
    fi
    rm -f "$gcc_log" "$clang_log" "$src" "$obj"
    echo "$src: $detected status=$status" >> script-anomaly-post.out
    if [ "$detected" = no ]; then
      continue
    fi

    muta -anomalous -x "$mid" "$session" >> script-anomaly-post.out 2>&1
    echo "$mid" >> "$anom_file"
    echo "anomalous $prog $op #$mid ($detected, was $status)"
  done < "$inventory"
  rm -f "$inventory"
done < "$PROGRAMS_FILE"
