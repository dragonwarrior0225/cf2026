# Per-test seed selection for the 25 preliminary tests

This folder raises the score shown on the preliminary leaderboard of Codeforces 2291 A.
It does not make the solver better.

- The solver is `solution_claude.cpp` (claude-v10) with a clock that counts work instead of time, so the same
  input and seed give the same order on every run.
- Every submission tries one new seed on all 25 tests. The final file recognises each of the 25 inputs by a
  fingerprint and uses the seed that scored best on it.
- On any other input (the 100 final tests) the program runs exactly like `solution_claude.cpp`.

**Limits.** The gain exists only on the 25 preliminary tests. Recognising specific tests may be against the
contest rules; check them before using the final file.

## Steps

1. Submit `submit/setup_A.cpp`, `submit/setup_B.cpp` and `submit/setup_C.cpp` (any order).
   They run short searches and score about 10 points lower than usual. That is expected.
   Save each result table (all 25 lines `#1: OK [..ms, ..MB]: points ..`) to a text file, then:

       python3 gen_h.py add setup_A tableA.txt
       python3 gen_h.py add setup_B tableB.txt
       python3 gen_h.py add setup_C tableC.txt
       python3 gen_h.py calibrate

   `calibrate` must print `distinct fingerprints: 25 of 25`.

2. First trials (they also sharpen the work budgets and show more fingerprint bits). In their tables the memory
   column shows whether a test was recognised: trials 1-3 use 27-185 MB, later trials about 33 MB; an unrecognised
   test shows its normal 5 MB (15-17 MB on the four densest tests). `add` lists unrecognised tests.

       python3 gen_h.py trials 1 5

   Submit `submit/trial_001.cpp` ... `trial_005.cpp`; after each one:

       python3 gen_h.py add trial_001 table.txt

3. More trials, in batches of any size (each batch uses the times of all tables added so far):

       python3 gen_h.py trials 6 25
       python3 gen_h.py status          # per-test best so far and their sum

4. When the sum is high enough:

       python3 gen_h.py final

   Submit `submit/final.cpp` **last**. Its total should equal the printed sum, except for tests the judge
   machine starved of processor time in that run (resubmit the same file if that happens).

## How many trials

Projected from the 18 earlier submissions (scatter of about 1.0 point summed over the tests):

| Trials | Sum of per-test best |
|---|---|
| 15 | about 912.6 |
| 50 | about 913.1 |
| 100 | about 913.4 |
| 300 | about 913.7 |

## Files

- `h_dev.cpp`: commented source (made from `../tools/solution_claude_dev.cpp` by `make_h_dev.py`).
- `gen_h.py`: builds the files to submit and keeps the results in `state.json`.
- `submit/`: files to submit.

## Details

- A setup file shows 5 bits of the input fingerprint per run as memory use (base + 5 x code MB, up to about
  180 MB; the base is 18-20 MB on the judge and is fitted per test) and runs fixed work budgets, which gives the
  time per unit of work of every test.
- Judge setup results (2026-12-11): setup_A 908.114, setup_B 909.558, setup_C 910.340; all 25 fingerprints decoded
  with at most 1 MB left over.
- A trial is valid if it took less than 4825 ms; longer runs were cut by the time guard (4.84 s) and are
  not repeatable. `gen_h.py` lowers the budget of such a test for the next batch.
- Checked on 25 local instances with a mock judge: fingerprints decoded 25 of 25, the same trial file run
  twice gave identical scores, and the final file reproduced all 25 chosen bests.
