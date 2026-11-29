# programs-original-c99-delamaro

These are Delamaro's original experiment programs, each with its original harness: `main()`, `driver.c`, `testset.txt`, `inputs/`, `compile.txt`, `functions.txt`, and the `equivalent_*`/`minimal_*` mutant lists. The program functions have been replaced by the C99-conformant versions from `programs-c99-clean`.

Sources:

- **Original (A):** `~/Documents/testingtools/programas/delamaro-c/clean-programs` (never modified).
- **C99 functions (B):** `~/Documents/LaTeX/unpublished/mtd-cunit/programs-c99-clean`. This folder was modified only by 3 additive forward prototypes, with the owner's approval (see "GCC 14+ compatibility changes").

## Method

For each of the 39 programs:

1. A's program folder was copied, except editor/mutant backups (`*~`).
2. `<program>.c` was replaced by B's `<program>.c`, taken verbatim. Its function logic was not edited.
3. Every header `B` ships (`*.h`) replaced the header of the same name.
4. A's `main()` was extracted verbatim (brace-matched) from A's `<program>.c` and appended at the end of the new file, under the comment `main() kept verbatim from the original Delamaro program`.
5. When A's `main()`/`driver.c` depend on something B no longer provides, a minimal shim was added and marked `merge shim`. Shims appear in a glue block before `main()`, in a header, or, in two cases only, in `driver.c`.
6. In every other program, `driver.c` was byte-identical to A at merge time. The later GCC 14+ compatibility changes add declarations to 11 `driver.c` files (see below).

A function prototype comparison (from `gcc -aux-info`) found only a few interface changes in B: `static` became extern, `int` returns became `void`, and `stack_link`, `byebye(...)`, and the `date-plus` functions changed. Only `date-plus` changed in a way that matters to the driver.

## Building

- `compile.txt` is A's original command plus `-std=c99`, i.e. `gcc -std=c99 <sources> -o <program> -w -lm`. Gaussian also has `-D_XOPEN_SOURCE=600`, because strict C99 headers do not define `M_PI`. `-std=c99` is explicit because GCC 15 defaults to C23, which rejects `typedef int bool` in the B code of tcas, replace, and totinfo.
- `compile_c99.txt` is `gcc -std=c99 -Wall -Wextra -pedantic <sources> -o <program> -lm`, with `-D_XOPEN_SOURCE=600` for Gaussian.

## GCC 14+ compatibility changes (2026-11-13)

GCC 14 and newer reject implicit function declarations and implicit `int` by default. Before these changes, 35 of the 39 programs failed under GCC 14 defaults, with 101 errors. All of them came from the verbatim original `main()`/`driver.c`, except 3 from B's code. The owner approved the following changes, which make every program compile without `-fpermissive`. Every added block is marked with the comment `gcc14 fix`.

**Required changes (purely additive, behavior-preserving):**

1. **`<program>.c` above `main()`:** added `#include <stdlib.h>` (`atoi`/`atol`, 21 programs) and/or `#include <string.h>` (`strcmp`, 7 programs). Also added a `driver()` prototype copied from the definition in `driver.c` (16 programs).
2. **Old-style `main(argc, argv) int argc; char *argv[];` with implicit `int` (9 programs):** rewritten as `int main(int argc, char *argv[])`. Affected: print_tokens, print_tokens2, replace, schedule, schedule2, tcas, totinfo, trashAndTakeOut, UnixCal.
3. **Stack:** `main()` called the 3-parameter `driver()` with 1 argument. The call is now `driver(atoi(argv[1]), argc, argv);`. The driver never reads `argc`/`argv`.
4. **`driver.c` (11 programs):** added `#include <stdlib.h>` (7 programs) and prototypes matching the C99 signatures of the program functions the driver calls (8 programs, 22 prototypes). Affected: boundedQueue, Calculation, MergeSort, pcal, print_tokens, replace, schedule, schedule2, totinfo, trashAndTakeOut, UnixCal. The pcal prototype `void byebye(char *fmt, ...);` also removes undefined behavior, since calling a variadic function without a prototype is undefined.
5. **B code:** tcas calls `Own_Below_Threat`/`Own_Above_Threat` before defining them, and trashAndTakeOut does the same with `takeOut`. Forward prototypes were added in this folder and in `programs-c99-clean`. Backups of the two B files are in `/tmp/c99merge/backup-c99-clean/` on the machine where the change was made.

