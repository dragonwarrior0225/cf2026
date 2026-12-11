#!/usr/bin/env python3
"""Check fragment optima and directed reversal acceptance on small routes."""
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path
import subprocess
import sys
import tempfile

from refine_window_check import instance

SOURCE = Path(sys.argv[1]).resolve() if len(sys.argv) > 1 else Path(__file__).resolve().parents[1] / "solution_dev.cpp"
RUNNER = r"""
#include <algorithm>
#define main solver_main
#include "SOURCE_FILE"
#undef main
int main(int argc, char **argv) {
    int test = atoi(argv[1]), flags = atoi(argv[2]);
    clk0 = clock();
    readInput();
    invB = invBe = 1.0 / Bud;
    preprocess();
    int start[SZ+2], trial[SZ+2], indices[8];
    start[0] = start[N+1] = N;
    for (int i = 0; i < N; i++) {
        start[i+1] = i;
        dOO[i] = OO[i];
        dPI[i] = PI[i];
    }
    if (N != 8 || !verify(start)) return 1;
    for (int a = 1; a < N; a++) for (int b = a+1; b <= N; b++) {
        memcpy(trial, start, (N+2)*sizeof(int));
        std::reverse(trial+a, trial+b+1);
        ll g,e,c;
        fullEval(trial, &g, &e, &c);
        bool feasible = verify(trial);
        for (int side : {-1, 1}) {
            setState(start);
            double change = objective(g,e,c) - curF;
            bool moved = tryReverse(a,b,change + side*1e-8);
            if (moved != (feasible && side < 0) ||
                (moved && (memcmp(perm,trial,(N+2)*sizeof(int)) || curG != g || curE != e || curCost != c))) return 3;
        }
    }
    haveBest = 0;
    setState(start);
    noteBest();
    int first = test % 3 + 1, end = N + 1 - test % 2, count = 0;
    cutPos[count++] = first;
    for (int p = first+1; p < end; p++)
        if (flags & (1 << (p-first-1))) cutPos[count++] = p;
    cutPos[count] = end;
    for (int i = 0; i < count; i++) indices[i] = i;
    double expected = bestF;
    do {
        memcpy(trial, start, (N+2)*sizeof(int));
        int dst = first;
        for (int i = 0; i < count; i++) {
            int j = indices[i];
            for (int p = cutPos[j]; p < cutPos[j+1]; p++) trial[dst++] = start[p];
        }
        if (verify(trial)) {
            ll g, e, c;
            fullEval(trial, &g, &e, &c);
            expected = std::max(expected, objective(g, e, c));
        }
    } while (std::next_permutation(indices, indices+count));
    refineFragments(count, elapsed()+1.0);
    if (!verify(bestPerm) || fabs(expected-bestF) > 1e-10) {
        fprintf(stderr, "seed %d, expected %.12f, got %.12f\n", test, expected, bestF);
        return 2;
    }
}
"""


def main():
    with tempfile.TemporaryDirectory() as folder:
        source = Path(folder) / "compare.cpp"
        exe = Path(folder) / "compare"
        source.write_text(RUNNER.replace("SOURCE_FILE", str(SOURCE)))
        subprocess.run(["g++", "-std=c++17", "-O2", source, "-o", exe], check=True)

        def compare(seed):
            cuts = (5333 * seed + 982) % 128
            subprocess.run([exe, str(seed), str(cuts)], input=instance(seed), check=True)

        with ThreadPoolExecutor(8) as workers:
            list(workers.map(compare, range(600)))
    print("600/600 fragment optima and all 33,600 reversal decisions passed")


if __name__ == "__main__":
    main()
