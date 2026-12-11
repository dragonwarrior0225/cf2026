#!/usr/bin/env python3
"""Compare the final window optimizer with exhaustive search on small routes."""
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path
import random
import subprocess
import sys
import tempfile

ROOT = Path(__file__).resolve().parents[2]
SOURCE = Path(sys.argv[1]).resolve() if len(sys.argv) > 1 else ROOT / "candidate_v17/solution_dev.cpp"
RUNNER = r"""
#define main solver_main
#include "SOURCE_FILE"
#undef main
int main() {
    clk0 = clock();
    readInput();
    invB = invBe = 1.0 / Bud;
    preprocess();
    int start[SZ + 2];
    start[0] = start[N + 1] = N;
    for (int i = 0; i < N; i++) {
        start[i + 1] = i;
        dOO[i] = OO[i];
        dPI[i] = PI[i];
        for (int j = pStart[i]; j < pStart[i + 1]; j++) exPred[i] |= 1u << pAdj[j];
    }
    if (!verify(start)) return 1;
    exCur[0] = exCur[N + 1] = N;
    exDfs(1, N, 0, 0, 0, L0, 0);
    if (!exFound || !verify(exBest)) return 2;
    setState(start);
    noteBest();
    refineWindow(1, N, elapsed() + 1.0);
    if (!verify(bestPerm)) return 3;
    printf("%.12f %.12f\n", bestF, exBestF);
}
"""


def instance(seed):
    rng = random.Random(seed * 1261 + 35122)
    n = 8
    opening_tokens = 25
    agents = [(rng.randrange(15, 41), rng.randrange(3, 10), rng.randrange(1, 10))
              for _ in range(n)]
    gains = [[rng.randrange(3, 14) if i != j else 0 for j in range(n)] for i in range(n)]
    risks = [[rng.randrange(101) / 100 if i != j else 0 for j in range(n)] for i in range(n)]
    tokens = opening_tokens
    cost = 0
    for output, input_price, output_price in agents:
        cost += tokens * input_price + output * output_price
        tokens += output
    budget = int(cost * rng.uniform(1.0, 1.16))
    edges = [(i + 1, j + 1) for i in range(n) for j in range(i + 1, n) if rng.randrange(13) == 0]
    windows = [(max(1, i + 1 - rng.randrange(2, 8)), min(n, i + 1 + rng.randrange(2, 8)))
               for i in range(n)]
    rows = [(n, opening_tokens, budget), *((rng.randrange(5), *agent) for agent in agents),
            *gains, *risks, (len(edges),), *edges, *windows]
    return "".join(" ".join(map(str, row)) + "\n" for row in rows).encode()


def main():
    with tempfile.TemporaryDirectory() as scratch:
        runner = Path(scratch) / "check.cpp"
        exe = Path(scratch) / "check"
        runner.write_text(RUNNER.replace("SOURCE_FILE", str(SOURCE)))
        subprocess.run(["g++", "-O2", "-std=c++17", runner, "-o", exe], check=True)

        def compare(seed):
            actual, expected = map(float, subprocess.check_output([exe], input=instance(seed)).split())
            return seed, actual, expected

        with ThreadPoolExecutor(8) as workers:
            results = list(workers.map(compare, range(240)))
    failures = [(seed, actual, expected) for seed, actual, expected in results
                if abs(actual - expected) > 1e-10]
    print(f"{len(results) - len(failures)}/{len(results)} matched exhaustive search")
    if failures:
        seed, actual, expected = failures[0]
        print(f"First mismatch at seed {seed}, score {actual:.12f}, optimum {expected:.12f}")
        return 1
    return 0


if __name__ == "__main__":
    sys.exit(main())
