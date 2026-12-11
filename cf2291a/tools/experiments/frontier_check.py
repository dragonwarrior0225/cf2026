#!/usr/bin/env python3
"""Compare bounded full and interrupted beam passes with an exhaustive oracle."""
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path
import subprocess
import sys
import tempfile

from refine_window_check import instance

RUNNER = r'''
#include <algorithm>
static int depthLimit;
#define main solver_main
#include "solver.cpp"
#undef main
int main(int argc,char **argv) {
    depthLimit=atoi(argv[1]);
    int band=atoi(argv[2]), prefix=atoi(argv[3]);
    readInput();
    // With constant gains, the scoring objective and the beam surrogate are
    // affine in the same two quantities. Give all permutations headroom.
    Bud=100000; Qsum=20000;
    for(int i=0;i<N;i++){
        for(int j=0;j<N;j++) W[i*SZ+j]&=4095;
        lo0[i]=1;hi0[i]=N;
        dOO[i]=OO[i];dPI[i]=PI[i];
    }
    preprocess();invB=invBe=1.0/Bud;
    int start[SZ+2], route[SZ+2],loc[SZ];
    start[0]=start[N+1]=N;
    for(int j=1;j<=N;j++)start[j]=j-1;
    memcpy(route,start,sizeof(route));
    setState(start);noteBest();
    double optimum=curF;
    do{
        for(int j=1;j<=N;j++)loc[route[j]]=j;
        bool ok=true;
        for(int j=prefix+2;j<=N;j++)if(route[j]<=route[j-1])ok=false;
        for(int i=0;i<N;i++)for(int j=i+band;j<N;j++)if(loc[i]>loc[j])ok=false;
        if(!ok || !verify(route))continue;
        ll g,e,c;fullEval(route,&g,&e,&c);
        optimum=std::max(optimum,objective(g,e,c));
    }while(std::next_permutation(route+1,route+N+1));
    bsPass(band,1e9);
    return !verify(bestPerm) || fabs(bestF-optimum)>1e-8;
}
'''

def main():
    default = Path(__file__).resolve().parents[1] / 'solution_dev.cpp'
    source = (Path(sys.argv[1]) if len(sys.argv) > 1 else default).read_text()
    timer = 'if ((t & 3) == 0 && elapsed() > tLim) break;'
    assert source.count(timer) == 1
    with tempfile.TemporaryDirectory() as tmp:
        path = Path(tmp)
        (path/'solver.cpp').write_text(source.replace(timer, 'if (t==depthLimit) break;'))
        (path/'test.cpp').write_text(RUNNER)
        exe = path/'test'
        subprocess.run(['g++','-std=c++17','-O2',path/'test.cpp','-o',exe],check=True)
        cases = [(seed, depth, band) for seed in range(14) for depth in (1,3,5,7,8) for band in (2,4,6)]
        def run(case):
            seed,depth,band=case
            result=subprocess.run([exe,str(depth),str(band),str(depth)],input=instance(seed))
            if result.returncode:
                raise RuntimeError(case)
        with ThreadPoolExecutor(8) as pool:
            list(pool.map(run,cases))
    print(f'{len(cases)} full and interrupted bounded passes matched exhaustive search')

if __name__=='__main__':
    main()
