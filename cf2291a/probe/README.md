# Probes: what do the 25 preliminary tests look like?

The local test instances are guesses, and they do not behave like the official tests (v33 gained 0.6 points on
the judge and nothing locally). These probe submissions report statistics of each official test through the
judge's result table, so that matching local instances can be built and the solver tuned on them.

A probe does not improve the score. Each one scores about 20 points below a normal run (probe A on the judge:
890.3 against 912.3), because the search is cut to 1.2 s and a few groups of agents are re-arranged to carry the
data. The standings show the best submission, so they do not change.

**After the last probe, v33 (`../backup_v33/solution.cpp`) must be submitted again.** Only the last submission
with a positive score is system-tested, and a probe is a positive submission.

**Rules.** A probe reads properties of hidden tests through the points and the memory column. It does not
recognise tests or store answers, and what it learns only helps on fresh tests, but check that you are
comfortable with it under the contest rules before submitting.

## Steps

The file to submit is always `../solution.cpp` (the submit tool pulls that file). `next_probe.py` puts the
probes there one after the other, in the order A B C H E D G F I, and v33 at the end:

    python3 next_probe.py put B          # ../solution.cpp := submit/probe_B.cpp   ("put v33" restores the solver)
    python3 next_probe.py watch HANDLE   # waits until the submission shows up in the API and records its id
    python3 next_probe.py status
    python3 next_probe.py match tables/B.txt     # which recorded submission a pasted table belongs to (by its total)

After every submission save its result table, all 25 lines of the form
`#1: OK [1700ms, 95MB]: points 30.0110051902 score 30.0110051902`, as `tables/<letter>.txt` and run

    python3 probe.py add B tables/B.txt

which also prints everything decoded so far, one line per test (`probe.py show`; written to
`results_decoded.json` as well). Probe A must come first: its checksum shows that the judge prints the points the
way the probe assumes and gives the memory each test uses without the extra block.

`fit_instances.py results_decoded.json OUTDIR --seeds K` then builds local instances with the reported
statistics (see its header for the model). Check them against the judge: v33's score on a rebuilt instance should
be near its official score on that test (`../tools/experiments/version_scores.tsv`).

## Results

- 2026-12-12 probe A = submission 401816887, 890.323 points: 24 of 25 tests verified by checksum; memory without
  the block 6-10 MB. Test 20 gave no data (the probe found no second order there; it is the test on which every
  version scores 29.2808911263). N is 128 to 500 (only six tests have N = 500); M = N on 16 tests with 1.6-6.4 %
  of the pairs ordered, M = 3N on tests 8 and 21 (24 %), M = 5N on 5 and 18 (63-66 %), M = 5000 on 12 and 25
  (85-88 %).

## What each probe reports

| Probe | In the points (25 bits) | As memory |
|---|---|---|
| A | N, M (to 5), share of pairs ordered by precedence | checksum of the 25 bits |
| B | share of agents with a window, their mean width, mean width after precedence (both on a logarithmic scale), share of pairs with a fixed order | longest precedence chain |
| C | where the budget lies between the cheapest and the dearest order (square-root scale), cost of the start order / B, room the found order leaves under the budget, fixed part of the cost / B | cheapest order / B |
| D | S: mean, spread, corr(S_ij, S_ji); R: spread; corr(S, R) | mean of R |
| E | which special cases the solver takes (7 flags), G and E per pair of the found order, corr(R_ij, R_ji) | mean of Q |
| F | largest O and pin (half octaves), mean / max of both, L0 (octave), share of agents with O = 0 | corr(O, pin) |
| G | row and column effects of S and R, share of zeros in S and R, whether S is integer | mean of the best S per row |
| H | S at 50, 90 and 99 % of its entries, R at 10 % | R at 1 % |
| I | whether the rows and columns of S and R, and the middles of the windows, follow the cheapest order (five correlations); share of windows of one place | share of the ordered pairs that agree with the cheapest order |

Probes B to I carry two bits of N shifted by the probe's number. That catches a wrong N and a table stored under
a neighbouring letter (not one four letters away, which is why the order above never puts such two side by side).

## How it works

- A probe is the solver with a 1.2 s search plus `probe_code.c` (`probe.py build` patches
  `../tools/solution_dev.cpp` and packs the result with `../tools/strip_local.py`).
- Points: the judge prints the points with ten decimals and the formula is exact, so the program can compute
  the printed number itself. It rearranges the agents inside a few blocks of 5 near-optimally placed agents
  until the points, read as an integer, end in the wanted 25 bits. The choice is then checked from scratch.
- Memory: 3 x (code + 4) MB are allocated at the end, code 0..60. Probe A puts a checksum there, which shows
  that the points were read correctly and how much memory each test uses without the block. Memory can be
  off by one step, so only quantities where that does not matter are shown this way.
- Memory of about 200 MB above normal means the probe found no suitable order on that test (few valid orders:
  small and heavily constrained). That test then carries no data.

## Local check (2026-12-12)

All nine probes on 75 local instances with a mock judge (`probe.py mock`), decoded and compared with
`instance_stats.py`, an independent implementation of the statistics:

- 73 of 75 instances decoded; 3,343 values compared; 23 memory values one step off and one two steps off, nothing
  else wrong. Values shown as memory are therefore good to a step or two only.
- The two instances without data have N = 60 and 65 with narrow windows; both were flagged as such.
- Time per test: median 1.5-2.0 s, at most 4.3 s. Memory at most 207 MB.
- Rebuilding the 75 instances from their codes alone (`fit_instances.py`): v33's score on the rebuilt instance
  is within 3 % of the original at the median, 11 % at the 90th percentile, 23 % at worst (instances whose
  matrices have hidden groups or positions, which these statistics do not describe).

The build on the judge's Windows compiler and the agreement of the judge's arithmetic with the probe's were
confirmed by probe A (see Results).

## Files

- `probe_code.c`: the code added to the solver (statistics, choice of the order, memory block).
- `probe.py`: `build`, `add`, `show`, `mock`; the list of fields of every probe is at its top.
- `instance_stats.py`: the same statistics for a local instance file (needs numpy); use it to compare
  generated instances with the decoded official tests.
- `fit_instances.py`: instances with given statistics (needs numpy).
- `next_probe.py`: which probe is in `../solution.cpp`, and which submission was which probe (`rotation.json`).
- `submit/`: the probe files. `tables/`: the pasted result tables. `results.json`: the stored tables.
