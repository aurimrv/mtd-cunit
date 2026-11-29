#!/bin/bash

#####################################################################
# run_original_programs_anomalous.sh
#   <projects root directory> <file with directory names to be tested>
#   [<data-flow operators list>]
#
# Example:
#   run_original_programs_anomalous.sh ../programs-original-c99-delamaro \
#       ../programs-original-c99-delamaro/files.txt
#
# Runs Proteum/IM on the original (Delamaro) programs, as
# run_orginal_programs.sh does, and adds the data-flow anomaly step of
# 03-mark-dataflow-anomalous.sh right after mutant generation.
#
# Per program, the following files are written:
#   anomalous.txt              ids of mutants flagged by gcc or clang
#                              (one per line, all operators together)
#   script-anomaly.out         per-mutant log: which compiler flagged it
#   tc-imported.txt            test cases imported into the session
#   alive.txt                  mutants still alive after the test set
#
# Only operators in dataflow-operators-list.txt are checked. Equivalent
# mutants are not marked.
#####################################################################

set -uo pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"

if [ "$#" -lt 2 ] || [ "$#" -gt 3 ]; then
  echo "Usage: run_original_programs_anomalous.sh <projects root directory> <file with directory names to be tested> [<data-flow operators list>]"
  exit 1
fi

if [ ! -d "$1" ]; then
  echo "error: projects root directory not found: $1" >&2
  exit 1
fi
if [ ! -f "$2" ]; then
  echo "error: programs file not found: $2" >&2
  exit 1
fi

# Absolute paths: the loop cds into each program, and a relative path
# would be resolved from inside the previous one.
EXPER_HOME="$(cd "$1" && pwd)"
FILES="$(cd "$(dirname "$2")" && pwd)/$(basename "$2")"
DF_OPS_LIST="${3:-${SCRIPT_DIR}/dataflow-operators-list.txt}"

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

# exemuta needs a TTY (tcgetattr).
run_exemuta() {
  script -q -e -c "exemuta -exec -v . -trace $1" /dev/null
}

# Builds every data-flow operator mutant and compiles it with gcc and clang.
# A mutant flagged by either compiler is recorded in anomalous.txt and
# marked with muta -anomalous.
mark_anomalous() {
  local prog=$1 session=$2
  local inventory mid op src obj detected gcc_log clang_log

  : > anomalous.txt
  : > script-anomaly.out
  inventory=$(mktemp)
  muta -l "$session" > mutants.txt 2>&1
  awk '
    match($0, /^MUTANT # ([0-9]+)/, m) { cur = m[1]; next }
    match($0, /Operator: [0-9]+ \(([^)]+)\)/, a) { print cur, a[1] }
  ' mutants.txt > "$inventory"

  while read -r mid op <&3; do
    [ -z "${mid:-}" ] && continue
    [ -n "${DF_OP[$op]+x}" ] || continue

    src="muta${mid}_${session}.c"
    obj="muta${mid}_${session}.o"
    exemuta -build-one -x "$mid" "$session" >/dev/null 2>&1
    if [ ! -f "$src" ]; then
      echo "error: $prog mutant $mid: exemuta -build-one did not create $src" >&2
      rm -f "$inventory"
      return 1
    fi

    detected=no
    gcc_log=$(mktemp)
    clang_log=$(mktemp)
    gcc "${gcc_flags[@]}" "$src" -o "$obj" >"$gcc_log" 2>&1 || true
    if grep -q "uninitialized" "$gcc_log"; then
      detected=gcc
    fi
    clang "${clang_flags[@]}" "$src" -o "$obj" >"$clang_log" 2>&1 || true
    if grep -q "uninitialized" "$clang_log"; then
      if [ "$detected" = gcc ]; then
        detected=both
      else
        detected=clang
      fi
    fi
    rm -f "$gcc_log" "$clang_log" "$src" "$obj"
    echo "$src: $op $detected" >> script-anomaly.out

    if [ "$detected" != no ]; then
      muta -anomalous -x "$mid" "$session" >> script-anomaly.out 2>&1
      echo "$mid" >> anomalous.txt
      echo "anomalous $prog $op #$mid ($detected)"
    fi
  done 3< "$inventory"
  rm -f "$inventory"
}

for PROG in $(cat "$FILES")
do
   SESSION=S_$PROG

   if [ ! -d "$EXPER_HOME/$PROG" ]; then
      echo "error: program directory not found: $EXPER_HOME/$PROG" >&2
      exit 1
   fi
   cd "$EXPER_HOME/$PROG"
   echo "=== $PROG ==="

   # Compiling the source code
   compilation=$(cat compile.txt)
   if ! $compilation; then
      echo "error: $PROG does not compile with compile.txt" >&2
      exit 1
   fi

   # Creating the test session
   test-new -S $PROG -E $PROG -C "$compilation" $SESSION

   # Creating the instrumented version
   instrum -EE $SESSION __${PROG}

   # Compiling the instrumented code
   gcc __${PROG}_inst.c __${PROG}_pp.c driver.c -o ${PROG}_inst -w -lm -I$PROTEUMIMHOME

   # Generating the unit mutants
   functions=$(cat functions.txt | awk '{printf("-unit %s ", $1)}')
   muta-gen $functions -u- 1.0 0 $SESSION

   # Detecting data-flow anomalies (all mutants are still alive here)
   if ! mark_anomalous "$PROG" "$SESSION"; then
      exit 1
   fi
   echo "$PROG: $(wc -l < anomalous.txt) anomalous mutants"

   # Initial report
   run_exemuta $SESSION
   report -tcase -S ${PROG}_initial $SESSION

   # Importing the test cases
   while IFS= read -r param <&3 || [ -n "${param:-}" ]; do
      echo "tcase-add -p $param -EE ${PROG}_inst -trace $SESSION"
      # tcase needs a TTY (tcgetattr), so it runs under script.
      script -q -e -c "tcase-add -p $(printf '%q' "$param") -EE ${PROG}_inst -trace $SESSION" /dev/null
   done 3< testset.txt
   # script writes CRLF line endings; strip the CR.
   script -q -e -c "tcase -l $SESSION" /dev/null 2>&1 | tr -d '\r' > tc-imported.txt

   # Running the mutants
   run_exemuta $SESSION

   # Final report
   report -tcase -S ${PROG}_final $SESSION

   # Mutants still alive after the test set
   muta -l $SESSION | info-muta -alive > alive.txt
done