**Behavior-changing change (approved):**

6. **`void main` -> `int main` (16 programs):** cal, CheckPalindrome, date-plus, DigitReverser, findLast, Gaussian, Heap, InversePermutation, LRS, MergeSort, numZero, pcal, printPrimes, Queue, RecursiveSelectionSort, Stack. In findLast and numZero, `return;` became `return 0;`. Elsewhere, C99's implicit `return 0` at the end of `main` applies. The exit status was indeterminate before (garbage such as 15, 42, or 160); it is now 0. Stdout does not change.
7. **`-std=c99` in every `compile.txt`** (see Building).

Per-program changes:

| Program | Changes |
|---|---|
| boundedQueue | main block: +2 lines (void driver(int argc, char *argv[]);); driver.c: +2 lines; compile.txt: -std=c99 |
| cal | main block: +2 lines (#include <stdlib.h>); void main -> int main; compile.txt: -std=c99 |
| Calculation | main block: +2 lines (void driver(int argc, char *argv[]);); driver.c: +6 lines; compile.txt: -std=c99 |
| checkIt | main block: +2 lines (#include <stdlib.h>); compile.txt: -std=c99 |
| CheckPalindrome | void main -> int main; compile.txt: -std=c99 |
| countPositive | main block: +2 lines (#include <stdlib.h>); compile.txt: -std=c99 |
| date-plus | main block: +2 lines (void driver(int tc_number, int Argc, char *Argv[]);); void main -> int main; compile.txt: -std=c99 |
| DigitReverser | main block: +2 lines (#include <stdlib.h>); void main -> int main; compile.txt: -std=c99 |
| findLast | main block: +2 lines (#include <stdlib.h>); void main -> int main (+ 1 x return; -> return 0;); compile.txt: -std=c99 |
| findVal | main block: +2 lines (#include <stdlib.h>); compile.txt: -std=c99 |
| Gaussian | main block: +4 lines (#include <stdlib.h>; #include <string.h>; void driver(int tc_number, int argc, char *argv[]);); void main -> int main; compile.txt: -std=c99 -D_XOPEN_SOURCE=600 |
| Heap | void main -> int main; compile.txt: -std=c99 |
| InversePermutation | main block: +2 lines (#include <stdlib.h>); void main -> int main; compile.txt: -std=c99 |
| jday-jdate | main block: +2 lines (#include <stdlib.h>); compile.txt: -std=c99 |
| lastZero | main block: +2 lines (#include <stdlib.h>); compile.txt: -std=c99 |
| LRS | void main -> int main; compile.txt: -std=c99 |
| MergeSort | main block: +4 lines (#include <stdlib.h>; #include <string.h>; void driver(int tc_number, int argc, char *argv[]);); void main -> int main; driver.c: +5 lines; compile.txt: -std=c99 |
| numZero | main block: +2 lines (#include <stdlib.h>); void main -> int main (+ 1 x return; -> return 0;); compile.txt: -std=c99 |
| oddOrPos | main block: +2 lines (#include <stdlib.h>); compile.txt: -std=c99 |
| pcal | main block: +2 lines (void driver(int tc_number, int argc, char *argv[]);); void main -> int main; driver.c: +8 lines; compile.txt: -std=c99 |
| power | main block: +2 lines (#include <stdlib.h>); compile.txt: -std=c99 |
| print_tokens | main block: +2 lines (void driver(int tc_number, int argc, char *argv[]);); K&R main -> int main(int argc, char *argv[]); driver.c: +3 lines; compile.txt: -std=c99 |
| print_tokens2 | main block: +2 lines (void driver(int tc_number, int argc, char *argv[]);); K&R main -> int main(int argc, char *argv[]); compile.txt: -std=c99 |
| printPrimes | main block: +2 lines (#include <stdlib.h>); void main -> int main; compile.txt: -std=c99 |
| Queue | main block: +2 lines (void driver(int tc_number);); void main -> int main; compile.txt: -std=c99 |
| quicksort | main block: +2 lines (#include <stdlib.h>); compile.txt: -std=c99 |
| RecursiveSelectionSort | void main -> int main; compile.txt: -std=c99 |
| replace | main block: +3 lines (#include <string.h>; void driver(int tc_number, int argc, char *argv[]);); K&R main -> int main(int argc, char *argv[]); driver.c: +4 lines; compile.txt: -std=c99 |
| schedule | main block: +4 lines (#include <stdlib.h>; #include <string.h>; void driver(int tc_number, int argc, char *argv[]);); K&R main -> int main(int argc, char *argv[]); driver.c: +2 lines; compile.txt: -std=c99 |
| schedule2 | main block: +2 lines (void driver(int tc_number, int argc, char *argv[]);); K&R main -> int main(int argc, char *argv[]); driver.c: +2 lines; compile.txt: -std=c99 |
| Stack | main block: +2 lines (void driver(int tc_number, int argc, char *argv[]);); void main -> int main; main: driver call now passes (tc, argc, argv); compile.txt: -std=c99 |
| stats | main block: +2 lines (#include <stdlib.h>); compile.txt: -std=c99 |
| sum | main block: +2 lines (#include <stdlib.h>); compile.txt: -std=c99 |
| tcas | K&R main -> int main(int argc, char *argv[]); C99 code: +2 forward prototypes; compile.txt: -std=c99 |
| testPad | compile.txt: -std=c99 |
| totinfo | main block: +3 lines (#include <string.h>; void driver(int tc_number, int argc, char *argv[]);); K&R main -> int main(int argc, char *argv[]); driver.c: +2 lines; compile.txt: -std=c99 |
| trashAndTakeOut | main block: +4 lines (#include <stdlib.h>; #include <string.h>; int driver(int tc_number, int argc, char *argv[]);); K&R main -> int main(int argc, char *argv[]); C99 code: +1 forward prototype; driver.c: +4 lines; compile.txt: -std=c99 |
| twoPred | main block: +2 lines (#include <stdlib.h>); compile.txt: -std=c99 |
| UnixCal | main block: +3 lines (#include <string.h>; void driver(int tc_number, int argc, char *argv[]);); K&R main -> int main(int argc, char *argv[]); driver.c: +2 lines; compile.txt: -std=c99 |

## Validation

**Merge validation (before the GCC 14+ changes).** This was done on 2026-11-13 with gcc 13.3.0. A was built from a temporary copy with its `compile.txt`. The merged programs were built with both `compile_c99.txt` and the original flags. Each line of `testset.txt` was split shell-style and passed as argv, with stdin `/dev/null`, `TZ=UTC`, and a 10 s timeout. stdout was identical in **819/835** test executions; every difference comes from undefined behavior in the original that B fixed (see notes). There were no timeouts.

**After the GCC 14+ changes** (same harness, 2026-11-13):

| Compiler mode | Result |
|---|---|
| `compile.txt` (gcc 13.3, `-std=c99 ... -w`) | 39/39 compile |
| GCC 14 defaults emulated with gcc 13.3 (`-std=c99 -Werror=implicit-function-declaration -Werror=implicit-int -Werror=int-conversion -Werror=incompatible-pointer-types`) | 39/39 compile |
| Same plus `-Werror=return-type` (stricter than GCC 14) | 38/39 at the time: trashAndTakeOut's `int driver()` had no `return`. 39/39 after the driver undefined-behavior fixes below. |
| `gcc -std=c99 -pedantic-errors -Wall -Wextra` | 39/39 compile. The 23 empty `driver.c` files were left out, since ISO C forbids an empty translation unit. Only warnings remain (unused variables/parameters, suggested parentheses). |
| clang 18.1.3 `-std=c99` | 39/39 compile |

Test comparison over 835 executions:

- **stdout vs. the previous merged build:** 835/835 identical.
- **Exit code vs. the previous merged build:** 741/835 identical. All 94 differences are in the 16 former `void main` programs, where the exit status went from indeterminate to 0.
- **stdout vs. A:** 819/835 identical, unchanged from the merge validation.
- **clang build vs. gcc build:** 833/835 identical. Both differences are undefined behavior in the original driver code:
  - MergeSort test 14 calls `merge()` with negative lengths. It crashes (SIGSEGV) with gcc and runs to completion with clang.
  - totinfo test 35 prints the uninitialized variable `k` (`int k = k;` in `driver.c`) after `InfoTbl()` returns early.

`run_testset.py <program> [--c99]` rebuilds a program in a temporary directory and stores one `.out`/`.rc` file per test under `test-outputs/`.

| Program | Merge type | Compiles (`-std=c99 -pedantic`) | Tests run | stdout vs. original | Notes |
|---|---|---|---|---|---|
| boundedQueue | drop-in | yes | 13 | 13/13 identical, 0 diff |  |
| cal | drop-in | yes | 8 | 8/8 identical, 0 diff |  |
| Calculation | drop-in | yes | 13 | 13/13 identical, 0 diff |  |
| checkIt | drop-in | yes | 9 | 9/9 identical, 0 diff |  |
| CheckPalindrome | drop-in | yes | 8 | 8/8 identical, 0 diff |  |
| countPositive | adapted (glue global) | yes | 6 | 6/6 identical, 0 diff | Added `int inArr[100];` (from the original) for `main()`. |
| date-plus | adapted (glue globals + driver.c shim) | yes | 49 | 49/49 identical, 0 diff | C99 `incrdate()`/`printdate()` take `(argc, argv)` instead of sharing the global `argv` cursor. `driver.c` passes the vector and uses a small helper (`dp_consumed`) to give `printdate()` the arguments the original `incrdate()` left. Stdout is identical in 49/49 tests. Exit codes differ from A in 43 tests because A's `main` is `void` (indeterminate status); `main` now returns 0. |
| DigitReverser | drop-in | yes | 5 | 5/5 identical, 0 diff |  |
| findLast | adapted (glue global) | yes | 6 | 6/6 identical, 0 diff | Added `int inArr[20];` (from the original) for `main()`. |
| findVal | drop-in | yes | 7 | 7/7 identical, 0 diff |  |
| Gaussian | drop-in | yes (needs `-D_XOPEN_SOURCE=600`) | 21 | 20/21 identical, 1 diff | Drop-in. Strict `-std=c99` needs `-D_XOPEN_SOURCE=600` for `M_PI` (this is a programs-c99-clean issue, unrelated to the merge). Test 13 prints `nan` instead of `-nan` (sign of a NaN). |
| Heap | adapted (glue global) | yes | 8 | 8/8 identical, 0 diff | Added `#define MAX 25` and `char *a[MAX];` (from the original) for `main()`. |
| InversePermutation | drop-in | yes | 12 | 12/12 identical, 0 diff |  |
| jday-jdate | drop-in | yes | 27 | 27/27 identical, 0 diff |  |
| lastZero | drop-in | yes | 5 | 5/5 identical, 0 diff |  |
| LRS | drop-in | yes | 8 | 8/8 identical, 0 diff |  |
| MergeSort | drop-in | yes | 18 | 18/18 identical, 0 diff |  |
| numZero | drop-in | yes | 5 | 5/5 identical, 0 diff |  |
| oddOrPos | drop-in | yes | 7 | 7/7 identical, 0 diff |  |
| pcal | drop-in | yes | 52 | 39/52 identical, 13 diff | 13 tests crash with SIGSEGV in the original (fixed-arity `byebye()` is called with too few arguments). The C99 variadic `byebye()` prints the usage/error message and exits 0. |
| power | drop-in | yes | 9 | 9/9 identical, 0 diff |  |
| print_tokens | adapted (header shim) | yes | 34 | 34/34 identical, 0 diff | `stream.h`: `BOOLEAN`/`string` typedefs provided for `driver.c` (guarded by `#ifndef TRUE`). |
| print_tokens2 | adapted (header shim) | yes | 27 | 27/27 identical, 0 diff | `stream.h`: `TRUE`/`FALSE` macros restored for `driver.c`. |
| printPrimes | drop-in | yes | 7 | 7/7 identical, 0 diff |  |
| Queue | drop-in | yes | 12 | 12/12 identical, 0 diff |  |
| quicksort | drop-in | yes | 13 | 13/13 identical, 0 diff |  |
| RecursiveSelectionSort | drop-in | yes | 8 | 8/8 identical, 0 diff |  |
| replace | adapted (glue global + driver.c shim) | yes | 151 | 151/151 identical, 0 diff | Added `FILE* mystdin;`. C99 `get_line()` reads `stdin`, so `driver.c` also `freopen`s `argv[3]` onto `stdin` (1 added line). Test 119: the original crashes with SIGSEGV; the new build exits 0 with the same (empty) stdout. |
| schedule | drop-in | yes | 45 | 45/45 identical, 0 diff |  |
| schedule2 | drop-in | yes | 42 | 42/42 identical, 0 diff |  |
| Stack | adapted (header shim) | yes | 11 | 11/11 identical, 0 diff | `stack.h`: `typedef stack_link link;` so `driver.c` can keep using `link`. |
| stats | drop-in | yes | 8 | 8/8 identical, 0 diff |  |
| sum | drop-in | yes | 6 | 6/6 identical, 0 diff |  |
| tcas | drop-in | yes | 62 | 62/62 identical, 0 diff |  |
| testPad | drop-in | yes | 14 | 14/14 identical, 0 diff |  |
| totinfo | drop-in | yes | 49 | 47/49 identical, 2 diff | Tests 44 and 45: `QGamma()` with invalid input. In the original, `gcf()`/`gser()` fall off the end, an undefined return (`0.0`/`0.1467…`). The C99 version returns a defined `-nan`. |
| trashAndTakeOut | drop-in | yes | 12 | 12/12 identical, 0 diff |  |
| twoPred | drop-in | yes | 10 | 10/10 identical, 0 diff |  |
| UnixCal | drop-in | yes | 28 | 28/28 identical, 0 diff |  |

## Summary

- **Drop-in (B functions plus A's `main()`/`driver.c`, with no shim):** 31 programs.
- **Adapted with minimal shims:** 8 programs.
  - Only globals or headers needed shims in 6 of them: countPositive, findLast, Heap, print_tokens, print_tokens2, and Stack.
  - `driver.c` was edited in 2: replace and date-plus.
- **Impossible:** none.

The original programs `findLast`, `lastZero`, and `oddOrPos` contain faults that B fixed. Their original test cases produce the same output on both builds, so those test sets do not reveal the faults.

## Driver undefined-behavior fixes (2026-11-13)

These three changes were approved by the owner. Backups of the touched files are in `/tmp/c99merge/backup-before-ub-fixes/` on the machine where the change was made.

1. **trashAndTakeOut `driver.c`:** `int driver()` had no `return`, so it now ends with `return 0;`. `main()` ignores the value, so behavior is unchanged.
2. **totinfo `driver.c`:** `int k = k;` (self-initialization, an indeterminate value) became `int k = 0;`. `k` is meant to receive the degrees of freedom from `InfoTbl(r, c, f, &k)`, and 0 means "none computed", which is what `k` holds when `InfoTbl()` returns before setting `*pdf`.
   - **Evaluation-order fix (also applied, approved by the owner):** the original statement `printf("%lf %d\n", InfoTbl(r, c, f, &k), k);` read `k` and called `InfoTbl()`, which sets `k`, as arguments of the same call. C leaves the order in which these are evaluated unspecified: gcc read `k` before the call and clang after it. The statement is now `double info = InfoTbl(r, c, f, &k); printf("%lf %d\n", info, k);`, with a comment. Backups are in `/tmp/c99merge/backup-before-printf-split/`.
   - **Effect:** test 35 (`- 1 inputs/dela03`) now prints `-1.000000 4` with every compiler. 4 is the degrees of freedom `InfoTbl()` computes, (3-1)*(3-1). The original Delamaro build printed the indeterminate `1`.
3. **MergeSort `testset.txt`:** the test `- 6 0 1 3 9 2 2 3 8 902 2 ` (originally test 14) was removed. Driver case 6 calls `mergeSort(g_list, -argc-1)` with a negative length, which is undefined behavior: the program crashed (SIGSEGV) with gcc and ran to completion with clang. MergeSort now has 17 tests, and the former tests 15-18 are now 14-17.
   - Tests are indexed by their line in `testset.txt` (for example by `run_testset.py`), so outputs recorded with the old numbering must be shifted.
   - No expected-output files existed for MergeSort.
   - `equivalent_MergeSort.txt` and `minimal_MergeSort.txt` list mutants and were left unchanged. They were computed with the original 18-test set.

**Validation after these fixes** (gcc 13.3 and clang 18.1.3, same harness, 834 tests):

- **Compiling:** `compile.txt` builds 39/39. GCC 14 defaults emulated with gcc 13.3, including `-Werror=return-type`, build 39/39. clang `-std=c99` builds 39/39.
- **gcc vs. clang:** 834/834 identical in stdout and exit code. The GCC 14-emulation build is also identical.
- **stdout vs. the original Delamaro build:** 817/834 identical.
  - pcal 13: the original crashes.
  - totinfo tests 44 and 45: undefined return in the original.
  - Gaussian test 13: NaN sign.
  - totinfo test 35: the original printed an indeterminate value; it now prints the computed degrees of freedom, 4.
