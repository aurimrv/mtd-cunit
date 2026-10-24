# RQ analysis (RQ1–RQ6)

Reads `mutants/*_execution_status.json` from a programs directory and writes a
CSV, a JSON of test results, and a LaTeX report.

## What it answers

| RQ | Focus | Main statistic |
|----|--------|----------------|
| RQ1 / RQ1.1 | Kill capability by operator / category | Kill rate; χ² on status × group |
| RQ2 / RQ2.1 | Possible equivalents by operator / category | Equivalence rate; χ² |
| RQ3 / RQ3.1 | Time to kill by operator / category | Mean/median `duration_s`; Kruskal–Wallis |
| RQ4 / RQ4.1 | Time to declare EQUIVALENT | Same on equivalent mutants |
| RQ5 / RQ5.1 | Are kill times **equal** across operators / categories? | Kruskal–Wallis H0: equal distributions |
| RQ6 / RQ6.1 | Are equivalence-detection times **equal** across operators / categories? | Same H0 on EQUIVALENT mutants |

**Categories:** Constants (`u-C*`), Operators (`u-O*`), Statements (`u-S*`), Variables (`u-V*`).

**Scopes:** each program separately, plus `ALL` (all mutant rows pooled).

`duration_s` is `duration_ms / 1000`. That total is `generation_ms` (the LLM
call) plus `execution_ms` (`exemuta -exec`). The CSV also has `generation_s`
and `execution_s`. Inspecting the mutant, capturing the original trace,
`tcase -add`, and `muta -l` are outside this total.

## Run

```bash
# from repo root
scripts/analysis/run_rq_analysis.sh programs-c99-clean programs-c99-clean/_analysis
pdflatex -output-directory programs-c99-clean/_analysis programs-c99-clean/_analysis/rq_report.tex
```

If the two arguments are omitted, the script uses `programs-v1` and writes
`programs-v1/_analysis`. `PROGRAMS` defaults to `boundedQueue,cal,UnixCal`.
Override it with the comma-separated names you want:

```bash
PROGRAMS=sum,CheckPalindrome \
  scripts/analysis/run_rq_analysis.sh programs-c99-clean programs-c99-clean/_analysis
```

Requires: `python3`, `pandas`, `numpy`, `scipy`. The script creates
`.venv-analysis` when those packages are missing.
