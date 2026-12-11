/* CF 2291A. See tools/solution_dev.cpp. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>
#ifdef __SSE2__
#include <emmintrin.h>
#endif
#define X double
#define Y static
#define ZR return
#define Z int
#define ZO prefO
#define ZP prefP
#define ZQ perm
#define Z00 continue
#define Z01 unsigned
#define Z02 float
#define Z03 setState
#define Z04 bestPerm
#define Z05 sizeof
#define Z06 elapsed
#define Z07 curCost
#define Z08 incoming
#define Z09 const
#define Z10 edgeLoss
#define Z11 hasPrec
#define Z12 limitLoss
#define Z13 while
#define Z14 haveDual
#define Z15 copyOrder
#define Z16 threshold
#define Z17 hasWin
#define Z18 inline
#define HA pStart
#define HB sStart
#define HC bestOutW
#define HD best
#define HE pos
#define HF scale
#define HG u32
#define HH ewf
#define HI memcpy
#define HJ trial
#define HK start
#define HL noteBest
#define HM rnd32
#define HN invBe
#define HO blockedThreshold
#define HP objective
#define HQ bestInW
#define HR depth
#define HS getBit
#define HT refineFragments
#define HU gBestTot
#define HV required
#define HW stampCur
#define HX fragmentLen
#define HY nCandP
#define HZ nCandS
#define Ha arcValue
#define Hb fullEval
#define Hc slack
#define Hd choices
#define He collect
#define Hf hiDepth
#define Hg sAdj
#define Hh candPW
#define Hi candSW
#define Hj charge
#define Hk gOfThr
#define Hl gainEdge
#define Hm pAdj
#define Hn reach
#define Ho right
#define Hp tmpBuf
#define Hq width
#define Hr validExchange
#define Hs lpAg
#define Ht bestF
#define Hu fsAg
#define Hv loDepth
#define Hw refineWindow
#define Hx searchWindow
#define Hy windowLambda
#define Hz slL
#define J00 void
#define J01 size_t
#define J02 costMode
#define J03 outgoing
#define J04 incomingBias
#define J05 remaining
#define J06 samples
#define J07 cutPos
#define J08 mask
#define J09 haveBest
#define J10 outgoingBias
#define J11 chosen
#define J12 break
#define J13 readInt
#define J14 else
#define J15 centeredRanks
#define J16 applyExchange
#define J17 reverse
#define J18 previous
#define J19 inPos
#define J20 joinEpoch
#define J21 inversionBudget
#define J22 likelihood
#define J23 improved
#define J24 inBuf
#define J25 placed
#define J26 offset
#define J27 tryExchange
#define J28 weakestEdge
#define J29 costDescent
typedef long long ll;typedef Z01 long long ull;typedef Z01 Z HG;
#define CLEAR(array) memset((array),0,Z05(array))
#define SZ 512
#define MAXM 5008
#define KG 16
#define KL 4
#define KC (KG+KL)
Y Z reciprocal;Y Z kG=8,kL=KL;
#define TIME_LIMIT 4.82
#define WALL_EXTRA 2.68
Y Z N,M;Y ll L0,Bud,Qsum;Y Z OO[SZ],PI[SZ],PO[SZ];Y HG W[SZ*SZ];Y Z lo[SZ],hi[SZ];Y Z lo0[SZ],hi0[SZ];Y Z eu[MAXM],ev[MAXM];
Y Z HB[SZ+1],Hg[MAXM],HA[SZ+1],Hm[MAXM];Y ull Hn[SZ][8],ancs[SZ][8];Y ull canF[SZ][8];Y Z topo[SZ];Y clock_t clk0;
#ifdef _WIN64
typedef struct {Z01 long lo,hi;} WinFt;
extern J00 *winProc(J00) __asm__("GetCurrentProcess");
extern Z winTimes(J00 *, WinFt *, WinFt *, WinFt *, WinFt *) __asm__("GetProcessTimes");
#endif
Y X Z06(J00){X w;w=(X)(clock()-clk0)/CLOCKS_PER_SEC;
#ifdef _WIN64
{WinFt a,b,k,u;if(winTimes(winProc(),&a,&b,&k,&u)){X c=(((X)k.hi+(X)u.hi)*4294967296.0+(X)k.lo+(X)u.lo)*1e-7;ZR c>w-WALL_EXTRA?c:w-WALL_EXTRA;}}
#endif
ZR w;}Y ull rngS=0x9E3779B97F4A7C15ULL;Y Z18 ull rng(J00){rngS ^= rngS>>12;rngS ^= rngS<<25;rngS ^= rngS>>27;ZR rngS*0x2545F4914F6CDD1DULL;}
Y Z18 Z HM(HG r,Z n){ZR (Z)(((ull)r*(ull)(HG)n)>>32);}Y Z popc(ull x){Z c=0;Z13(x){x&=x-1;c++;} ZR c;}
Y Z18 Z HS(Z09 ull *b,Z i){ZR (Z)((b[i>>6]>>(i & 63)) & 1ULL);}Y Z18 J00 setBit(ull *b,Z i){b[i>>6]|=1ULL<<(i & 63);}Y char *J24;
Y J01 inLen,J19;Y J00 readAll(J00){J01 cap=(J01)1<<22,n=0;J24=(char *)malloc(cap+1);for(;;){J01 got=fread(J24+n,1,cap-n,stdin);n+=got;if(n<cap) J12;
cap <<= 1;J24=(char *)realloc(J24,cap+1);}J24[n]=0;inLen=n;J19=0;}
Y Z18 J00 skipWs(J00) { Z13 (J19 < inLen && (Z01 char)J24[J19] <= ' ') J19++; }
Y ll J13(J00){ll v=0;skipWs();
	Z13 (J19 < inLen && J24[J19] >= '0' && J24[J19] <= '9') v = v * 10 + (J24[J19++] - '0');
ZR v;}Y Z readMilli(J00){Z v=0;skipWs();
	Z13 (J19 < inLen && J24[J19] >= '0' && J24[J19] <= '9') v = v * 10 + (J24[J19++] - '0');
v*=1000;
	if (J19 < inLen && J24[J19] == '.') {
Z mul=100;J19++;
	Z13 (J19 < inLen && J24[J19] >= '0' && J24[J19] <= '9') {
	v += (J24[J19++] - '0') * mul;
mul/=10;}}ZR v;}Y J00 readInput(J00){Z i,j;readAll();N=(Z)J13();L0=J13();Bud=J13();Qsum=0;for(i=0;i<N;i++){Qsum+=readMilli();
OO[i]=(Z)J13();PI[i]=(Z)J13();PO[i]=(Z)J13();}for(i=0;i<N;i++) for(j=0;j<N;j++) W[i*SZ+j]=(HG)readMilli()<<12;
for(i=0;i<N;i++) for(j=0;j<N;j++) W[i*SZ+j]|=(HG)readMilli();M=(Z)J13();if(M>MAXM-8) M=MAXM-8;for(i=0;i<M;i++){eu[i]=(Z)J13()-1;ev[i]=(Z)J13()-1;}
for(i=0;i<N;i++){lo0[i]=(Z)J13();hi0[i]=(Z)J13();}free(J24);}Y J00 preprocess(J00){
Y Z rs[SZ+1],ra[MAXM],fillp[SZ+1],indeg[SZ],queue[SZ],inTopo[SZ],ku[MAXM],kv[MAXM];Z i,t,w,qh=0,qt=0,m2=0;for(i=0;i<M;i++) rs[eu[i]+1]++;for(i=0;i<N;i++) rs[i+1]+=rs[i];
HI(fillp,rs,Z05(rs));for(i=0;i<M;i++) ra[fillp[eu[i]]++]=ev[i];for(i=0;i<M;i++) indeg[ev[i]]++;for(i=0;i<N;i++) if(!indeg[i]) queue[qt++]=i;Z13(qh<qt){Z u=queue[qh++];
inTopo[u]=1;for(t=rs[u];t<rs[u+1];t++) if(--indeg[ra[t]]==0) queue[qt++]=ra[t];}for(i=0;i<N;i++) if(!inTopo[i]) queue[qt++]=i;HI(topo,queue,Z05(Z)*(J01)N);
for(t=N-1;t>=0;t--){Z u=topo[t],e;for(e=rs[u];e<rs[u+1];e++){Z v=ra[e];for(w=0;w<8;w++) Hn[u][w]|=Hn[v][w];setBit(Hn[u],v);}}
for(i=0;i<N;i++){Z v;for(v=0;v<N;v++) if(HS(Hn[i],v)) setBit(ancs[v],i);}for(i=0;i<N;i++){ull un[8];Z e;CLEAR(un);
for(e=rs[i];e<rs[i+1];e++) for(w=0;w<8;w++) un[w]|=Hn[ra[e]][w];for(e=rs[i];e<rs[i+1];e++) if(!HS(un,ra[e])){ku[m2]=i;kv[m2]=ra[e];m2++;}}CLEAR(HB);CLEAR(HA);
for(i=0;i<m2;i++){HB[ku[i]+1]++;HA[kv[i]+1]++;}for(i=0;i<N;i++){HB[i+1]+=HB[i];HA[i+1]+=HA[i];}HI(fillp,HB,Z05(HB));
for(i=0;i<m2;i++) Hg[fillp[ku[i]]++]=kv[i];HI(fillp,HA,Z05(HA));for(i=0;i<m2;i++) Hm[fillp[kv[i]]++]=ku[i];for(i=0;i<N;i++){Z na=0,nd=0;
for(w=0;w<8;w++){na+=popc(ancs[i][w]);nd+=popc(Hn[i][w]);}lo[i]=lo0[i]>na+1?lo0[i]:na+1;hi[i]=hi0[i]<N-nd?hi0[i]:N-nd;}for(t=0;t<N;t++){Z u=topo[t],e;
for(e=HB[u];e<HB[u+1];e++) if(lo[Hg[e]]<lo[u]+1) lo[Hg[e]]=lo[u]+1;}for(t=N-1;t>=0;t--){Z u=topo[t],e;
for(e=HB[u];e<HB[u+1];e++) if(hi[u]>hi[Hg[e]]-1) hi[u]=hi[Hg[e]]-1;}for(i=0;i<N;i++){Z y;for(y=0;y<N;y++){Z a,b,ok=1;if(y==i||HS(Hn[y],i)) Z00;
for(w=0;w<8&&ok;w++) if(Hn[i][w] & ancs[y][w]) ok=0;if(!ok) Z00;a=lo[i]>lo[y]-1?lo[i]:lo[y]-1;b=hi[i]<hi[y]-1?hi[i]:hi[y]-1;if(a<=b) setBit(canF[i],y);}}}
Y Z ZQ[SZ+2];Y Z HE[SZ+1];Y X ZO[SZ+2],ZP[SZ+2];Y X dOO[SZ+1],dPI[SZ+1];Y Z Hz[SZ+2],slR[SZ+2];Y Z02 LW[SZ*SZ],LWT[SZ*SZ];
Y Z02 HH[SZ+2];Y Z lwKind=-1;Y ll curG,curE,Z07,gRef;Y X curF,invB,HN,Hc,curT;Y X gMu=1.0;Y X muRate=0.03,muMax=200.0;
Y Z nUp,nBlk;Y Z J02;Y Z Z04[SZ+2];Y X Ht;Y Z J09;Y Z Hp[SZ+2];Y Z02 tmpF[SZ+2];
#define LOGN 4096
Y X logTab[LOGN];Y Z candS[SZ+1][KC],candP[SZ+1][KC],HZ[SZ+1],HY[SZ+1];Y Z02 Hi[SZ+1][KC],Hh[SZ+1][KC];
Y J00 Hb(Z09 Z *p,ll *G,ll *E,ll *C){ll g=0,e=0,c=0,tok=L0;Z k;for(k=1;k<=N;k++){Z x=p[k];c+=(ll)PI[x]*tok+(ll)PO[x]*OO[x];tok+=OO[x];
if(k>1){HG w=W[p[k-1]*SZ+x];g+=(ll)(w>>12);e+=(ll)(w & 4095);}}*G=g;*E=e;*C=c;}Y X HP(ll G,ll E,ll C){
ZR log((X)(Qsum+G)+1e-9)-(X)C*invB-2e-6*(X)E;}Y Z18 X Ha(HG weight,X HF){ZR (weight>>12)*HF-2e-6*(weight&4095);}
Y X J10[SZ],J04[SZ];Y Z J15;Y J00 estimateBias(X HF){X total=0,squares=0,between=0;
for(Z x=0;x<N;x++) for(Z y=0;y<N;y++) if(x!=y){X v=Ha(W[x*SZ+y],HF);J10[x]+=v;J04[y]+=v;total+=v;squares+=v*v;}X avg=total/(N*(N-1));
for(Z x=0;x<N;x++){X out=J10[x]/(N-1)-avg;X in=J04[x]/(N-1)-avg;between+=out*out+in*in;J10[x]=0.8*out;J04[x]=0.8*in;}
X spread=squares-total*avg;J15=spread>0&&between*(N-1)>0.16*spread;}Y J00 fillLW(J00){Z x,y,p;if(J02){if(lwKind!=0){CLEAR(LW);CLEAR(LWT);lwKind=0;}
for(p=0;p<=N;p++) HH[p]=0;ZR;}{X lam=1.0/((X)(Qsum+curG)+1e-9);gRef=curG;lwKind=1;for(x=0;x<N;x++){Z09 HG *w=W+x*SZ;Z02 *o=LW+x*SZ;if(J15){
X out=J10[x];for(y=0;y<N;y++)o[y]=(Z02)(Ha(w[y],lam)-out-J04[y]);o[N]=LWT[N*SZ+x]=(Z02)-out;LW[N*SZ+x]=LWT[x*SZ+N]=(Z02)-J04[x];
}J14 for(y=0;y<N;y++) o[y]=(Z02)(Ha(w[y],lam));}for(x=0;x<N;x+=16) for(y=0;y<N;y+=16){Z x1=x+16<N?x+16:N,y1=y+16<N?y+16:N,u,v;
for(u=x;u<x1;u++) for(v=y;v<y1;v++) LWT[v*SZ+u]=LW[u*SZ+v];}}for(p=0;p<=N;p++) HH[p]=LW[ZQ[p]*SZ+ZQ[p+1]];}Y Z18 Z lwStale(J00){X d=(X)(curG-gRef);
if(d<0) d=-d;ZR d>0.01*((X)(Qsum+gRef)+1.0);}Y J00 refreshF(J00){curF=J02?-(X)Z07*invB:HP(curG,curE,Z07);
Hc=J02?1e300:(X)(Bud-Z07);}Y J00 precPlaces(J00);Y J00 bkFix(Z a,Z b);Y J00 Z03(Z09 Z *ord){Z p;ZQ[0]=N;ZQ[N+1]=N;
ZO[0]=0;ZP[0]=0;for(p=1;p<=N;p++){Z x=ord[p];ZQ[p]=x;HE[x]=p;ZO[p]=ZO[p-1]+OO[x];ZP[p]=ZP[p-1]+PI[x];Hz[p]=p-lo0[x];slR[p]=hi0[x]-p;}
Hb(ZQ,&curG,&curE,&Z07);if(J02||lwKind!=1||lwStale()) fillLW();J14 for(p=0;p<=N;p++) HH[p]=LW[ZQ[p]*SZ+ZQ[p+1]];HN=invB*gMu;refreshF();precPlaces();
bkFix(1,N);}Y J00 Z15(Z *to,Z09 Z *from){HI(to,from,(N+2)*Z05(*to));}Y Z18 J00 HL(J00){if(Hc<0) ZR;
if(!J09||curF>Ht){J09=1;Ht=curF;Z15(Z04,ZQ);}}Y Z Z11,Z17,hasCons;Y Z Hu[SZ+1],Hs[SZ+1];Y J00 precRefS(Z u){
Z e,f=N+1,a=N;for(e=HB[u];e<HB[u+1];e++){Z s=Hg[e],q=HE[s];if(q<f){f=q;a=s;}}Hu[u]=a;}Y J00 precRefP(Z w){Z e,l=0,a=N+1;
for(e=HA[w];e<HA[w+1];e++){Z s=Hm[e],q=HE[s];if(q>l){l=q;a=s;}}Hs[w]=a;}Y J00 precPlaces(J00){Z x;HE[N]=N+1;HE[N+1]=0;
for(x=0;x<N;x++){precRefS(x);precRefP(x);}}Y Z18 J00 precMovedL(Z v){Z t=HE[v],e;for(e=HA[v];e<HA[v+1];e++){Z u=Hm[e];if(t<HE[Hu[u]]) Hu[u]=v;}
for(e=HB[v];e<HB[v+1];e++){Z w=Hg[e];if(Hs[w]==v) precRefP(w);}}Y Z18 J00 precMovedR(Z v){Z t=HE[v],e;
for(e=HB[v];e<HB[v+1];e++){Z w=Hg[e];if(t>HE[Hs[w]]) Hs[w]=v;}for(e=HA[v];e<HA[v+1];e++){Z u=Hm[e];if(Hu[u]==v) precRefS(u);}}
Y Z Hr(Z i,Z j,Z k){Z lenL=j-i+1,lenR=k-j,p,e;if(Z17){for(p=i;p<=j;p++) if(slR[p]<lenR) ZR 0;for(p=j+1;p<=k;p++) if(Hz[p]<lenL) ZR 0;}
if(!Z11) ZR 1;if(lenL<=lenR){for(p=i;p<=j;p++){Z u=ZQ[p],f=HE[Hu[u]];if(f>k) Z00;if(f>j) ZR 0;
for(e=HB[u];e<HB[u+1];e++){Z q=HE[Hg[e]];if(q>j&&q<=k) ZR 0;}}} J14 {for(p=j+1;p<=k;p++){Z v=ZQ[p],l=HE[Hs[v]];if(l<i) Z00;if(l<=j) ZR 0;
for(e=HA[v];e<HA[v+1];e++){Z q=HE[Hm[e]];if(q>=i&&q<=j) ZR 0;}}}ZR 1;}Y J00 J16(Z i,Z j,Z k){Z lenL=j-i+1,lenR=k-j,p;if(lenL<=lenR){
HI(Hp,ZQ+i,Z05(Z)*(J01)lenL);memmove(ZQ+i,ZQ+j+1,Z05(Z)*(J01)lenR);HI(ZQ+i+lenR,Hp,Z05(Z)*(J01)lenL);} J14 {
HI(Hp,ZQ+j+1,Z05(Z)*(J01)lenR);memmove(ZQ+i+lenR,ZQ+i,Z05(Z)*(J01)lenL);HI(ZQ+i,Hp,Z05(Z)*(J01)lenR);}for(p=i;p<=k;p++){
Z x=ZQ[p];HE[x]=p;ZO[p]=ZO[p-1]+dOO[x];ZP[p]=ZP[p-1]+dPI[x];Hz[p]=p-lo0[x];slR[p]=hi0[x]-p;}if(Z17) bkFix(i,k);if(Z11){Z m=i+lenR;
if(lenR<=lenL){for(p=i;p<m;p++) precMovedL(ZQ[p]);}J14 {for(p=m;p<=k;p++) precMovedR(ZQ[p]);}}}Y J00 doExchange(Z i,Z j,Z k,X dC){
Z a=ZQ[i-1],b=ZQ[i],c=ZQ[j],d=ZQ[j+1],e=ZQ[k],f=ZQ[k+1];Z lenL=j-i+1,lenR=k-j;HG wo=W[a*SZ+b]+W[c*SZ+d]+W[e*SZ+f],wn=W[a*SZ+d]+W[e*SZ+b]+W[c*SZ+f];
if(lenL>1) HI(tmpF,HH+i,Z05(Z02)*(J01)(lenL-1));if(lenR>1) memmove(HH+i,HH+j+1,Z05(Z02)*(J01)(lenR-1));
if(lenL>1) HI(HH+i+lenR,tmpF,Z05(Z02)*(J01)(lenL-1));HH[i-1]=LW[a*SZ+d];HH[i+lenR-1]=LW[e*SZ+b];HH[k]=LW[c*SZ+f];J16(i,j,k);
curG+=(ll)(wn>>12)-(ll)(wo>>12);curE+=(ll)(wn & 4095)-(ll)(wo & 4095);Z07+=(ll)dC;refreshF();HL();}Y Z18 Z acceptDelta(X d){if(d>=0) ZR 1;
ZR d>curT*logTab[rng()>>52];}Y Z J27(Z i,Z j,Z k){X OL=ZO[j]-ZO[i-1],PL=ZP[j]-ZP[i-1],OR_=ZO[k]-ZO[j],PR=ZP[k]-ZP[j];
X dC=OR_*PL-OL*PR,d;if(dC>0){nUp++;if(dC>Hc){nBlk++;ZR 0;}}d=(X)LW[ZQ[i-1]*SZ+ZQ[j+1]]+(X)LW[ZQ[k]*SZ+ZQ[i]]+(X)LW[ZQ[j]*SZ+ZQ[k+1]]
- (X)HH[i-1]-(X)HH[j]-(X)HH[k]-dC*HN;if(!acceptDelta(d)) ZR 0;if(!Hr(i,j,k)) ZR 0;doExchange(i,j,k,dC);ZR 1;}
Y J00 swapLight(Z a,Z b,X dC){Z x=ZQ[a],y=ZQ[b],A=ZQ[a-1],Cn=ZQ[a+1],Dp=ZQ[b-1],Fn=ZQ[b+1],p;HG wo=W[A*SZ+x]+W[x*SZ+Cn]+W[Dp*SZ+y]+W[y*SZ+Fn];
HG wn=W[A*SZ+y]+W[y*SZ+Cn]+W[Dp*SZ+x]+W[x*SZ+Fn];X dO=dOO[y]-dOO[x],dP=dPI[y]-dPI[x];ZQ[a]=y;ZQ[b]=x;HE[y]=a;HE[x]=b;if(Z11){precMovedL(y);precMovedR(x);}
HH[a-1]=LW[A*SZ+y];HH[a]=LW[y*SZ+Cn];HH[b-1]=LW[Dp*SZ+x];HH[b]=LW[x*SZ+Fn];for(p=a;p<b;p++){ZO[p]+=dO;ZP[p]+=dP;}
Hz[a]=a-lo0[y];slR[a]=hi0[y]-a;Hz[b]=b-lo0[x];slR[b]=hi0[x]-b;if(Z17){bkFix(a,a);bkFix(b,b);}
curG+=(ll)(wn>>12)-(ll)(wo>>12);curE+=(ll)(wn & 4095)-(ll)(wo & 4095);Z07+=(ll)dC;Hc-=dC;}Y J00 doSwap(Z a,Z b,X dC){swapLight(a,b,dC);refreshF();HL();}
Y Z trySwap(Z a,Z b){Z x,y,dist;X sOM,sPM,dC,d;if(a>b){Z t=a;a=b;b=t;}if(a==b) ZR 0;if(b==a+1) ZR J27(a,a,b);x=ZQ[a];y=ZQ[b];dist=b-a;
if(slR[a]<dist||Hz[b]<dist) ZR 0;if(Z11&&(HE[Hu[x]]<=b||HE[Hs[y]]>=a)) ZR 0;sOM=ZO[b-1]-ZO[a];sPM=ZP[b-1]-ZP[a];
dC=(dPI[x]-dPI[y])*sOM+(dOO[y]-dOO[x])*sPM+dOO[y]*dPI[x]-dOO[x]*dPI[y];if(dC>0){nUp++;if(dC>Hc){nBlk++;ZR 0;}}
d=(X)LW[ZQ[a-1]*SZ+y]+(X)LW[y*SZ+ZQ[a+1]]+(X)LW[ZQ[b-1]*SZ+x]+(X)LW[x*SZ+ZQ[b+1]]
- (X)HH[a-1]-(X)HH[a]-(X)HH[b-1]-(X)HH[b]-dC*HN;if(!acceptDelta(d)) ZR 0;doSwap(a,b,dC);ZR 1;}
#define LIM_ADD(n)
Y Z bkR[SZ/16+2],bkL[SZ/16+2];Y Z winLong=48;Y X limG=1.5;Y J00 bkFix(Z a,Z b){Z t,u;for(t=a>>4;t<=b>>4;t++){
Z u0=t<<4,u1=u0+15,mr=1<<30,ml=1<<30;if(u0<1) u0=1;if(u1>N) u1=N;for(u=u0;u<=u1;u++){if(slR[u]<mr) mr=slR[u];if(Hz[u]<ml) ml=Hz[u];}bkR[t]=mr;bkL[t]=ml;}}
Y Z minOver(Z09 Z *v,Z09 Z *bk,Z a,Z b){Z m=1<<30,t;if(b-a<24){for(t=a;t<=b;t++) if(v[t]<m) m=v[t];LIM_ADD((b-a+2)>>1);ZR m;}{Z ba=(a+15)>>4,bb=(b+1)>>4;
for(t=a;t<(ba<<4);t++) if(v[t]<m) m=v[t];for(t=ba;t<bb;t++) if(bk[t]<m) m=bk[t];for(t=bb<<4;t<=b;t++) if(v[t]<m) m=v[t];LIM_ADD(8+((bb-ba)>>1));}ZR m;}
Y Z rP,rQ,rL,aV,aStop,cV,cStop,aCap,cCap,capKnown,rOut,rSteps,rCnt;Y X limC=0;Y Z limM(Z p,Z q,Z *kHiOut,Z *iLoOut){Z L=q-1-p,kHi=N,iLo=1,t,e;
if(Z17){if(Hz[q]<L) kHi=q-1;if(slR[p]<L) iLo=p+1;}if(Z11){if(HE[Hs[ZQ[q]]]>p) kHi=q-1;if(HE[Hu[ZQ[p]]]<q) iLo=p+1;}if(kHi<q&&iLo>p) ZR 0;for(t=p+1;t<q;t++){
if(Z17){if(q-1+slR[t]<kHi) kHi=q-1+slR[t];if(p+1-Hz[t]>iLo) iLo=p+1-Hz[t];}if(Z11){Z u=ZQ[t],f=HE[Hu[u]],l=HE[Hs[u]];if(f<=kHi){
if(f<q){f=N+1;for(e=HB[u];e<HB[u+1];e++){Z z=HE[Hg[e]];if(z>=q&&z<f) f=z;}}if(f-1<kHi) kHi=f-1;}if(l>=iLo){
if(l>p){l=0;for(e=HA[u];e<HA[u+1];e++){Z z=HE[Hm[e]];if(z<=p&&z>l) l=z;}}if(l+1>iLo) iLo=l+1;}}if(kHi<q&&iLo>p){LIM_ADD(t-p);ZR 0;}}LIM_ADD(L);if(Z17){
for(t=q;t<=kHi&&Hz[t]>=L;t++){}LIM_ADD(t-q);kHi=t-1;for(t=p;t>=iLo&&slR[t]>=L;t--){}LIM_ADD(p-t);iLo=t+1;if(kHi<q&&iLo>p) ZR 0;}*kHiOut=kHi;*iLoOut=iLo;ZR 1;}
Y J00 rowCaps(J00){aCap=rQ-1+minOver(slR,bkR,rP+1,rQ-1);cCap=rP+1-minOver(Hz,bkL,rP+1,rQ-1);capKnown=1;}Y Z18 Z okA(Z k){Z13(aV<k){Z t=aV+1;
if(aStop) ZR 0;LIM_ADD(1);rSteps++;if(Z17&&Hz[t]<rL){aStop=1;ZR 0;}if(Z11){Z w=ZQ[t],l=HE[Hs[w]],e;if(l>rP){if(l<rQ){aStop=1;ZR 0;}
for(e=HA[w];e<HA[w+1];e++){Z z=HE[Hm[e]];if(z>rP&&z<rQ){aStop=1;ZR 0;}}}}aV=t;}if(Z17){if(!capKnown) rowCaps();if(k>aCap) ZR 0;}ZR 1;}
Y Z18 Z okC(Z i){Z13(cV>i){Z t=cV-1;if(cStop) ZR 0;LIM_ADD(1);rSteps++;if(Z17&&slR[t]<rL){cStop=1;ZR 0;}if(Z11){Z v=ZQ[t],f=HE[Hu[v]],e;
if(f<rQ){if(f>rP){cStop=1;ZR 0;}for(e=HB[v];e<HB[v+1];e++){Z z=HE[Hg[e]];if(z>rP&&z<rQ){cStop=1;ZR 0;}}}}cV=t;}
if(Z17){if(!capKnown) rowCaps();if(i<cCap) ZR 0;}ZR 1;}Y Z bP,bQ,bLo,bHi,bA,bB,wA,wB;Y Z bMaxS[SZ+2],bMinP[SZ+2],bMinR[SZ+2],bMinL[SZ+2];
Y Z limB(Z p,Z q){Z jLo=q,jHi=p-1,e;bP=p;bQ=q;if(Z17){if(p-slR[q]>jLo) jLo=p-slR[q];if(q-1+Hz[p]<jHi) jHi=q-1+Hz[p];}if(Z11){Z y=ZQ[q],x=ZQ[p];
if(HE[Hu[y]]<=p){Z l=0;for(e=HB[y];e<HB[y+1];e++){Z z=HE[Hg[e]];if(z<=p&&z>l) l=z;} if(l>jLo) jLo=l;}
if(HE[Hs[x]]>=q){Z f=N+1;for(e=HA[x];e<HA[x+1];e++){Z z=HE[Hm[e]];if(z>=q&&z<f) f=z;} if(f-1<jHi) jHi=f-1;}}if(jLo>jHi) ZR 0;
bLo=jLo;bHi=jHi;bA=q-1;bB=p+1;wA=q-1;wB=p+1;bMaxS[q-1]=0;bMinP[p+1]=1<<30;bMinR[q-1]=1<<30;bMinL[p+1]=1<<30;ZR 1;}Y Z18 Z okB(Z j){Z e;if(j<bLo||j>bHi) ZR 0;
if(Z11){if(bA<j&&bB>j+1){if(bMaxS[bA]>j||bMinP[bB]<=j) ZR 0;if(j-bA<=bB-j-1){Z13(bA<j){Z t=++bA,z=bMaxS[t-1],u=ZQ[t];
if(HE[Hu[u]]<=bP) for(e=HB[u];e<HB[u+1];e++){Z w=HE[Hg[e]];if(w<=bP&&w>z) z=w;}bMaxS[t]=z;LIM_ADD(1);if(z>j) ZR 0;}} J14 {Z13(bB>j+1){
Z t=--bB,m=bMinP[t+1],v=ZQ[t];if(HE[Hs[v]]>=bQ) for(e=HA[v];e<HA[v+1];e++){Z w=HE[Hm[e]];if(w>=bQ&&w<m) m=w;}bMinP[t]=m;LIM_ADD(1);if(m<=j) ZR 0;}}}
if(bA>=j){if(bMaxS[j]>j) ZR 0;}J14 if(bMinP[j+1]<=j) ZR 0;}if(Z17){if(bP-bQ>=winLong) ZR minOver(slR,bkR,bQ,j)>=bP-j&&minOver(Hz,bkL,j+1,bP)>=j-bQ+1;
if(bMinR[wA<j?wA:j]<bP-j||bMinL[wB>j+1?wB:j+1]<j-bQ+1) ZR 0;Z13(wA<j){Z t=++wA,m=bMinR[t-1];if(slR[t]<m) m=slR[t];bMinR[t]=m;LIM_ADD(1);if(m<bP-j) ZR 0;}
Z13(wB>j+1){Z t=--wB,m=bMinL[t+1];if(Hz[t]<m) m=Hz[t];bMinL[t]=m;LIM_ADD(1);if(m<j-bQ+1) ZR 0;}}ZR 1;}
#define MAXC (2*KC+16)
Y Z cI[MAXC],cJ[MAXC],cK[MAXC],cM[MAXC];Y X cD[MAXC],cC[MAXC],cWt[MAXC];Y Z02 cE1[MAXC],cE2[MAXC],cE3[MAXC];Y Z stampA[SZ+2],stampB[SZ+2],HW;
#define PUT_S(aa,bb){ Z a_=(aa),b_=(bb),u_=ZQ[a_],v_=ZQ[b_],dist=b_-a_;\
if((!Z17||(slR[a_]>=dist&&Hz[b_]>=dist))&&(!Z11||(HE[Hu[u_]]>b_&&HE[Hs[v_]]<a_))){ \
X dC=(dPI[u_]-dPI[v_])*(ZO[b_-1]-ZO[a_])+(dOO[v_]-dOO[u_])*(ZP[b_-1]-ZP[a_])+dOO[v_]*dPI[u_]-dOO[u_]*dPI[v_];\
cI[n]=a_;cJ[n]=-1;cK[n]=b_;cC[n]=dC;\
cD[n]=(X)LW[ZQ[a_-1]*SZ+v_]+(X)LW[v_*SZ+ZQ[a_+1]]+(X)LW[ZQ[b_-1]*SZ+u_]+(X)LW[u_*SZ+ZQ[b_+1]] \
- (X)HH[a_-1]-(X)HH[a_]-(X)HH[b_-1]-(X)HH[b_]-dC*HN;n++;} }
#define bswN 4
#define pcS 1
#define bswGate 0.1
Y Z bswOn;Y Z putBsw(Z n,Z i1,Z i2,Z a){Z j1=i1+a-1,j2=i2+a-1,d=i2-i1,t,e;X OC,PC,OA,PA,OM,PM,dC;if(i1<1||j2>N||i2<j1+2||n>=MAXC) ZR n;
for(t=0;t<a;t++){Z u=ZQ[i1+t],v=ZQ[i2+t];if(slR[i1+t]<d||Hz[i2+t]<d) ZR n;if(Z11){
if(HE[Hu[u]]<=j2) for(e=HB[u];e<HB[u+1];e++){Z z=HE[Hg[e]];if(z>j1&&z<=j2) ZR n;}
if(HE[Hs[v]]>=i1) for(e=HA[v];e<HA[v+1];e++){Z z=HE[Hm[e]];if(z>=i1&&z<i2) ZR n;}}}
OC=ZO[j1]-ZO[i1-1];PC=ZP[j1]-ZP[i1-1];OA=ZO[j2]-ZO[i2-1];PA=ZP[j2]-ZP[i2-1];OM=ZO[i2-1]-ZO[j1];PM=ZP[i2-1]-ZP[j1];
dC=(PC-PA)*OM+(OA-OC)*PM+OA*PC-OC*PA;cI[n]=i1;cJ[n]=-4;cK[n]=i2;cM[n]=a;cC[n]=dC;
cD[n]=(X)LW[ZQ[i1-1]*SZ+ZQ[i2]]+(X)LW[ZQ[j2]*SZ+ZQ[j1+1]]+(X)LW[ZQ[i2-1]*SZ+ZQ[i1]]+(X)LW[ZQ[j1]*SZ+ZQ[j2+1]]
- (X)HH[i1-1]-(X)HH[j1]-(X)HH[i2-1]-(X)HH[j2]-dC*HN;ZR n+1;}Y Z nGS[SZ+1],nGP[SZ+1];Y Z inG=4,inL=2;Y Z badW=24;
#define LSPLIT(n,ng){ a1=(n);b0=b1=0;if(swaps!=1){ Z g_=(ng);if(g_>(n)) g_=(n);a1=inG<g_ ? inG : g_;b0=g_;b1=g_+inL<(n) ? g_+inL : (n);} }
#define LLOOP for(r=0;r<2;r++) for(t=r ? b0 : 0;t<(r ? b1 : a1);t++)
Y Z18 Z J28(Z09 Z02 *v,Z a,Z b,Z J17){Z09 Z02 *w=v+a;Z n=b-a+1,i,k=-1;Z02 mv=1e30f;
#ifdef __SSE2__
if(n>=8){__m128 m=_mm_loadu_ps(w);for(i=4;i+4<=n;i+=4) m=_mm_min_ps(m,_mm_loadu_ps(w+i));m=_mm_min_ps(m,_mm_loadu_ps(w+n-4));m=_mm_min_ps(m,_mm_shuffle_ps(m,m,0x4E));
m=_mm_min_ps(m,_mm_shuffle_ps(m,m,0x11));Z step=J17?-4:4;for(i=J17?n-4:0;i>=0&&i+4<=n;i+=step){Z01 z=(Z01)_mm_movemask_ps(_mm_cmpeq_ps(_mm_loadu_ps(w+i),m));
if(z) ZR a+i+(J17?31-__builtin_clz(z):__builtin_ctz(z));}mv=_mm_cvtss_f32(m);for(i+=J17?3:0;i>=0&&i<n;i+=J17?-1:1)
if(w[i]==mv) ZR a+i;}
#endif
for(Z h=0;h<n;h++){i=J17?n-1-h:h;if(w[i]<mv){mv=w[i];k=a+i;}}ZR k;}Y Z rowEnum(Z x,Z y,X wxy,Z swaps){Z p=HE[x],q=HE[y],n=0,t,r,a1,b0,b1;
X base;if(q==p+1) ZR 0;HW++;if(q>p+1){Z b=ZQ[p+1],c=ZQ[q-1],nb=HY[b],nc=HZ[c];
X OM=ZO[q-1]-ZO[p],PM=ZP[q-1]-ZP[p],oq=ZO[q-1],pq=ZP[q-1],op=ZO[p],pp=ZP[p];Z09 Z02 *inB=LWT+b*SZ,*outC=LW+c*SZ,*wb=Hh[b],*wc=Hi[c];
Z09 Z *lb=candP[b],*lc=candS[c];if(hasCons){rP=p;rQ=q;rL=q-1-p;rSteps=0;rOut=limG*(X)rL*(X)rL>limC||(++rCnt & 31)==0;
if(rOut){aV=q-1;cV=p+1;aStop=0;cStop=0;capKnown=0;}J14 {Z kHi=N,iLo=1;if(!limM(p,q,&kHi,&iLo)){nb=0;nc=0;kHi=q-1;iLo=p+1;}
aV=kHi;cV=iLo;aStop=1;cStop=1;capKnown=1;aCap=N+1;cCap=0;}}base=wxy-(X)HH[p]-(X)HH[q-1];
#define PUT_A(kk,win,wout){ Z k_=(kk);if(stampA[k_]!=HW&&(!hasCons||okA(k_))){ X dC=(ZO[k_]-oq)*PM-OM*(ZP[k_]-pq);stampA[k_]=HW;\
{ Z02 e2=(win),e3=(wout);cI[n]=p+1;cJ[n]=q-1;cK[n]=k_;cC[n]=dC;cE1[n]=(Z02)wxy;cE2[n]=e2;cE3[n]=e3;\
cD[n]=base+(X)e2+(X)e3-(X)HH[k_]-dC*HN;n++;} } }
#define PUT_C(ii,win,wout){ Z i_=(ii);if(stampB[i_]!=HW&&(!hasCons||okC(i_))){ X dC=OM*(pp-ZP[i_-1])-(op-ZO[i_-1])*PM;stampB[i_]=HW;\
{ Z02 e1=(win),e2=(wout);cI[n]=i_;cJ[n]=p;cK[n]=q-1;cC[n]=dC;cE1[n]=e1;cE2[n]=e2;cE3[n]=(Z02)wxy;\
cD[n]=base+(X)e1+(X)e2-(X)HH[i_-1]-dC*HN;n++;} } }
for(t=0;t<3&&q+t<=N;t++) PUT_A(q+t,inB[ZQ[q+t]],outC[ZQ[q+t+1]])
for(t=0;t<3&&p-t>=1;t++) PUT_C(p-t,inB[ZQ[p-t-1]],outC[ZQ[p-t]])
if(hasCons&&aStop&&cStop&&aV<q&&cV>p){nb=0;nc=0;}J14 if(badW>0){Z kb,lim=q+badW;if(lim>N) lim=N;kb=J28(HH,q+3,lim,0);if(kb>=0) PUT_A(kb,inB[ZQ[kb]],outC[ZQ[kb+1]])
lim=p-badW;if(lim<1) lim=1;kb=J28(HH,lim-1,p-4,1)+1;if(kb>0) PUT_C(kb,inB[ZQ[kb-1]],outC[ZQ[kb]])}LSPLIT(nb,nGP[b])
LLOOP {Z pe=HE[lb[t]];if(pe>=q) PUT_A(pe,wb[t],outC[ZQ[pe+1]])
J14 if(pe<p) PUT_C(pe+1,wb[t],outC[ZQ[pe+1]])}LSPLIT(nc,nGS[c])
LLOOP {Z pg=HE[lc[t]];if(pg>q) PUT_A(pg-1,inB[ZQ[pg-1]],wc[t])
J14 if(pg<=p) PUT_C(pg,inB[ZQ[pg-1]],wc[t])}if(swaps&&q>=p+3){PUT_S(p+1,q) PUT_S(p,q-1)}if(swaps&&bswOn){Z d=q-p-1,c1=slR[p+1]>=d&&Hz[q]>=d,c2=slR[p]>=d&&Hz[q-1]>=d;
if(c1 | c2) for(t=2;t<=bswN;t++){if(c1) n=putBsw(n,p+1,q,t);if(c2) n=putBsw(n,p-t+1,q-t,t);}}if(hasCons&&rOut) limC+=((X)rSteps*(X)rL-limC)*(1.0/64.0);} J14 {
Z a=ZQ[q-1],f=ZQ[p+1],na=HZ[a],nf=HY[f];Z09 Z02 *outA=LW+a*SZ,*inF=LWT+f*SZ,*wa=Hi[a],*wf=Hh[f];Z09 Z *la=candS[a],*lf=candP[f];
X oq=ZO[q-1],pq=ZP[q-1],op=ZO[p],pp=ZP[p];if(hasCons&&!limB(p,q)){na=0;nf=0;bLo=1;bHi=0;}base=wxy-(X)HH[q-1]-(X)HH[p];
#define PUT_B(jj,wout,win){ Z j_=(jj);if(stampA[j_]!=HW&&(!hasCons||okB(j_))){ X dC=(op-ZO[j_])*(ZP[j_]-pq)-(ZO[j_]-oq)*(pp-ZP[j_]);stampA[j_]=HW;\
{ Z02 e1=(wout),e3=(win);cI[n]=q;cJ[n]=j_;cK[n]=p;cC[n]=dC;cE1[n]=e1;cE2[n]=(Z02)wxy;cE3[n]=e3;\
cD[n]=base+(X)e1+(X)e3-(X)HH[j_]-dC*HN;n++;} } }
if(!hasCons||bLo<=bHi){for(t=0;t<3;t++){if(q+t<=p-1) PUT_B(q+t,outA[ZQ[q+t+1]],inF[ZQ[q+t]])
if(p-1-t>=q) PUT_B(p-1-t,outA[ZQ[p-t]],inF[ZQ[p-1-t]])}if(badW>0&&p-q>7){Z jb,lim=q+badW;if(lim>p-4) lim=p-4;jb=J28(HH,q+3,lim,0);
if(jb>=0) PUT_B(jb,outA[ZQ[jb+1]],inF[ZQ[jb]])
lim=p-1-badW;if(lim<q+3) lim=q+3;jb=J28(HH,lim,p-4,1);if(jb>=0) PUT_B(jb,outA[ZQ[jb+1]],inF[ZQ[jb]])}LSPLIT(na,nGS[a])
LLOOP {Z j=HE[la[t]]-1;if(j>=q&&j<=p-1) PUT_B(j,wa[t],inF[ZQ[j]])}LSPLIT(nf,nGP[f])
LLOOP {Z j=HE[lf[t]];if(j>=q&&j<=p-1) PUT_B(j,outA[ZQ[j+1]],wf[t])}}if(swaps&&p<N) PUT_S(q,p+1)
if(swaps&&q>1) PUT_S(q-1,p)
if(swaps&&bswOn){Z d=p+1-q,c1=p<N&&slR[q]>=d&&Hz[p+1]>=d,c2=q>1&&slR[q-1]>=d&&Hz[p]>=d;
if(c1 | c2) for(t=2;t<=bswN;t++){if(c1&&q+t-1<p) n=putBsw(n,q,p+1,t);if(c2&&p-t+1>q) n=putBsw(n,q-t,p-t+1,t);}}}ZR n;}Y X hu[SZ+2],hv[SZ+2],du[SZ+2],dv[SZ+2],lamD;
Y Z Z14=0,useDual=1;Y Z02 penF[SZ*SZ];Y X kapP=1.0,muD=1.0;Y Z usePen=1,pCon=1,preAP=1;Y X gEst=0.93;
Y Z cmpSmith(Z09 J00 *a,Z09 J00 *b);Y J00 buildPen(J00){Y Z o[SZ];X *I=(X *)malloc(Z05(X)*N*N);Z a,b,c;if(!I){usePen=0;ZR;}
for(a=0;a<N;a++) o[a]=a;qsort(o,(J01)N,Z05(Z),cmpSmith);for(a=0;a<N;a++) for(c=0;c<N;c++){Z u=o[a],z=o[c];
X d=(X)OO[u]*(X)PI[z]-(X)OO[z]*(X)PI[u];if(d<0) d=-d;if(pCon&&c!=a){Z zFirst=HS(ancs[u],z)||hi[z]<lo[u],zLast=HS(Hn[u],z)||lo[z]>hi[u];
if(c>a?zFirst:zLast) d=0;J14 if(c>a?zLast:zFirst) d=1e30;}I[a*N +c]=d;}for(a=0;a<N;a++){Z09 X *Ia=I+a*N;penF[o[a]*SZ+o[a]]=0;for(b=a+1;b<N;b++){Z09 X *Ib=I+b*N;
X sum=0;for(c=a+1;c<b;c++) sum+=Ia[c]<Ib[c]?Ia[c]:Ib[c];if(sum>1e30) sum=1e30;penF[o[a]*SZ+o[b]]=(Z02)(sum*invB);penF[o[b]*SZ+o[a]]=(Z02)((sum+Ia[b])*invB);}}free(I);}
#define CELLS 24
Y Z02 places[SZ][CELLS];Y J00 priceLocations(X blend){Z n=N<CELLS?N:CELLS;for(Z i=1;i<=N;i++){Z x=ZQ[i];Z02 *row=places[x];X lowest=1e50;
for(Z t=0;t<n;t++)row[t]=1e30f;Z left=HE[Hs[x]]+1,Ho=HE[Hu[x]]-1;if(left<lo[x])left=lo[x];if(Ho>hi[x])Ho=hi[x];for(Z k=1;k<=N;k++){X o,p;
if(k>=i){o=ZO[k]-ZO[i];p=ZP[k]-ZP[i];}J14 {o=ZO[k-1]-ZO[i-1];p=ZP[k-1]-ZP[i-1];}X value=(dPI[x]*o-dOO[x]*p)*invB;
Z miss=k<left?left-k:k>Ho?k-Ho:0;if(miss){X dist=miss/(X)N;value+=8*dist*dist/N+0.08/N;}Z t=(k-1)*n/N;if(value<row[t])row[t]=(Z02)value;
if(value<lowest)lowest=value;}for(Z t=0;t<n;t++)row[t]-=(Z02)lowest;}Y Z02 field[2][2][SZ][CELLS];for(Z J03=0;J03<2;J03++)
HI(field[0][J03],places,Z05(places));for(Z step=1;step<=2;step++){for(Z J03=0;J03<2;J03++){Z02 (*J18)[CELLS]=field[(step-1) & 1][J03];
Z02 (*next)[CELLS]=field[step & 1][J03];for(Z x=0;x<N;x++){Z02 *row=next[x];for(Z t=0;t<n;t++) row[t]=1e25f;Z count=J03?HZ[x]:HY[x];
for(Z i=0;i<count;i++){Z y=J03?candS[x][i]:candP[x][i];Z a=J03?x:y,b=J03?y:x;Z02 loss=(Z02)(-Ha(W[a*SZ+b],lamD)-du[a+1]-dv[b+1]);
for(Z t=0;t<n;t++){Z02 value=loss+J18[y][t]*gMu;if(value<row[t]) row[t]=value;}}Z02 low=row[0];for(Z t=1;t<n;t++) if(row[t]<low) low=row[t];for(Z t=0;t<n;t++)
row[t]=places[x][t]+(Z02)(0.6/gMu)*(row[t]-low);}}}Y X kernel[SZ][CELLS];X scaling[CELLS],mass[CELLS],bias[CELLS],thermal=0.1/N;for(Z t=0;t<n;t++) scaling[t]=1;
for(Z x=0;x<N;x++){X low=1e90;for(Z t=0;t<n;t++){X v=field[0][0][x][t]+field[0][1][x][t]-places[x][t];kernel[x][t]=v;if(v<low) low=v;}for(Z t=0;t<n;t++)
kernel[x][t]=exp(fmax(-45.,(low-kernel[x][t])/thermal));}for(Z it=0;it<48;it++){memset(mass,0,Z05(mass));for(Z x=0;x<N;x++){X sum=0;
for(Z t=0;t<n;t++) sum+=kernel[x][t]*scaling[t];X inv=1/sum;for(Z t=0;t<n;t++) mass[t]+=kernel[x][t]*inv;}for(Z t=0;t<n;t++){Z capacity=((t+1)*N+n-1)/n-(t*N+n-1)/n;
scaling[t]=capacity/mass[t];}}for(Z t=0;t<n;t++) bias[t]=-thermal*0.65*log(scaling[t]);for(Z side=0;side<2;side++) for(Z x=0;x<N;x++){Z02 *row=field[0][side][x];
X low=1e90;for(Z t=0;t<n;t++){row[t]+=(Z02)bias[t];if(row[t]<low) low=row[t];}for(Z t=0;t<n;t++) row[t]-=(Z02)low;}Y Z02 J22[2][SZ][CELLS];
X smooth=0.055/N;for(Z side=0;side<2;side++) for(Z x=0;x<N;x++){Z02 *p=J22[side][x];X sum=0;for(Z t=0;t<n;t++){
p[t]=(Z02)exp(fmax(-45.,-field[0][side][x][t]/smooth));sum+=p[t];}for(Z t=0;t<n;t++) p[t]/=(Z02)sum;}for(Z x=0;x<N;x++) for(Z y=x+1;y<N;y++){
Z02 forward=1e30f,back=1e30f;for(Z t=0;t<n;t++){Z02 v=field[0][0][x][t]+field[0][1][y][t];if(v<forward) forward=v;v=field[0][0][y][t]+field[0][1][x][t];if(v<back) back=v;}
X ab=0,ba=0;for(Z t=0;t<n;t++){ab+=J22[0][x][t]*J22[1][y][t];ba+=J22[0][y][t]*J22[1][x][t];}forward=.45*forward - .55*smooth*log(n*ab+1e-40);
back=.45*back - .55*smooth*log(n*ba+1e-40);X old=penF[x*SZ+y],J17=penF[y*SZ+x];X base=old<J17?old:J17;if(base<10){
penF[x*SZ+y]=(Z02)(old+blend*(forward-base));penF[y*SZ+x]=(Z02)(J17+blend*(back-base));}}}Y Z locW=0;
Y J00 insertCand(Z *lst,Z02 *val,Z *cnt,Z cap,Z y,Z02 v){Z t;if(*cnt==cap&&v<=val[cap-1]) ZR;t=*cnt<cap?*cnt:cap-1;
Z13(t>0&&val[t-1]<v){val[t]=val[t-1];lst[t]=lst[t-1];t--;}val[t]=v;lst[t]=y;if(*cnt<cap) (*cnt)++;}Y X sdu[SZ+2],sdv[SZ+2];Y Z rcG=-1;
Y Z18 __attribute__((always_inline)) J00 buildList(Z x,Z global,Z Z08){Z *ids=Z08?candP[x]:candS[x],*ng=Z08?nGP+x:nGS+x;
Z *count=Z08?HY+x:HZ+x;Z02 *weights=Z08?Hh[x]:Hi[x];Z09 Z02 *row=(Z08?LWT:LW)+x*SZ;if(global){Z n=0;for(Z y=0;y<N;y++){
Z a=Z08?y:x,b=Z08?x:y;if(!HS(canF[a],b))Z00;Z02 v=row[y];if(Z14&&useDual){Z k=a*SZ+b;HG w=W[k];
v=(Z02)(Ha(w,lamD)-muD*(X)penF[k]+du[a+1]+dv[b+1]);}insertCand(ids,weights,&n,kG,y,v);}*ng=n;}*count=*ng;if(locW<=0||kL<=0)ZR;
Z low=HE[x]-locW,high=HE[x]+locW,n=0;if(low<1)low=1;if(high>N)high=N;Z02 Z16=-3e38f;for(Z q=low;q<=high;q++){Z y=ZQ[q],a=Z08?y:x,b=Z08?x:y;
Z02 v=row[y];if(v<=Z16||y==x||!HS(canF[a],b))Z00;Z t=0;Z13(t<*ng&&ids[t]!=y)t++;if(t<*ng)Z00;insertCand(ids+*ng,weights+*ng,&n,kL,y,v);
if(n==kL)Z16=weights[*ng+kL-1];}*count+=n;}Y J00 buildCandidates(Z global){for(Z x=0;x<N;x++){buildList(x,global,0);buildList(x,global,1);}}
typedef struct {Z i,j,k,q,m;X d,c,of;Z02 e1,e2,e3;} ChCand;Y Z chDepth=12;Y Z chFirst=1;Y X HC[SZ+1],HQ[SZ+1],wMaxAll,wMaxB;
Y X rcThr=0.085;Y J00 bestEdges(J00){Z x,t;for(x=0;x<N;x++){for(t=0;t<HZ[x];t++) Hi[x][t]=LW[x*SZ+candS[x][t]];
for(t=0;t<HY[x];t++) Hh[x][t]=LW[candP[x][t]*SZ+x];HC[x]=-1e300;HQ[x]=-1e300;
for(t=0;t<nGS[x];t++) if((X)Hi[x][t]>HC[x]) HC[x]=(X)Hi[x][t];
for(t=0;t<nGP[x];t++) if((X)Hh[x][t]>HQ[x]) HQ[x]=(X)Hh[x][t];}HC[N]=0;HQ[N]=0;
if(Z14){X r=1.0/(((X)(Qsum+gRef)+1e-9)*lamD);for(x=0;x<=N;x++){sdu[x]=du[x+1]*r;sdv[x]=dv[x+1]*r;if(J15){sdu[x]+=J10[x];sdv[x]+=J04[x];}}}
wMaxAll=-1e300;for(x=0;x<N;x++) if(HC[x]>wMaxAll) wMaxAll=HC[x];wMaxB=0;
for(x=0;x<N;x++){if(HC[x]>wMaxB) wMaxB=HC[x];if(HQ[x]>wMaxB) wMaxB=HQ[x];}}Y J00 applyLight(Z i,Z j,Z k,X dC,Z02 e1,Z02 e2,Z02 e3){
Z lenL=j-i+1,lenR=k-j;{Z a=ZQ[i-1],b=ZQ[i],c=ZQ[j],d=ZQ[j+1],e=ZQ[k],f=ZQ[k+1];HG wo=W[a*SZ+b]+W[c*SZ+d]+W[e*SZ+f],wn=W[a*SZ+d]+W[e*SZ+b]+W[c*SZ+f];
curG+=(ll)(wn>>12)-(ll)(wo>>12);curE+=(ll)(wn & 4095)-(ll)(wo & 4095);Z07+=(ll)dC;}if(lenL>1) HI(tmpF,HH+i,Z05(Z02)*(J01)(lenL-1));
if(lenR>1) memmove(HH+i,HH+j+1,Z05(Z02)*(J01)(lenR-1));if(lenL>1) HI(HH+i+lenR,tmpF,Z05(Z02)*(J01)(lenL-1));HH[i-1]=e1;HH[i+lenR-1]=e2;HH[k]=e3;
J16(i,j,k);Hc-=dC;}Y J00 bswLight(Z i1,Z i2,Z a,X dC){Z j1=i1+a-1,j2=i2+a-1,t,p;
HG wo=W[ZQ[i1-1]*SZ+ZQ[i1]]+W[ZQ[j1]*SZ+ZQ[j1+1]]+W[ZQ[i2-1]*SZ+ZQ[i2]]+W[ZQ[j2]*SZ+ZQ[j2+1]],wn;
for(t=0;t<a;t++){Z u=ZQ[i1+t];ZQ[i1+t]=ZQ[i2+t];ZQ[i2+t]=u;}for(t=0;t+1<a;t++){Z02 f=HH[i1+t];HH[i1+t]=HH[i2+t];HH[i2+t]=f;}
wn=W[ZQ[i1-1]*SZ+ZQ[i1]]+W[ZQ[j1]*SZ+ZQ[j1+1]]+W[ZQ[i2-1]*SZ+ZQ[i2]]+W[ZQ[j2]*SZ+ZQ[j2+1]];HH[i1-1]=LW[ZQ[i1-1]*SZ+ZQ[i1]];HH[j1]=LW[ZQ[j1]*SZ+ZQ[j1+1]];
HH[i2-1]=LW[ZQ[i2-1]*SZ+ZQ[i2]];HH[j2]=LW[ZQ[j2]*SZ+ZQ[j2+1]];for(p=i1;p<=j2;p++){Z x=ZQ[p];ZO[p]=ZO[p-1]+dOO[x];ZP[p]=ZP[p-1]+dPI[x];
if(p<=j1||p>=i2){HE[x]=p;Hz[p]=p-lo0[x];slR[p]=hi0[x]-p;}}bkFix(i1,j1);bkFix(i2,j2);if(Z11) for(t=0;t<a;t++){precMovedL(ZQ[i1+t]);precMovedR(ZQ[i2+t]);}
curG+=(ll)(wn>>12)-(ll)(wo>>12);curE+=(ll)(wn & 4095)-(ll)(wo & 4095);Z07+=(ll)dC;Hc-=dC;}Y J00 chCommit(J00){refreshF();HL();}
Y X gCum,HU,Hk;Y Z gHave,gCap,gNTop,gNoI,gNoJ,gNoK;Y ChCand gBc,gTop;
Y J00 chTake(Z i,Z j,Z k,X dC,X tot,Z02 e1,Z02 e2,Z02 e3){if(i==gNoI&&k==gNoK&&j==gNoJ) ZR;
if(tot>HU&&dC<=Hc&&(gNoK<0||tot>1e-10||tot<-1e-10)){HU=tot;gHave=1;gBc.i=i;gBc.j=j;gBc.k=k;gBc.d=tot-gCum;gBc.c=dC;gBc.e1=e1;gBc.e2=e2;gBc.e3=e3;ZR;}if(gCap){
Z q2=-1,cc=N,ff=N;X w=1e300,of;if(rcG>0&&Z14){
X r1=(X)e1+sdu[ZQ[i-1]]+sdv[ZQ[j+1]],r2=(X)e2+sdu[ZQ[k]]+sdv[ZQ[i]],r3=(X)e3+sdu[ZQ[j]]+sdv[ZQ[k+1]];if(i>1){w=r1;q2=i-1;}
if(r2<w){w=r2;q2=i+(k-j)-1;}if(k<N&&r3<w){w=r3;q2=k;}of=tot-w;} J14 {if(i>1){w=(X)e1;q2=i-1;cc=ZQ[i-1];ff=ZQ[j+1];}
if((X)e2<w){w=(X)e2;q2=i+(k-j)-1;cc=ZQ[k];ff=ZQ[i];}if(k<N&&(X)e3<w){w=(X)e3;q2=k;cc=ZQ[j];ff=ZQ[k+1];}
of=tot-w+(HC[cc]>HQ[ff]?HC[cc]:HQ[ff]);}if(of<=Hk) ZR;gTop.i=i;gTop.j=j;gTop.k=k;gTop.q=q2;gTop.d=tot-gCum;gTop.c=dC;gTop.of=of;
gTop.e1=e1;gTop.e2=e2;gTop.e3=e3;gNTop=1;Hk=of;}}
#define pcD 1
Y J00 chTakeSwap(Z i1,Z i2,Z a,X dC,X tot){Z j1=i1+a-1,j2=i2+a-1;Z kind=a==1?-1:-4;if(gNoJ==kind&&i1==gNoI&&i2==gNoK) ZR;
if(tot>HU&&dC<=Hc&&(gNoK<0||tot>1e-10||tot<-1e-10)){HU=tot;gHave=1;gBc.i=i1;gBc.j=kind;gBc.k=i2;gBc.m=a;gBc.d=tot-gCum;gBc.c=dC;ZR;}if(gCap){Z q2=-1,cc=N,ff=N;
X w=1e300,of,e;e=(X)LW[ZQ[i1-1]*SZ+ZQ[i2]];if(i1>1){w=e;q2=i1-1;cc=ZQ[i1-1];ff=ZQ[i2];}
e=(X)LW[ZQ[j2]*SZ+ZQ[j1+1]];if(e<w){w=e;q2=j1;cc=ZQ[j2];ff=ZQ[j1+1];}e=(X)LW[ZQ[i2-1]*SZ+ZQ[i1]];if(e<w){w=e;q2=i2-1;cc=ZQ[i2-1];ff=ZQ[i1];}
e=(X)LW[ZQ[j1]*SZ+ZQ[j2+1]];if(j2<N&&e<w){w=e;q2=j2;cc=ZQ[j1];ff=ZQ[j2+1];}of=tot-w+(HC[cc]>HQ[ff]?HC[cc]:HQ[ff]);if(of<=Hk) ZR;
gTop.i=i1;gTop.j=kind;gTop.k=i2;gTop.m=a;gTop.q=q2;gTop.d=tot-gCum;gTop.c=dC;gTop.of=of;gNTop=1;Hk=of;}}Y J00 chRow(Z x,Z y,X wxy){
Z n=rowEnum(x,y,wxy,pcD==2||(pcD==1&&Z17)||(pcD==3&&hasCons)?2:0),t,rg=rcG>0&&Z14;for(t=0;t<n;t++){if(cJ[t]<0) chTakeSwap(cI[t],cK[t],cJ[t]==-4?cM[t]:1,cC[t],gCum+cD[t]);
J14 {X tot=gCum+cD[t];if(tot<=HU){if(!gCap) Z00;if(!rg){Z02 m=cE1[t]<cE2[t]?cE1[t]:cE2[t];if(cE3[t]<m) m=cE3[t];if(tot-(X)m+wMaxB<=Hk) Z00;}}
chTake(cI[t],cJ[t],cK[t],cC[t],tot,cE1[t],cE2[t],cE3[t]);}}}Y Z chainRepair(Z q,X cum,Z HR,X thr,Z ni,Z nj,Z nk);
Y Z chFinish(X cum,Z HR,X thr){if(gHave){if(gBc.j==-4) bswLight(gBc.i,gBc.k,gBc.m,gBc.c);J14 if(gBc.j<0) swapLight(gBc.i,gBc.k,gBc.c);
J14 applyLight(gBc.i,gBc.j,gBc.k,gBc.c,gBc.e1,gBc.e2,gBc.e3);ZR 1;}if(gNTop&&gTop.j<0){ChCand z=gTop;if(z.j==-4) bswLight(z.i,z.k,z.m,z.c);J14 swapLight(z.i,z.k,z.c);
if(chainRepair(z.q,cum+z.d,HR+1,thr,z.i,z.j,z.k)) ZR 1;if(z.j==-4) bswLight(z.i,z.k,z.m,-z.c);J14 swapLight(z.i,z.k,-z.c);ZR 0;}if(gNTop){ChCand z=gTop;
Z lenR=z.k-z.j;Z02 o1=HH[z.i-1],o2=HH[z.j],o3=HH[z.k];applyLight(z.i,z.j,z.k,z.c,z.e1,z.e2,z.e3);if(chainRepair(z.q,cum+z.d,HR+1,thr,z.i,z.i+lenR-1,z.k)) ZR 1;
applyLight(z.i,z.i+lenR-1,z.k,-z.c,o1,o2,o3);}ZR 0;}Y Z extendChain(Z q,X cum,Z HR,X thr,Z ni,Z nj,Z nk){
Z c=ZQ[q],f=ZQ[q+1],t,rg=rcG>0&&Z14;X g0=cum-(X)HH[q]-thr;gCum=cum;HU=thr;gHave=0;gNTop=0;Hk=thr;gNoI=ni;gNoJ=nj;gNoK=nk;gCap=HR<chDepth-1;
for(t=0;t<HZ[c];t++){Z y=candS[c][t];X w1=(X)Hi[c][t];if(y==f||g0+w1+(rg?sdv[y]-sdv[f]:0.0)<=0) Z00;chRow(c,y,w1);
if(chFirst&&gHave) ZR chFinish(cum,HR,thr);}for(t=0;t<HY[f];t++){Z x=candP[f][t];X w1=(X)Hh[f][t];if(x==c||g0+w1+(rg?sdu[x]-sdu[c]:0.0)<=0) Z00;
chRow(x,f,w1);if(chFirst&&gHave) J12;}ZR chFinish(cum,HR,thr);}
#define CHAIN_HISTORY 32
Y Z pathArc[CHAIN_HISTORY];Y X pathMargin[CHAIN_HISTORY];Y HG failedChainKey[SZ*SZ],chainRetries;Y Z02 failedChainMargin[SZ*SZ];
Y Z chainRepair(Z q,X cum,Z HR,X thr,Z ni,Z nj,Z nk){Z x=ZQ[q],y=ZQ[q+1],id=x*SZ+y;X margin=cum-thr;Z remembered=HR;
for(Z j=1;j<remembered;j++){if(pathArc[j]==id&&pathMargin[j]>=margin) ZR 0;}{pathArc[HR]=id;pathMargin[HR]=margin;}
HG key=(HG)(ZQ[q-1]+1)*0x9e3779b1u ^ (HG)(ZQ[q+2]+1)*0x85ebca6bu
^ (HG)(q>>3)*0xc2b2ae35u;key|=1;if(HR>0&&failedChainKey[id]==key&&failedChainMargin[id]>=margin&&(++chainRetries & 7)) ZR 0;
Z result=extendChain(q,cum,HR,thr,ni,nj,nk);if(!result){failedChainKey[id]=key;failedChainMargin[id]=(Z02)margin;}ZR result;}
Y Z tryReverse(Z a,Z b,X Z16){if(b<=a)ZR 0;Z left=ZQ[a-1],first=ZQ[a],last=ZQ[b],Ho=ZQ[b+1];
HG old=W[left*SZ+first]+W[last*SZ+Ho],add=W[left*SZ+last]+W[first*SZ+Ho];ll g=(Z)(add>>12)-(Z)(old>>12),e=(Z)(add&4095)-(Z)(old&4095),dc=0;for(Z p=a;p<=b;p++){
Z x=ZQ[p],dest=a+b-p;if(dest<lo[x]||dest>hi[x]||HE[Hs[x]]>=a)ZR 0;if(p>a){Z y=ZQ[p-1];old=W[y*SZ+x];add=W[x*SZ+y];
g+=(Z)(add>>12)-(Z)(old>>12);e+=(Z)(add&4095)-(Z)(old&4095);dc+=(ll)(dOO[x]*(ZP[p-1]-ZP[a-1])-dPI[x]*(ZO[p-1]-ZO[a-1]));}}
if(dc>Hc||log1p(g/((X)(Qsum+curG)+1e-9))-2e-6*e-dc*HN<=Z16)ZR 0;for(Z i=a,j=b;i<j;i++,j--){Z x=ZQ[i];ZQ[i]=ZQ[j];ZQ[j]=x;}
ll J18=gRef;Z03(ZQ);HL();if(gRef!=J18)bestEdges();ZR 1;}Y Z rowStep(Z x,Z y,X wxy,X thr){Z n,t,r;X HD=-1e300;
if(reciprocal){HG z=(HG)rng();if((z&255)<100){Z a=HE[x],b=HE[y];if(a>b){Z t=a;a=b;b=t;}if((z&256)?tryReverse(a+1,b,thr):tryReverse(a,b-1,thr))ZR 1;}}
n=rowEnum(x,y,wxy,1);if(n==0) ZR 0;for(t=0;t<n;t++) if(cC[t]<=Hc&&cD[t]>HD) HD=cD[t];if(HD>-30.0*curT){
X invT=1.0/curT,ref=HD>0?HD:0,lim=ref-30.0*curT,stayW=exp(-ref*invT),sum=stayW,rr;for(t=0;t<n;t++){
if(cD[t]>lim&&cC[t]<=Hc){cWt[t]=exp((cD[t]-ref)*invT);sum+=cWt[t];} J14 cWt[t]=0;}rr=(X)(rng()>>11)*(1.0/9007199254740992.0)*sum-stayW;if(rr>=0){
for(t=0;t<n;t++){if(cWt[t]>0){rr-=cWt[t];if(rr<0) J12;}}if(t>=n) for(t=n-1;t>=0&&cWt[t]<=0;t--){}if(t>=0){if(cJ[t]==-4){bswLight(cI[t],cK[t],cM[t],cC[t]);chCommit();}
J14 if(cJ[t]<0) doSwap(cI[t],cK[t],cC[t]);J14 doExchange(cI[t],cJ[t],cK[t],cC[t]);ZR 1;}}}if(HD<-1e299) ZR 0;gCum=0;HU=1e300;gHave=0;gNTop=0;Hk=thr;
gNoI=-1;gNoJ=-1;gNoK=-1;gCap=1;for(t=0;t<n;t++){if(cJ[t]>=0){
if(!(rcG>0&&Z14)){Z02 m=cE1[t]<cE2[t]?cE1[t]:cE2[t];if(cE3[t]<m) m=cE3[t];if(cD[t]-(X)m+wMaxB<=Hk) Z00;}
chTake(cI[t],cJ[t],cK[t],cC[t],cD[t],cE1[t],cE2[t],cE3[t]);}J14 if(pcS&&bswOn) chTakeSwap(cI[t],cK[t],cJ[t]==-4?cM[t]:1,cC[t],cD[t]);}r=chFinish(0.0,0,thr);if(r) chCommit();
ZR r;}Y Z pRow=180,pBlk=225,pSwp=248;Y X cT0=0.5,cT1=0.008;Y X cT1m=0.03;Y Z minCalls=4000;Y X cTB0=0.05;Y X fracP=0.12;
Y Z minNB=40;Y X cLocW=0.1;Y X candStep=0.025;Y Z cmBlock=128,cmSwap=224;Y X cmT0=1.0,cmT1=0.0003,cmSlice=0.2,cmGrow=2.0;
Y Z01 short distTab[1024];Y Z09 Z01 char sizeTab[16]={1,1,1,1,1,1,1,1,2,2,2,2,3,3,4,5};
#define NBIN 40
Y Z aN[NBIN],aA[NBIN],aBin;Y X aStart=0.3,aEnd=0.01;Y X t0Min=0.1,t1Max=0.08;Y X qFr=0.04,qRat=0.2;Y X fitC[NBIN],fitV[NBIN];
Y Z fitN;Y J00 fitAcc(J00){Y X bw[NBIN],bs[NBIN],bc[NBIN];Z k,n=0;for(k=0;k<NBIN;k++){X w=(X)aN[k]+1e-9;
bw[n]=w;bs[n]=(X)aA[k];bc[n]=w*((X)k+0.5);n++;Z13(n>=2&&bs[n-2]*bw[n-1]<bs[n-1]*bw[n-2]){bw[n-2]+=bw[n-1];bs[n-2]+=bs[n-1];bc[n-2]+=bc[n-1];n--;}}
for(k=0;k<n;k++){X v=bs[k]/bw[k];fitC[k]=bc[k]/bw[k]/NBIN;fitV[k]=log(v>1e-7?v:1e-7);}fitN=n;}Y X progAt(X a){X la=log(a);Z k;
if(fitN==0||fitV[0]<=la) ZR 0.0;for(k=1;k<fitN;k++) if(fitV[k]<=la) ZR fitC[k-1]+(fitC[k]-fitC[k-1])*(fitV[k-1]-la)/(fitV[k-1]-fitV[k]);ZR 1.0;}
Y Z verify(Z09 Z *p);
#define BANK 512
#define BUCKETS 2048
Y Z01 short routes[BANK][SZ],ancestry[SZ][BANK];Y Z J06,cursor;Y ull salt[SZ],hashes[BANK],keys[BUCKETS];
Y Z heads[BUCKETS],links[BANK],groups[BANK],ages[BUCKETS];Y Z uniqueLast[SZ],edgeSource[SZ],edgeEpoch[SZ],edgeChoice[SZ];
Y X values[2][BANK],tokens[BANK],edgeValue[SZ];Y Z generation,J20;Y J00 sampleOrder(Z09 Z *order){Z slot=cursor++%(BANK-1);
if(J06<BANK-1)J06++;for(Z t=0;t<N;t++) routes[slot][t]=(Z01 short)order[t+1];}Y J00 combineOrders(X until){if(!J06)ZR;
for(Z t=0;t<N;t++) routes[J06][t]=(Z01 short)Z04[t+1];Z count=J06+1;for(Z x=0;x<N;x++){ull z=(ull)(x+1)*0x9e3779b97f4a7c15ULL;
z=(z^(z>>30))*0xbf58476d1ce4e5b9ULL;z=(z^(z>>27))*0x94d049bb133111ebULL;salt[x]=z^(z>>31);}for(Z i=0;i<count;i++){hashes[i]=0;tokens[i]=L0;values[0][i]=0;}Z layer=0;
for(Z t=0;t<N;t++,layer^=1){if(!(t&7)&&Z06()>=until)ZR;++generation;Z num=0;for(Z i=0;i<count;i++){ull h=hashes[i];Z01 b=(Z01)(h>>41)&(BUCKETS-1);
Z13(ages[b]==generation&&keys[b]!=h)b=(b+1)&(BUCKETS-1);if(ages[b]!=generation){ages[b]=generation;keys[b]=h;heads[b]=-1;groups[num++]=b;}links[i]=heads[b];heads[b]=i;}
for(Z h=0;h<num;h++){Z i=heads[groups[h]];if(links[i]<0){Z x=routes[i][t],last=t?routes[i][t-1]:N;values[layer^1][i]=values[layer][i]+LW[last*SZ+x]-tokens[i]*dPI[x]*HN;
ancestry[t][i]=(Z01 short)i;Z00;}Z n=0;++J20;for(Z j=i;j>=0;j=links[j]){Z last=t?routes[j][t-1]:N;
if(edgeEpoch[last]!=J20){edgeEpoch[last]=J20;uniqueLast[n++]=last;edgeSource[last]=j;}J14 if(values[layer][j]>values[layer][edgeSource[last]])edgeSource[last]=j;}
++J20;for(Z j=i;j>=0;j=links[j]){Z x=routes[j][t];if(edgeEpoch[x]!=J20){edgeEpoch[x]=J20;X HD=-1e100;Z parent=i;for(Z k=0;k<n;k++){
Z last=uniqueLast[k],p=edgeSource[last];X v=values[layer][p]+LW[last*SZ+x];if(v>HD){HD=v;parent=p;}}edgeValue[x]=HD-tokens[j]*dPI[x]*HN;edgeChoice[x]=parent;}
values[layer^1][j]=edgeValue[x];ancestry[t][j]=(Z01 short)edgeChoice[x];}}for(Z i=0;i<count;i++){Z x=routes[i][t];tokens[i]+=dOO[x];hashes[i]^=salt[x];}}
Z01 char checked[SZ]={0};Z HJ[SZ+2];HJ[0]=HJ[N+1]=N;for(Z i=0;i<count;i++){Z last=routes[i][N-1],pick=i;if(checked[last])Z00;checked[last]=1;
for(Z t=N-1;t>=0;t--){HJ[t+1]=routes[pick][t];pick=ancestry[t][pick];}ll gain,risk,cost;Hb(HJ,&gain,&risk,&cost);X f=HP(gain,risk,cost);
if(cost<=Bud&&f>Ht&&verify(HJ)){Z15(Z04,HJ);Ht=f;}}}Y HG rejected[SZ][SZ];Y Z02 HO[SZ][SZ];
Y Z18 HG routeSignature(Z x,Z y){Z p=HE[x],q=HE[y];HG h=(HG)(ZQ[p-1]+1)*0x9e3779b1u ^ (HG)(ZQ[p+1]+1)*0x85ebca6bu;
h ^= (HG)(ZQ[q-1]+1)*0xc2b2ae35u ^ (HG)(ZQ[q+1]+1)*0x27d4eb2fu;h ^= (HG)((p-q+SZ)>>4)*0x165667b1u;ZR h | 1u;}Y Z slotTarget(Z x,HG bits){if(bits&1){
if(!HY[x])ZR 0;Z y=candP[x][HM(bits*2654435761u,HY[x])];ZR HE[y]+1;}if(!HZ[x])ZR 0;Z y=candS[x][HM(bits*2654435761u,HZ[x])];ZR HE[y]-1;}
Y X cycleValue(Z09 Z *r,Z n,ll *Hj){X delta=0,c=0,od[5],pd[5];for(Z i=0;i<n;i++){Z p=r[i],x=ZQ[r[i?i-1:n-1]],y=ZQ[p];
if(p<lo[x]||p>hi[x])ZR -1e90;Z l=ZQ[p-1],h=ZQ[p+1];delta+=(X)LW[l*SZ+x]+LW[x*SZ+h]-HH[p-1]-HH[p];od[i]=dOO[x]-dOO[y];pd[i]=dPI[x]-dPI[y];
c+=pd[i]*ZO[p-1]+od[i]*(ZP[N]-ZP[p]);}for(Z i=0;i<n;i++)for(Z j=0;j<n;j++)if(r[i]<r[j])c+=od[i]*pd[j];*Hj=(ll)c;ZR c<=Hc?delta-c*HN:-1e90;}
Y Z cycleAllowed(Z09 Z *r,Z n){for(Z i=0;i<n;i++){Z x=ZQ[r[i]],dest=r[(i+1)%n];for(Z e=HA[x];e<HA[x+1];e++){Z p=HE[Hm[e]];
for(Z j=0;j<n;j++)if(r[j]==p){p=r[(j+1)%n];J12;}if(p>=dest)ZR 0;}for(Z e=HB[x];e<HB[x+1];e++){Z p=HE[Hg[e]];
for(Z j=0;j<n;j++)if(r[j]==p){p=r[(j+1)%n];J12;}if(p<=dest)ZR 0;}}ZR 1;}Y Z extendSlots(Z *r,Z n,Z maxDepth,Z Hq,X Z16){Z x=ZQ[r[n-1]];
for(Z t=0;t<Hq;t++){Z p=slotTarget(x,(HG)rng());if(p<1||p>N||p<lo[x]||p>hi[x])Z00;Z j=0;Z13(j<n&&abs(p-r[j])>1)j++;if(j<n)Z00;r[n]=p;if(n>=2){ll Hj=0;
if(cycleValue(r,n+1,&Hj)>Z16&&(!Z11||cycleAllowed(r,n+1))){Z HJ[SZ+2];Z15(HJ,ZQ);for(j=0;j<=n;j++)HJ[r[(j+1)%(n+1)]]=ZQ[r[j]];
ll gain,risk,cost;Hb(HJ,&gain,&risk,&cost);if(cost<=Bud&&HP(gain,risk,cost)-curF-Hj*(HN-invB)>Z16){
ll old=gRef;Z03(HJ);HL();if(old!=gRef)bestEdges();ZR 1;}}}if(n+1<maxDepth&&extendSlots(r,n+1,maxDepth,Hq,Z16))ZR 1;}ZR 0;}Y Z He;
Y J00 anneal(X tStart,X tEnd,X T0,X T1){X logRatio=log(T1/T0),nextCand=0.0,nextGlob=0.0;ull it=0;Z maxLen=N/2<40?N/2:40;
Z tRow=J02?0:pRow,tBlk=J02?cmBlock:pBlk,tSwp=J02?cmSwap:pSwp;X nextSample=0;curT=T0;if(N<2) ZR;CLEAR(aN);CLEAR(aA);aBin=0;for(;;){ull r1,r2;
HG a1,a2,b1,b2;Z type;if((it & 255)==0){X now=Z06(),pr;if(now>=tEnd) J12;pr=(now-tStart)/(tEnd-tStart);curT=T0*exp(logRatio*pr);aBin=(Z)(pr*NBIN);
if(aBin>=NBIN) aBin=NBIN-1;if(aBin<0) aBin=0;if(He&&pr>=nextSample){Z saveBest=(cursor & 3)==0;if(pr>=(He==1?0.25:0.0)&&(curF>Ht-0.020||saveBest))
sampleOrder(saveBest?Z04:ZQ);nextSample=pr+(He==1?0.74/(BANK-1):0.008);}if(J02&&Z07<=Bud) J12;if(!J02&&muRate>0&&nUp>=48){
if(2*nBlk>nUp){gMu*=1.0+muRate;if(gMu>muMax) gMu=muMax;}J14 if(4*nBlk<nUp&&gMu>1.0){gMu/=1.0+muRate;if(gMu<1.0) gMu=1.0;}nUp=0;nBlk=0;HN=invB*gMu;}if(!J02){Z fresh=0;
if(lwStale()){fillLW();fresh=1;}if(pr>=nextCand){Z g=pr>=nextGlob;buildCandidates(g);if(g){nextGlob+=Z14&&useDual?9.0:0.2;fresh=1;}nextCand+=locW>0?candStep:0.2;}
if(fresh) bestEdges();}}it++;r1=rng();r2=rng();a1=(HG)r1;a2=(HG)(r1>>32);b1=(HG)r2;b2=(HG)(r2>>32);type=(Z)(a1 & 255);a1 >>= 8;if(type<tRow){Z x,y,t;X w;
Z pivot=HM(a2,N);if(Z11&&He&&(a1&1023)<36){Z ranks[5]={HE[pivot]};if(extendSlots(ranks,1,4,2,0.85*curT*logTab[b2>>20]))Z00;}
if(((a1>>2)&255)<(reciprocal?48:150)&&!J02){Z p=HE[pivot]-(Z)(!(a1&1));X weakness=HH[p]+(Z14?sdu[ZQ[p]]+sdv[ZQ[p+1]]:0);HG bits=b2;for(Z k=1;k<3;k++){
bits=bits*1664525u+1013904223u;Z q=HM(bits,N-1)+1;X score=HH[q]+(Z14?sdu[ZQ[q]]+sdv[ZQ[q+1]]:0);
if(score<weakness){weakness=score;pivot=(a1&1)?ZQ[q]:ZQ[q+1];}}}if(a1 & 1){x=pivot;if(!HZ[x]) Z00;t=HM(b1,HZ[x]);y=candS[x][t];w=(X)Hi[x][t];} J14 {
y=pivot;if(!HY[y]) Z00;t=HM(b1,HY[y]);x=candP[y][t];w=(X)Hh[y][t];}if(HE[y]!=HE[x]+1){HG key=routeSignature(x,y);X Z16=curT*logTab[b2>>20];
if(He&&rejected[x][y]==key&&(b2 & 255)<252 &&
(Z16>=HO[x][y]||(a2 & 255)<120)) Z00;aN[aBin]++;Z success=rowStep(x,y,w,Z16);aA[aBin]+=success;
if(rejected[x][y]!=key||Z16<HO[x][y])
HO[x][y]=(Z02)Z16;rejected[x][y]=success?0:key;}} J14 if(type<tBlk){Z s=sizeTab[a1 & 15],a,e,q;a1 >>= 4;if(s>=N) s=1;a=1+HM(a2,N-s+1);e=a+s-1;
{Z d=distTab[b1>>22];q=(a1 & 8)?e+d:a-d;}if(q>e){if(q<=N) J27(a,e,q);}J14 if(q<a){if(q>=1) J27(q,a-1,e);}} J14 if(type<tSwp){Z a=1+HM(a2,N),d,b;
d=distTab[b1>>22];b=(a1 & 16)?a+d:a-d;if(b>=1&&b<=N) trySwap(a,b);} J14 {Z lenL=1+HM(a2,maxLen),lenR=1+HM(b1,maxLen),i=1+HM(b2,N),j=i+lenL-1,k=j+lenR;
if(k<=N) J27(i,j,k);}}}Y X calibrate(J00){X sum=0;Z cnt=0,tries;if(N<2) ZR 1e-9;for(tries=0;tries<20000&&cnt<2000;tries++){ull r=rng();
Z i=1+HM((HG)r,N-1),d=1+(Z)((r>>40) & 3),k=i+d;X dC,dl;if(k>N) Z00;if(!Hr(i,i,k)) Z00;
dC=(ZO[k]-ZO[i])*(ZP[i]-ZP[i-1])-(ZO[i]-ZO[i-1])*(ZP[k]-ZP[i]);
dl=(X)LW[ZQ[i-1]*SZ+ZQ[i+1]]+(X)LW[ZQ[k]*SZ+ZQ[i]]+(X)LW[ZQ[i]*SZ+ZQ[k+1]]
- (X)HH[i-1]-(X)HH[i]-(X)HH[k]-dC*HN;sum+=fabs(dl);cnt++;}if(cnt==0||sum<=0) ZR 1e-9;ZR sum/cnt;}Y J00 edfOrder(Z *ord){
Y Z done[SZ],need[SZ];Z t,x,e;CLEAR(done);for(x=0;x<N;x++) need[x]=HA[x+1]-HA[x];for(t=1;t<=N;t++){Z HD=-1;for(x=0;x<N;x++){
if(done[x]||need[x]||lo[x]>t) Z00;if(HD<0||hi[x]<hi[HD] ||
(hi[x]==hi[HD]&&(ll)OO[x]*PI[HD]<(ll)OO[HD]*PI[x])) HD=x;}if(HD<0) for(x=0;x<N;x++) if(!done[x]&&!need[x]&&(HD<0||hi[x]<hi[HD])) HD=x;
if(HD<0) for(x=0;x<N;x++) if(!done[x]){HD=x;J12;}ord[t]=HD;done[HD]=1;for(e=HB[HD];e<HB[HD+1];e++) need[Hg[e]]--;}}Y Z byLo[SZ];
Y Z feasibleRest(Z09 char *J25,Z t0){Y Z heap[SZ+1];Z hn=0,ptr=0,t;for(t=t0;t<=N;t++){Z top,last,i;Z13(ptr<N&&lo[byLo[ptr]]<=t){Z x=byLo[ptr++];
if(!J25[x]){Z v=hi[x];i=++hn;Z13(i>1&&heap[i>>1]>v){heap[i]=heap[i>>1];i >>= 1;}heap[i]=v;}}if(hn==0) ZR 0;top=heap[1];if(top<t) ZR 0;last=heap[hn--];i=1;for(;;){
Z c=i<<1;if(c>hn) J12;if(c<hn&&heap[c+1]<heap[c]) c++;if(heap[c]>=last) J12;heap[i]=heap[c];i=c;}heap[i]=last;}ZR 1;}Y Z cmpLo(Z09 J00 *a,Z09 J00 *b){
Z x=*(Z09 Z *)a,y=*(Z09 Z *)b;ZR lo[x]!=lo[y]?(lo[x]<lo[y]?-1:1):(x<y?-1:(x>y));}Y Z cmpSmith(Z09 J00 *a,Z09 J00 *b){
Z x=*(Z09 Z *)a,y=*(Z09 Z *)b;ll l=(ll)OO[x]*PI[y],r=(ll)OO[y]*PI[x];ZR l!=r?(l<r?-1:1):(x<y?-1:(x>y));}Y J00 smithOrder(Z *ord){Y char J25[SZ];
Y Z need[SZ],bySmith[SZ];Z t,x,e,i;CLEAR(J25);for(x=0;x<N;x++){need[x]=HA[x+1]-HA[x];bySmith[x]=x;}qsort(bySmith,(J01)N,Z05(Z),cmpSmith);
for(t=1;t<=N;t++){Z J11=-1,checks=0;for(i=0;i<N&&checks<12;i++){x=bySmith[i];if(J25[x]||need[x]||lo[x]>t||hi[x]<t) Z00;checks++;J25[x]=1;
if(feasibleRest(J25,t+1)){J11=x;J12;}J25[x]=0;}if(J11<0){for(x=0;x<N;x++) if(!J25[x]&&!need[x]&&lo[x]<=t&&(J11<0||hi[x]<hi[J11])) J11=x;
if(J11<0) for(x=0;x<N;x++) if(!J25[x]&&!need[x]&&(J11<0||hi[x]<hi[J11])) J11=x;if(J11<0) for(x=0;x<N;x++) if(!J25[x]){J11=x;J12;}J25[J11]=1;}
ord[t]=J11;for(e=HB[J11];e<HB[J11+1];e++) need[Hg[e]]--;}}Y J00 J29(X tLimit){Z J23=1,sweeps=0;Z13(J23&&sweeps<2000){Z x;
J23=0;sweeps++;for(x=0;x<N;x++){Z a=HE[x],p,e,bestT=a,lim;ll cum=0,HD=0;lim=hi[x];for(e=HB[x];e<HB[x+1];e++) if(HE[Hg[e]]-1<lim) lim=HE[Hg[e]]-1;
for(p=a+1;p<=lim;p++){Z y=ZQ[p];if(Hz[p]<1) J12;cum+=(ll)PI[x]*OO[y]-(ll)OO[x]*PI[y];if(cum<HD){HD=cum;bestT=p;}}lim=lo[x];
for(e=HA[x];e<HA[x+1];e++) if(HE[Hm[e]]+1>lim) lim=HE[Hm[e]]+1;cum=0;for(p=a-1;p>=lim;p--){Z y=ZQ[p];if(slR[p]<1) J12;cum+=(ll)OO[x]*PI[y]-(ll)PI[x]*OO[y];
if(cum<HD){HD=cum;bestT=p;}}if(HD<0){if(bestT>a) J16(a,a,bestT);J14 J16(bestT,a-1,a);Z07+=HD;J23=1;}}
if((sweeps & 3)==0&&Z06()>tLimit) J12;}Z15(Hp,ZQ);Z03(Hp);}
#define KW 12
Y Z01 char segPc[1<<KW],segLow[1<<KW];Y Z segK=KW,segStride=3;Y Z segBest(Z s,Z k){Y ll dp[1<<KW],so[1<<KW];Y Z01 char par[1<<KW];
Z el[KW],pm[KW],nel[KW],full=(1<<k)-1,J08,t,e;ll cur=0,acc=0;Z09 ll INF=(ll)4e18;for(t=0;t<k;t++){Z x=ZQ[s+t];el[t]=x;pm[t]=0;cur+=(ll)PI[x]*acc;acc+=OO[x];}
for(t=0;t<k;t++)
for(e=HA[el[t]];e<HA[el[t]+1];e++){Z q=HE[Hm[e]];if(q>=s) pm[t]|=1<<(q-s);}dp[0]=0;so[0]=0;
for(J08=1;J08<=full;J08++){so[J08]=so[J08 & (J08-1)]+OO[el[segLow[J08]]];dp[J08]=INF;}for(J08=0;J08<full;J08++){ll base=dp[J08],sm;Z p,rest;if(base>=INF) Z00;
p=s+segPc[J08];sm=so[J08];for(rest=full & ~J08;rest;rest&=rest-1){Z j=segLow[rest],x=el[j],nm;ll c;if((pm[j] & ~J08)||lo[x]>p||hi[x]<p) Z00;
c=base+(ll)PI[x]*sm;nm=J08 | (1<<j);if(c<dp[nm]){dp[nm]=c;par[nm]=(Z01 char)j;}}}if(dp[full]>=cur) ZR 0;
for(J08=full,t=k-1;t>=0;t--){Z j=par[J08];nel[t]=el[j];J08 ^= 1<<j;}for(t=0;t<k;t++){Z x=nel[t],p=s+t;ZQ[p]=x;HE[x]=p;ZO[p]=ZO[p-1]+OO[x];ZP[p]=ZP[p-1]+PI[x];
Hz[p]=p-lo0[x];slR[p]=hi0[x]-p;}Z07+=dp[full]-cur;ZR 1;}Y J00 segDescent(X tLimit){Z k=segK<N?segK:N,J23=1,s,rounds=0;if(k<3) ZR;
Z13(J23&&rounds<200){J23=0;rounds++;for(s=1;;s+=segStride){if(s>N-k+1) s=N-k+1;J23|=segBest(s,k);if(s==N-k+1) J12;}if(Z06()>tLimit) J12;}
Z15(Hp,ZQ);Z03(Hp);}Y HG exPred[SZ];Y Z exCur[SZ+2],exBest[SZ+2],exFound;Y X exBestF;
Y J00 exDfs(Z k,Z last,ll G,ll E,ll cost,ll tok,HG used){Z j;if(k>N){X F=HP(G,E,cost);
if(!exFound||F>exBestF){exFound=1;exBestF=F;HI(exBest,exCur,Z05(exCur));}ZR;}for(j=0;j<N;j++){ll nc;HG w;if((used>>j) & 1u) Z00;if(exPred[j] & ~used) Z00;
if(lo[j]>k||hi[j]<k) Z00;nc=cost+(ll)PI[j]*tok+(ll)PO[j]*OO[j];if(nc>Bud) Z00;w=W[last*SZ+j];exCur[k]=j;
exDfs(k+1,j,G+(ll)(w>>12),E+(ll)(w & 4095),nc,tok+OO[j],used | (1u<<j));}}Y Z dpMinCost(Z *ord){Z full=1<<N,J08,j,k,ok=0;ll *dp=(ll *)malloc(Z05(ll)*(J01)full);
Z *so=(Z *)malloc(Z05(Z)*(J01)full);Z01 char *par=(Z01 char *)malloc((J01)full),*pc=(Z01 char *)malloc((J01)full);if(dp&&so&&par&&pc){
for(J08=0;J08<full;J08++) dp[J08]=-1;dp[0]=0;so[0]=0;pc[0]=0;for(J08=0;J08<full;J08++){ll tok;if(J08){Z low=0,rest=J08 & (J08-1);Z13(!((J08>>low) & 1)) low++;
so[J08]=so[rest]+OO[low];pc[J08]=(Z01 char)(pc[rest]+1);}if(dp[J08]<0) Z00;k=pc[J08]+1;tok=L0+so[J08];for(j=0;j<N;j++){ll nc;Z nm;if((J08>>j) & 1) Z00;
if(exPred[j] & ~(HG)J08) Z00;if(lo[j]>k||hi[j]<k) Z00;nc=dp[J08]+(ll)PI[j]*tok;nm=J08 | (1<<j);if(dp[nm]<0||nc<dp[nm]){dp[nm]=nc;par[nm]=(Z01 char)j;}}}
if(dp[full-1]>=0){J08=full-1;for(k=N;k>=1;k--){j=par[J08];ord[k]=j;J08 ^= 1<<j;}ok=1;}}free(dp);free(so);free(par);free(pc);ZR ok;}
Y Z hungarian(Z n,Z09 X *cost,Z *colOfRow){Y X u[SZ+2],v[SZ+2],minv[SZ+2];Y Z p[SZ+2],way[SZ+2];Y char used[SZ+2];Z i,j;
for(j=0;j<=n;j++){u[j]=0;v[j]=0;p[j]=0;way[j]=0;}for(i=1;i<=n;i++){Z j0=0;p[0]=i;for(j=0;j<=n;j++){minv[j]=1e300;used[j]=0;}do {Z i0=p[j0],j1=0;X delta=1e300;
Z09 X *row=cost+i0*(n+1);used[j0]=1;for(j=1;j<=n;j++) if(!used[j]){X cur=row[j]-u[i0]-v[j];if(cur<minv[j]){minv[j]=cur;way[j]=j0;}
if(minv[j]<delta){delta=minv[j];j1=j;}}for(j=0;j<=n;j++){if(used[j]){u[p[j]]+=delta;v[j]-=delta;} J14 minv[j]-=delta;}j0=j1;} Z13(p[j0]!=0);
do {Z j1=way[j0];p[j0]=p[j1];j0=j1;} Z13(j0);}for(j=1;j<=n;j++) colOfRow[p[j]]=j;for(j=1;j<=n;j++){hu[j]=u[j];hv[j]=v[j];}ZR 1;}Y J00 assignDuals(X lam){
Z n=N+1,i,j;X *cost=(X *)malloc(Z05(X)*(n+1)*(n+1));Y Z col[SZ+2];Z09 X BIG=1e6;if(!cost) ZR;for(i=0;i<=N;i++) for(j=0;j<=N;j++){X c;
if(i==N&&j==N) c=BIG;J14 if(i==N) c=(lo[j]<=1&&HA[j+1]==HA[j])?0.0:BIG;J14 if(j==N) c=(hi[i]>=N&&HB[i+1]==HB[i])?0.0:BIG;
J14 c=HS(canF[i],j)?-(Ha(W[i*SZ+j],lam))+(muD*(X)penF[i*SZ+j]<1e3?muD*(X)penF[i*SZ+j]:1e3):BIG;cost[(i+1)*(n+1)+j+1]=c;}hungarian(n,cost,col);
Z14=1;lamD=lam;for(j=1;j<=n;j++){du[j]=hu[j];dv[j]=hv[j];}free(cost);}Y Z verify(Z09 Z *p){Y Z ps[SZ],seen[SZ];Z k,i;ll G,E,C;CLEAR(seen);
for(k=1;k<=N;k++){Z x=p[k];if(x<0||x>=N||seen[x]) ZR 0;seen[x]=1;ps[x]=k;}for(i=0;i<N;i++) if(ps[i]<lo0[i]||ps[i]>hi0[i]) ZR 0;
for(i=0;i<M;i++) if(ps[eu[i]]>=ps[ev[i]]) ZR 0;Hb(p,&G,&E,&C);ZR C<=Bud;}
#define BS 8192
#define BHS 32768
Y Z bsBeam=2048,bsK0=8,bsStep=4,bsOn=-1,bsKmax=28;Y X bsRes=0.015;Y X bsFrac=0.06,bsOrdThr=0.8,ordShare;Y ull bKey[2][BS],bPM[SZ+2];
Y X bVal[2][BS];Y Z bHt[BHS],bHst[BHS],bStamp,bsCut;Y HG *bBk;Y Z bsOrd[SZ+2];Y Z bsPass(Z K,X tLim){
Z W=2*K-1,t,s,cur=0,cnt=1,base=0,b,e;ull full=(1ULL<<W)-1;if(!bBk){bBk=(HG *)malloc(Z05(HG)*(J01)(N+1)*BS);if(!bBk) ZR 0;}for(b=1;b<=N;b++){Z x=ZQ[b];ull m=0;
for(e=HA[x];e<HA[x+1];e++){Z d=b-HE[Hm[e]];if(d<=W) m|=1ULL<<(W-d);}bPM[b]=m;}bKey[0][0]=(((1ULL<<K)-1)<<6) | 63;bVal[0][0]=0;bsCut=0;for(t=0;t<N;t++){
Z b0=t-K+1,nx=cur ^ 1,nc=0,nb=-1;X thr=-1e300;HG *bk=bBk+(J01)(t+1)*BS;if((t & 3)==0&&Z06()>tLim) J12;if(cnt>bsBeam){Z hist[64],k;X vLo=1e300,vHi=-1e300,sc;
for(s=0;s<cnt;s++){if(bVal[cur][s]<vLo) vLo=bVal[cur][s];if(bVal[cur][s]>vHi) vHi=bVal[cur][s];}CLEAR(hist);sc=63.999/(vHi-vLo+1e-300);
for(s=0;s<cnt;s++) hist[(Z)((bVal[cur][s]-vLo)*sc)]++;for(k=63,s=0;k>0&&s+hist[k]<bsBeam;k--) s+=hist[k];thr=vLo+(X)k/sc;bsCut=1;}bStamp++;for(s=0;s<cnt;s++){
X v=bVal[cur][s],skippedO=0,skippedP=0;Z J18=N,first=N;ull k0,J08,fr;Z lb,la,z,rmax;if(v<thr&&s!=base) Z00;
k0=bKey[cur][s];J08=k0>>6;lb=(Z)(k0 & 63);la=lb==63?N:ZQ[b0+lb-1];z=__builtin_ctzll(~J08);rmax=z?z+K-1:0;for(fr=(~J08 & full) | (1ULL<<W);fr;fr&=fr-1){
Z r=__builtin_ctzll(fr),x,i;ull need,nk;X nv;HG h;if(r>rmax) J12;b=b0+r;if(b<1) Z00;if(b>N) J12;x=ZQ[b];nv=v;if(J18!=N){
ull suffixBits=(fr & (fr-1)) | (1ULL<<(W+1));Z nextPos=b0+__builtin_ctzll(suffixBits),next=nextPos>N?N:ZQ[nextPos];nv+=(X)LW[la*SZ+x]+LW[x*SZ+first]+LW[J18*SZ+next]
- LW[la*SZ+first]-LW[J18*SZ+x]-LW[x*SZ+next]
- (dOO[x]*skippedP-dPI[x]*skippedO)*HN;} J14 first=x;J18=x;skippedO+=dOO[x];skippedP+=dPI[x];if(t+1<lo[x]||t+1>hi[x]) Z00;need=bPM[b]>>(W-r);
if((J08 & need)!=need) Z00;nk=(((J08 | (1ULL<<r))>>1)<<6) | (ull)r;h=(HG)((nk*0x9E3779B97F4A7C15ULL)>>40) & (BHS-1);
Z13(bHst[h]==bStamp&&bKey[nx][bHt[h]]!=nk) h=(h+1) & (BHS-1);if(bHst[h]!=bStamp){if(nc==BS) Z00;bHst[h]=bStamp;bHt[h]=i=nc++;
bKey[nx][i]=nk;bVal[nx][i]=nv;bk[i]=(HG)s<<6 | (HG)r;} J14 {i=bHt[h];if(nv>bVal[nx][i]){bVal[nx][i]=nv;bk[i]=(HG)s<<6 | (HG)r;}}if(s==base&&b==t+1) nb=i;}}if(!nc) ZR 0;
cur=nx;cnt=nc;base=nb;}if(!t) ZR 0;for(Z HJ=0;HJ<6&&HJ<cnt;HJ++){Z used[SZ]={0},end=t;for(s=0,b=1;b<cnt;b++) if(bVal[cur][b]>bVal[cur][s]) s=b;
if(bVal[cur][s]<=1e-13) ZR 0;bVal[cur][s]=-1e300;for(b=t;b>=1;b--){HG w=bBk[(J01)b*BS+s];Z rank=b-K+(Z)(w&63);bsOrd[b]=ZQ[rank];used[rank]=1;s=(Z)(w>>6);}
for(b=1;b<=N;b++) if(!used[b]) bsOrd[++end]=ZQ[b];bsOrd[0]=bsOrd[N+1]=N;ll G,E,C;Hb(bsOrd,&G,&E,&C);X gain=HP(G,E,C)-HP(curG,curE,Z07);
if(gain<=1e-12||C>Bud||!verify(bsOrd)) Z00;Z03(bsOrd);HL();ZR 1;}ZR 0;}Y J00 bsPolish(X tLim){Z K=bsK0,gained=0;
Z13(K<=bsKmax&&Z06()<tLim){if(bsPass(K,tLim)){gained=1;Z00;}if(bsCut&&!gained) J12;K+=bsStep;gained=0;}}
#define BN 28
Y Z windowStart,jobs,path[BN],Hd[BN+1][BN+1],Z08[BN+1][BN+1],Hv[BN],Hf[BN];Y HG HV[BN];Y Z J07[BN+1];Y Z HX[BN];
Y X Z10[BN+1][BN+1],Z12,baseLoss,sliceEnd;Y ll inversion[BN][BN],J21;Y Z Hl[BN+1][BN+1];Y X fixedQuality,Hy;
Y Z allFit;Y HG overdue[SZ+1];Y ull memoKey[8192];Y X memoLoss[8192];Y ll memoInversions[8192];Y Z memoGain[8192];
Y Z visits,finished;Y J00 Hx(Z last,HG J05,Z HR,Z J26,X spent,ll inv,Z gain){
if(spent>=Z12||inv>J21||finished||(J05 & overdue[J26])) ZR;if((++visits&127)==0&&Z06()>=sliceEnd){finished=1;ZR;}if(!J05){
spent+=Z10[last][jobs];if(spent<Z12){Z HJ[SZ+2];ll g,e,c;Z15(HJ,ZQ);Z dst=windowStart;for(Z i=0;i<jobs;i++){Z j=path[i],len=HX[j];
HI(HJ+dst,ZQ+J07[j],len*Z05(Z));dst+=len;}Hb(HJ,&g,&e,&c);X f=HP(g,e,c);if(f>Ht&&c<=Bud&&verify(HJ)){Ht=f;Z15(Z04,HJ);
Z12=baseLoss-(f-curF);}}ZR;}ull key=((ull)J05<<5)+last+1;Z h=(Z)((key*0x9E3779B97F4A7C15ULL)>>51);if(memoKey[h]==key&&(allFit||inv>=memoInversions[h])){
Z dg=memoGain[h]-gain;X maxQ=fixedQuality+memoGain[h];if(dg>0) maxQ+=100000.0*(jobs-HR+1);X penalty=(memoLoss[h]-spent)+Hy*dg;
if((dg==0&&spent>=memoLoss[h]) ||
(maxQ>0&&penalty+1e-12<=dg/maxQ)) ZR;}memoKey[h]=key;memoLoss[h]=spent;memoInversions[h]=inv;memoGain[h]=gain;HG dest=J05|(1u<<jobs);X bound=spent;
for(HG rows=J05|(1u<<last);rows;rows&=rows-1){Z u=__builtin_ctz(rows),k=0;Z13(!(dest&(1u<<Hd[u][k]))) k++;bound+=Z10[u][Hd[u][k]];
if(bound>=Z12) ZR;}X colBound=spent;HG rows=J05|(1u<<last);for(HG cols=dest;cols;cols&=cols-1){Z x=__builtin_ctz(cols),q=0;
Z13(!(rows&(1u<<Z08[x][q]))) q++;colBound+=Z10[Z08[x][q]][x];if(colBound>=Z12) ZR;}for(Z t=0;t<=jobs;t++){Z x=Hd[last][t];
X v=spent+Z10[last][x];if(v>=Z12) J12;if(!(J05&(1u<<x))||(J05&HV[x])||J26<Hv[x]||J26>Hf[x]) Z00;HG rest=J05^(1u<<x);
ll Hj=0;for(HG m=rest;m;m&=m-1) Hj+=inversion[x][__builtin_ctz(m)];path[HR]=x;
Hx(x,rest,HR+1,J26+HX[x],v+Hj*invB,inv+Hj,gain+Hl[last][x]);}}Y J00 HT(Z n,X end){
X cost[(BN+2)*(BN+2)],lam=1.0/((X)(Qsum+curG)+1e-9);Z col[BN+2],head[BN+1],tail[BN+1],owner[SZ+2];ll outputs[BN],prices[BN];Z HK=J07[0];
windowStart=HK;jobs=n;sliceEnd=end;for(Z i=0;i<n;i++){Z a=J07[i],b=J07[i+1];head[i]=ZQ[a];tail[i]=ZQ[b-1];HX[i]=b-a;
outputs[i]=ZO[b-1]-ZO[a-1];prices[i]=ZP[b-1]-ZP[a-1];Hv[i]=0;Hf[i]=N;HV[i]=0;for(Z p=a;p<b;p++){Z x=ZQ[p],J26=HK+p-a;
if(lo[x]-J26>Hv[i]) Hv[i]=lo[x]-J26;if(hi[x]-J26<Hf[i]) Hf[i]=hi[x]-J26;owner[p]=i;for(Z e=HA[x];e<HA[x+1];e++){Z q=HE[Hm[e]];
if(q>=HK&&q<a) HV[i]|=1u<<owner[q];}}for(Z j=0;j<i;j++)
if(HV[i] & (1u<<j)) HV[i]|=HV[j];}tail[n]=ZQ[HK-1];head[n]=ZQ[J07[n]];for(Z i=0;i<=n;i++){Z x=tail[i];for(Z j=0;j<=n;j++){
Z y=head[j];HG w=W[x*SZ+y];Hl[i][j]=(Z)(w>>12);X c=-Ha(w,lam);if(i==j||(x!=N&&y!=N&&!HS(canF[x],y))) c=1e4;cost[(i+1)*(n+2)+j+1]=c;if(i<n&&j<n){
ll d=outputs[i]*prices[j]-outputs[j]*prices[i];inversion[i][j]=d>0&&!(HV[j] & (1u<<i))&&Hf[i]>=Hv[j]+HX[j]?d:0;}}}hungarian(n+1,cost,col);
for(Z i=0;i<=n;i++) for(Z j=0;j<=n;j++){X d=cost[(i+1)*(n+2)+j+1]-hu[i+1]-hv[j+1];Z10[i][j]=d>0?d:0;Z t=j;Z13(t&&Z10[i][Hd[i][t-1]]>Z10[i][j]){
Hd[i][t]=Hd[i][t-1];t--;}Hd[i][t]=j;}for(Z j=0;j<=n;j++) for(Z i=0;i<=n;i++){Z t=i;Z13(t&&Z10[Z08[j][t-1]][j]>Z10[i][j]){
Z08[j][t]=Z08[j][t-1];t--;}Z08[j][t]=i;}Z12=Z10[n][0]+Z10[n-1][n];ll startInv=0;for(Z i=0;i<n;i++){if(i) Z12+=Z10[i-1][i];
for(Z j=i+1;j<n;j++) startInv+=inversion[i][j];}Z12+=(X)startInv*invB;baseLoss=Z12;J21=startInv+(Bud-Z07);
fixedQuality=(X)(Qsum+curG)+1e-9-Hl[n][0]-Hl[n-1][n];Hy=lam;ll worst=0;for(Z i=0;i<n;i++){if(i)fixedQuality-=Hl[i-1][i];
for(Z j=0;j<i;j++)worst+=inversion[i][j]+inversion[j][i];}allFit=worst<=J21;Z Hq=J07[n]-HK;memset(overdue,0,(Hq+1)*Z05(*overdue));
for(Z i=0;i<n;i++)if(Hf[i]<Hq)overdue[Hf[i]+1]|=1u<<i;for(Z i=1;i<=Hq;i++)overdue[i]|=overdue[i-1];CLEAR(memoKey);visits=finished=0;
Hx(n,(1u<<n)-1,0,0,0,0,0);}Y J00 Hw(Z HK,Z n,X end){for(Z i=0;i<=n;i++) J07[i]=HK+i;HT(n,end);}
Y J00 groupSearch(X end){Z bag[SZ],next[SZ],votes[SZ];for(Z it=0;Z06()<end;it++){Z n=10+it%9;if(n>N) n=N;Z span=n+2+HM((HG)rng(),35);if(span>N) span=N;
Z a=1+HM((HG)rng(),N-span+1),b=a+span;Z03(Z04);memset(votes+a,0,span*Z05(Z));for(Z h=0;J06&&h<4;h++){
Z09 Z01 short *route=routes[HM((HG)rng(),J06)];for(Z p=1;p<N;p++) next[route[p-1]]=route[p];next[route[N-1]]=N;
for(Z p=a+1;p<b;p++) votes[p]+=next[ZQ[p-1]]!=ZQ[p];}J07[0]=a;J07[n]=b;Z live=0;for(Z p=a+1;p<b;p++) bag[live++]=p;for(Z j=1;j<n;j++){Z pick=0;
X HD=-1e90;for(Z t=0;t<4;t++){Z idx=HM((HG)rng(),live),p=bag[idx];X value=(X)votes[p]/N-HH[p-1];if(Z14) value-=sdu[ZQ[p-1]]+sdv[ZQ[p]];
if(value>HD){HD=value;pick=idx;}}Z p=bag[pick],k=j;bag[pick]=bag[--live];Z13(p<J07[k-1]){J07[k]=J07[k-1];k--;}J07[k]=p;}X stop=Z06()+0.0003;
HT(n,stop<end?stop:end);}}Y J00 refineDisagreements(X end){if(!J06)ZR;Z rank[SZ],next[SZ],boundary[SZ+2];
Z J26=HM((HG)rng(),J06),stride=J06%37?37:1;ull seen[1024]={0};Z03(Z04);for(Z pass=0;pass<J06&&Z06()<end;pass++){
Z09 Z01 short *donor=routes[(J26+pass*stride)%J06];for(Z j=0;j<N;j++){rank[donor[j]]=j+1;next[donor[j]]=j+1<N?donor[j+1]:N;}Z first=1,furthest=0,cuts=0;
boundary[0]=1;for(Z p=1;p<=N;p++){Z x=ZQ[p];if(rank[x]>furthest)furthest=rank[x];if(p<N&&next[x]!=ZQ[p+1])boundary[++cuts]=p+1;if(furthest!=p)Z00;if(p>first){
if(boundary[cuts]!=p+1)boundary[++cuts]=p+1;Z09 Z Hq=22;Z left=cuts>Hq?HM((HG)rng(),cuts-Hq+1):0;Z Ho=cuts>Hq?left+Hq:cuts;if(Ho-left>=3){Z n=0;
if(!left&&first>1)J07[n++]=first-1;for(Z j=left;j<=Ho;j++)J07[n++]=boundary[j];if(Ho==cuts&&p<N)J07[n++]=p+2;ull key=0xcbf29ce484222325ULL;
for(Z j=0;j<n;j++)key=(key^(Z01)J07[j])*0x100000001b3ULL;Z01 k=(Z01)(key^(key>>36))&1023;if(seen[k]!=key){seen[k]=key;X now=Z06(),before=Ht;
if(now>=end)ZR;HT(n-1,fmin(end,now+.00024));if(Ht>before){Z03(Z04);memset(seen,0,Z05(seen));J12;}}}}first=p+1;cuts=0;boundary[0]=first;}}}
Y J00 splicePrefixes(Z09 Z *donor,Z09 Z *base){Z next[SZ],prev[SZ],rank[SZ],HJ[SZ+2];ll outputs[SZ+1],prices[SZ+1],gain,risk,cost;
Hb(base,&gain,&risk,&cost);outputs[0]=prices[0]=0;for(Z i=1;i<=N;i++){Z x=base[i];rank[x]=i;next[base[i-1]]=x;prev[x]=base[i-1];
outputs[i]=outputs[i-1]+OO[x];prices[i]=prices[i-1]+PI[x];}next[base[N]]=N;for(Z i=N;i>0;i--){Z lower=i-(i&-i);outputs[i]-=outputs[lower];prices[i]-=prices[lower];}
for(Z i=1;i<N;i++){Z x=donor[i],at=rank[x],head=next[N],left=prev[x],Ho=next[x];if(x!=head){Z last=donor[i-1];HG old=W[last*SZ+head]+W[left*SZ+x]+W[x*SZ+Ho];
HG add=W[last*SZ+x]+W[x*SZ+head]+W[left*SZ+Ho];gain+=(Z)(add>>12)-(Z)(old>>12);risk+=(Z)(add&4095)-(Z)(old&4095);ll out=0,price=0;
for(Z j=at-1;j;j-=j&-j){out+=outputs[j];price+=prices[j];}cost+=OO[x]*price-PI[x]*out;}for(Z j=at;j<=N;j+=j&-j){outputs[j]-=OO[x];prices[j]-=PI[x];}
next[left]=Ho;prev[Ho]=left;if(x!=head&&cost<=Bud&&HP(gain,risk,cost)>Ht){HI(HJ,donor,(i+1)*Z05(Z));Z p=i;
for(Z y=next[N];y!=N;y=next[y]) HJ[++p]=y;HJ[N+1]=N;if(verify(HJ)){Ht=HP(gain,risk,cost);Z15(Z04,HJ);}}}}Y J00 trySplices(X end){
if(!J06) ZR;Z donor[SZ+2],base[SZ+2];donor[0]=donor[N+1]=N;Z J26=HM((HG)rng(),J06);for(Z t=0;t<J06&&Z06()<end;t++){Z slot=(J26+t)%J06;
for(Z j=1;j<=N;j++) donor[j]=routes[slot][j-1];Z15(base,Z04);splicePrefixes(donor,base);splicePrefixes(base,donor);}}Y J00 printOrder(Z09 Z *p){
Y char out[SZ*8];Z k,n=0;
	for (k = 1; k <= N; k++) n += sprintf(out + n, k < N ? "%d " : "%d\n", p[k] + 1);
fwrite(out,1,(J01)n,stdout);}Z main(J00){Y Z HK[SZ+2],safe[SZ+2];Z i,e,haveSafe=0;X tl=TIME_LIMIT,HF,tNow;clk0=clock();readInput();
invB=1.0/(X)Bud;HN=invB*gMu;for(i=0;i<N;i++){dOO[i]=(X)OO[i];dPI[i]=(X)PI[i];}preprocess();Z11=HB[N]>0;for(i=0;i<N;i++) if(lo0[i]>1||hi0[i]<N) Z17=1;
hasCons=Z11 | Z17;{Z nar=0;for(i=0;i<N;i++) if((X)(hi0[i]-lo0[i])<0.1*N) nar++;bswOn=nar>=bswGate*N;}for(i=0;i<LOGN;i++) logTab[i]=log(((X)i+0.5)/(X)LOGN);
for(i=0;i<1024;i++){Z d=(Z)exp(log((X)(N>2?N-1:1)+0.999)*((X)i+0.5)/1024.0);distTab[i]=(Z01 short)(d<1?1:(d>N-1&&N>1?N-1:d));}locW=cLocW>0?(Z)(cLocW*N)+4:0;
if(hasCons&&N>=40){X sum=0,sq=0,cross=0;Z pairs=0,step=(N+47)/48;for(Z x=0;x<N;x+=step) for(Z y=x+step;y<N;y+=step){X u=W[x*SZ+y]>>12,v=W[y*SZ+x]>>12;
sum+=u+v;sq+=u*u+v*v;cross+=u*v;pairs++;}X meanTerm=sum*sum/(2*pairs),spread=sq-meanTerm;if(spread>0&&2*cross-meanTerm>0.55*spread){reciprocal=1;kG=KG;}}if(N<=20){
for(i=0;i<N;i++){exPred[i]=0;for(e=HA[i];e<HA[i+1];e++) exPred[i]|=1u<<Hm[e];}}if(N<=10){exCur[0]=N;exCur[N+1]=N;exDfs(1,N,0,0,0,L0,0);
if(exFound&&verify(exBest)){printOrder(exBest);ZR 0;}}edfOrder(HK);HK[0]=N;HK[N+1]=N;if(N<=20){Y Z dpo[SZ+2];
if(dpMinCost(dpo)){dpo[0]=N;dpo[N+1]=N;HI(HK,dpo,Z05(dpo));}}for(i=0;i<N;i++) byLo[i]=i;qsort(byLo,(J01)N,Z05(Z),cmpLo);Z03(HK);J29(0.4);{
Y Z alt[SZ+2];ll c1=Z07;Z15(HK,ZQ);smithOrder(alt);alt[0]=N;alt[N+1]=N;Z03(alt);J29(0.6);if(Z07>=c1) Z03(HK);}if(Z07>Bud){
X slice=cmSlice,tc=tl-0.1;for(i=1;i<(1<<KW);i++){segPc[i]=(Z01 char)(segPc[i>>1]+(i & 1));segLow[i]=(Z01 char)((i & 1)?0:segLow[i>>1]+1);}J02=1;segDescent(tc);
if(Z07>Bud){J29(tc);segDescent(tc);}refreshF();J09=0;HL();Z13(Z07>Bud&&Z06()<tc){X t0=Z06(),t1=t0+slice<tc?t0+slice:tc;HF=calibrate();
anneal(t0,t1,HF*cmT0,HF*cmT1);if(Z07>Bud){Z03(Z04);J29(tc);segDescent(tc);HL();}slice*=cmGrow;}J02=0;Z15(HK,ZQ);Z03(HK);}
if(Z07<=Bud){Z15(safe,ZQ);haveSafe=1;}if(haveSafe){J09=0;HL();HF=calibrate();tNow=Z06();if(bsOn<0){Z x,y;X c=0;
for(x=0;x<N;x++) for(y=x+1;y<N;y++) if(HS(Hn[x],y)||HS(Hn[y],x)||hi[x]<lo[y]||hi[y]<lo[x]) c+=1;ordShare=N>1?c/(0.5*N*(N-1)):0;bsOn=N>=minNB&&ordShare>=bsOrdThr;}
if(tl-tNow<0.5){anneal(tNow,tl,HF*cTB0,HF*cT1);} J14 if(N<minNB){Z runs=N<=30?6:2,r;for(r=0;r<runs;r++){X a=tNow+(tl-tNow)*r/runs,b=tNow+(tl-tNow)*(r+1)/runs;
if(r>0) Z03(Z04);anneal(a,b,HF*cT0,HF*cT1);}} J14 {X t0m=HF*cT0,t1m=HF*cT1m;if(useDual&&usePen&&preAP){X gs=0;Z x,y;
for(x=0;x<N;x++){HG m=0;for(y=0;y<N;y++) if(HS(canF[x],y)&&(W[x*SZ+y]>>12)>m) m=W[x*SZ+y]>>12;gs+=(X)m;}buildPen();muD=kapP*gMu;
assignDuals(1.0/((X)Qsum+gEst*gs+1e-9));if(rcG<0){Y X bo[SZ],bi[SZ];X lam=1.0/((X)Qsum+gEst*gs+1e-9),vLo=1e300,vHi=-1e300,so=0,qo=0,si=0,qi=0,d;
for(x=0;x<N;x++){bo[x]=-1e300;bi[x]=-1e300;}for(x=0;x<N;x++) for(y=0;y<N;y++) if(x!=y){X v=Ha(W[x*SZ+y],lam);if(v<vLo) vLo=v;if(v>vHi) vHi=v;if(v>bo[x]) bo[x]=v;
if(v>bi[y]) bi[y]=v;}for(x=0;x<N;x++){so+=bo[x];qo+=bo[x]*bo[x];si+=bi[x];qi+=bi[x]*bi[x];}qo=qo/N-so*so/N/N;qi=qi/N-si*si/N/N;
d=sqrt(qo>qi?(qo>0?qo:0):(qi>0?qi:0))/(vHi-vLo+1e-300);rcG=d>rcThr;}}tNow=Z06();if(fracP>0) anneal(tNow,tNow+(tl-tNow)*fracP,HF*cT0,HF*cT1);if(fracP>0){Z k,calls=0;
for(k=0;k<NBIN;k++) calls+=aN[k];if(calls>=minCalls){X lr=log(cT1/cT0);fitAcc();t1m=HF*cT0*exp(lr*progAt(aEnd));if(t1m<HF*cT1) t1m=HF*cT1;
if(t1m>HF*t1Max) t1m=HF*t1Max;t0m=HF*cT0*exp(lr*progAt(aStart));if(t0m<HF*t0Min) t0m=HF*t0Min;if(t0m<2.0*t1m) t0m=2.0*t1m;}}Z03(Z04);if(useDual&&usePen){
if(!preAP) buildPen();priceLocations(0.8);muD=kapP*gMu;assignDuals(1.0/((X)(Qsum+gRef)+1e-9));}{X ta,tq;Z03(Z04);estimateBias(1.0/(Qsum+curG+1e-9));
if(J15) fillLW();ta=Z06();tq=tl-(tl-ta)*(qFr+(bsOn?bsFrac:0.0));He=1;if(reciprocal){t0m*=1.6;t1m*=1.5;}anneal(ta,tq,t0m,t1m);He=2;Z03(Z04);
if(bsOn){bsPolish(tq+(tl-ta)*bsFrac);Z03(Z04);anneal(Z06(),tl-bsRes*tl,t1m,t1m*qRat);Z03(Z04);bsPolish(tl);} J14
anneal(Z06(),tl,t1m,t1m*qRat);}}}if(haveSafe&&J09&&N>=40){Z09 X end=tl+0.08;Z03(Z04);X now=Z06();
if(now<tl-0.10) anneal(now,tl,HF*0.04,HF*0.004);Z03(Z04);HN=invB;combineOrders(end);trySplices(fmin(end,Z06()+0.025));for(Z pass=0;Z06()<end;pass++){
Z n=14+3*(pass%5);Z03(Z04);Z HK=1+HM((HG)rng(),N-n+1);X slice=Z06()+0.001;Hw(HK,n,slice<end?slice:end);}}if(J09&&haveSafe&&N>10){
X end=tl+0.112;if(N<=BN){Z03(Z04);Hw(1,N,end);} J14 groupSearch(end);}if(haveSafe&&J09&&J06&&N>=40)
refineDisagreements(tl+.122);if(J09&&verify(Z04)) printOrder(Z04);J14 if(haveSafe) printOrder(safe);J14 printOrder(J09?Z04:HK);ZR 0;}
