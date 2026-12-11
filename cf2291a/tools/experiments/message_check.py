#!/usr/bin/env python3
"""Check directed band prices against a scalar reference and an explicit job-by-band assignment."""
from pathlib import Path
import subprocess
import argparse
import tempfile

HARNESS = r"""
#define main solver_main
#include "solver.cpp"
#undef main

static double tokenCharge(const int *order){
    double tokens=0,cost=0;
    for(int i=0;i<N;i++){
        int x=order[i];
        cost+=tokens*dPI[x];tokens+=dOO[x];
    }
    return cost;
}

static void checkPrices(int n,int trial){
    static double ref[3][2][SZ][CELLS],base[SZ][CELLS],original[SZ][SZ];
    double minimum[SZ];CLEAR(canF);
    N=n;int bands=N<CELLS?N:CELLS;
    invB=1e-7;gMu=1+(trial%4)*.5;lamD=.00003;
    pos[N]=N+1;pos[N+1]=0;perm[0]=perm[N+1]=N;
    prefO[0]=prefP[0]=0;
    for(int i=1;i<=N;i++){
        int x=i-1;perm[i]=x;pos[x]=i;
        dOO[x]=1+rng()%91;dPI[x]=1+rng()%83;
        if(trial==121)dOO[x]=0;
        if(trial==122)dOO[x]=3*dPI[x];
        prefO[i]=prefO[i-1]+dOO[x];prefP[i]=prefP[i-1]+dPI[x];
        lo[x]=1+rnd32((u32)rng(),i);hi[x]=i+rnd32((u32)rng(),N-i+1);
        lpAg[x]=(i>1 && x%3==1)?x-1:N+1;
        fsAg[x]=(i<N && x%4==0)?x+1:N;
        du[x+1]=(double)(rng()%101)*1e-5;dv[x+1]=-(double)(rng()%151)*1e-5;
        nCandP[x]=nCandS[x]=0;
    }
    for(int x=0;x<N;x++)for(int y=0;y<N;y++){
        W[x*SZ+y]=((u32)(rng()%501)<<12)|(u32)(rng()%1001);
        original[x][y]=penF[x*SZ+y]=(float)((x/3==y/3 && trial%3==0)?12.0:1e-5*(rng()%1000));
        if(x!=y && (2*x+3*y+trial)%7!=0)setBit(canF[x],y);
        if(x!=y && (x+y+trial)%3==0 && nCandS[x]<8 && nCandP[y]<8){
            candS[x][nCandS[x]++]=y;candP[y][nCandP[y]++]=x;
        }
    }
    for(int x=0;x<N;x++){
        int p=pos[x],first=pos[lpAg[x]]+1,last=pos[fsAg[x]]-1;
        if(first<lo[x])first=lo[x];if(last>hi[x])last=hi[x];
        double low=1e90;
        for(int t=0;t<bands;t++)base[x][t]=1e90;
        for(int k=1;k<=N;k++){
            // Only x and the jobs it crosses can change their pair charges.
            double c=0;
            for(int j=1;j<=N;j++){
                int y=perm[j];double crossing=dPI[x]*dOO[y]-dOO[x]*dPI[y];
                if(p<j && j<=k)c+=crossing;
                if(k<=j && j<p)c-=crossing;
            }
            c*=invB;
            int miss=k<first?first-k:k>last?k-last:0;
            if(miss)c+=8.*miss*miss/(N*N*N)+.08/N;
            int t=(k-1)*bands/N;if(c<base[x][t])base[x][t]=c;if(c<low)low=c;
        }
        minimum[x]=low;
        for(int t=0;t<bands;t++)ref[0][0][x][t]=ref[0][1][x][t]=base[x][t]-low;
    }
    for(int d=0;d<2;d++)for(int step=1;step<=2;step++)for(int x=0;x<N;x++){
        double score[CELLS],low=1e90;
        for(int t=0;t<bands;t++){
            score[t]=1e25;
            int count=d?nCandS[x]:nCandP[x];
            for(int k=0;k<count;k++){
                int y=d?candS[x][k]:candP[x][k],a=d?x:y,b=d?y:x;
                u32 w=W[a*SZ+b];
                double edge=-(double)(w>>12)*lamD+(w&4095)*2e-6-du[a+1]-dv[b+1];
                double v=edge+gMu*ref[step-1][d][y][t];
                if(v<score[t])score[t]=v;
            }
            if(score[t]<low)low=score[t];
        }
        for(int t=0;t<bands;t++)ref[step][d][x][t]=ref[0][d][x][t]+.6*(score[t]-low)/gMu;
    }
#if BALANCED_PRICING
    static double allocation[SZ][CELLS],probability[2][SZ][CELLS];
    double logScale[CELLS]={0},capacity[CELLS]={0};
    double thermal=.1/N,smooth=.055/N;
    for(int k=0;k<N;k++)capacity[k*bands/N]++;
    for(int x=0;x<N;x++){
        double low=1e90;
        for(int t=0;t<bands;t++){
            allocation[x][t]=ref[2][0][x][t]+ref[2][1][x][t]-ref[0][0][x][t];
            low=fmin(low,allocation[x][t]);
        }
        for(int t=0;t<bands;t++)allocation[x][t]=exp(fmax(-45.,(low-allocation[x][t])/thermal));
    }
    // Explicitly rescale the entire matrix, recording all column multipliers.
    for(int step=0;step<48;step++){
        for(int x=0;x<N;x++){
            double sum=0;
            for(int t=0;t<bands;t++)sum+=allocation[x][t];
            for(int t=0;t<bands;t++)allocation[x][t]/=sum;
        }
        for(int t=0;t<bands;t++){
            double sum=0;
            for(int x=0;x<N;x++)sum+=allocation[x][t];
            double scale=capacity[t]/sum;
            logScale[t]+=log(scale);
            for(int x=0;x<N;x++)allocation[x][t]*=scale;
        }
    }
    for(int side=0;side<2;side++)for(int x=0;x<N;x++){
        double low=1e90,total=0;
        for(int t=0;t<bands;t++){
            ref[2][side][x][t]-=.65*thermal*logScale[t];
            low=fmin(low,ref[2][side][x][t]);
        }
        for(int t=0;t<bands;t++){
            ref[2][side][x][t]-=low;
            probability[side][x][t]=exp(fmax(-45.,-ref[2][side][x][t]/smooth));
            total+=probability[side][x][t];
        }
        for(int t=0;t<bands;t++)probability[side][x][t]/=total;
    }
#endif
    priceLocations(.8);
    for(int x=0;x<N;x++)for(int y=0;y<N;y++)if(x!=y){
        // Sample ordered pairs at the largest sizes to keep explicit reconstruction inexpensive.
        if(N>50 && (x*37+y*137+trial)%2041!=0)continue;
        double best=1e90,old=original[x][y],common=fmin(old,original[y][x]);
        for(int t=0;t<bands;t++)best=fmin(best,ref[2][0][x][t]+ref[2][1][y][t]);
#if BALANCED_PRICING
        double overlap=0;
        for(int t=0;t<bands;t++)overlap+=probability[0][x][t]*probability[1][y][t];
        best=.45*best-.55*smooth*log(bands*overlap+1e-40);
#endif
        double expected=old+(common<10 ? .8*(best-common) : 0);
#if JOINT_PRICING
        expected=old;
        if(common<10 && getBit(canF[x],y)){
            double rough=old+.8*(best-common),joint=1e30;
            int rest[SZ],order[SZ],count=0;
            for(int i=1;i<=N;i++)if(perm[i]!=x && perm[i]!=y)rest[count++]=perm[i];
            double before=tokenCharge(perm+1);
            for(int gap=0;gap<=count;gap++){
                int px=gap+1,py=gap+2;
                if(px<lo[x] || px>hi[x] || py<lo[y] || py>hi[y])continue;
                int used=0;
                for(int i=0;i<=count;i++){
                    if(i==gap){order[used++]=x;order[used++]=y;}
                    if(i<count)order[used++]=rest[i];
                }
                double value=(tokenCharge(order)-before)*invB-minimum[x]-minimum[y];
                for(int side=0;side<2;side++){
                    int job=side?y:x,k=gap+1+side,bin=(k-1)*bands/N;
                    int first=pos[lpAg[job]]+1,last=pos[fsAg[job]]-1;
                    int miss=k<first?first-k:k>last?k-last:0;
                    if(miss)value+=8.*miss*miss/(N*N*N)+.08/N;
                    value+=ref[2][side][job][bin]-ref[0][side][job][bin];
                }
                joint=fmin(joint,value);
            }
            expected=joint<10?rough+.65*(.2*old+.8*joint-rough):rough;
        }
#endif
        if(!(fabs(penF[x*SZ+y]-expected)<1e-5)){
            fprintf(stderr,"trial %d pair %d %d got %.9g expected %.9g\n",trial,x,y,penF[x*SZ+y],expected);exit(1);
        }
    }
}
int main(void){
    int sizes[]={2,7,19,24,25,41};
    for(int i=0;i<120;i++)checkPrices(sizes[i%6],i);
    int boundarySizes[]={1,63,257,500};
    for(int i=0;i<4;i++)checkPrices(boundarySizes[i],120+i);
    return 0;
}
"""
def main():
    default = Path(__file__).resolve().parents[1] / "solution_dev.cpp"
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("source", type=Path, nargs="?", default=default)
    models = parser.add_mutually_exclusive_group()
    models.add_argument("--base", action="store_true", help="check the original v24/v26 directed prices")
    models.add_argument("--joint", action="store_true", help="check v25 joint reinsertion prices")
    args = parser.parse_args()
    source = args.source
    with tempfile.TemporaryDirectory() as tmp:
        work = Path(tmp)
        (work / "solver.cpp").write_bytes(source.read_bytes())
        (work / "check.cpp").write_text(HARNESS)
        for extra_flags in ([], ["-U__SSE2__"]):
            subprocess.run(["g++", "-std=c++17", "-O2", f"-DJOINT_PRICING={int(args.joint)}", f"-DBALANCED_PRICING={int(not (args.base or args.joint))}", *extra_flags, "check.cpp", "-o", "check"],
                           cwd=work, check=True)
            subprocess.run([work / "check"], cwd=work, check=True)
    print("Directed prices matched the scalar reference on 124 inputs in both SIMD and scalar builds.")
if __name__ == "__main__":
    main()
