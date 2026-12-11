/* CF 2291A. See tools/solution_dev.cpp. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>
#ifdef __SSE2__
#include <emmintrin.h>
#endif
#define db_ double
#define ZS static
#define ZR return
#define ZI int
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
typedef long long ll;typedef Z01 long long ull;typedef Z01 ZI HG;
#define CLEAR(array) memset((array),0,Z05(array))
#define SZ 512
#define MAXM 5008
#define KG 16
#define KL 4
#define KC (KG+KL)
ZS ZI reciprocal;ZS ZI kG=8,kL=KL;
#define TIME_LIMIT 4.82
#define WALL_EXTRA 2.68
ZS ZI N,M;ZS ll L0,Bud,Qsum;ZS ZI OO[SZ],PI[SZ],PO[SZ];ZS HG W[SZ*SZ];ZS ZI lo[SZ],hi[SZ];ZS ZI lo0[SZ],hi0[SZ];ZS ZI eu[MAXM],ev[MAXM];
ZS ZI HB[SZ+1],Hg[MAXM],HA[SZ+1],Hm[MAXM];ZS ull Hn[SZ][8],ancs[SZ][8];ZS ull canF[SZ][8];ZS ZI topo[SZ];ZS clock_t clk0;
#ifdef _WIN64
typedef struct {Z01 long lo,hi;} WinFt;
extern void *winProc(void) __asm__("GetCurrentProcess");
extern ZI winTimes(void *, WinFt *, WinFt *, WinFt *, WinFt *) __asm__("GetProcessTimes");
#endif
ZS db_ Z06(void){db_ w;w=(db_)(clock()-clk0)/CLOCKS_PER_SEC;
#ifdef _WIN64
{WinFt a,b,k,u;if(winTimes(winProc(),&a,&b,&k,&u)){db_ c=(((db_)k.hi+(db_)u.hi)*4294967296.0+(db_)k.lo+(db_)u.lo)*1e-7;ZR c>w-WALL_EXTRA?c:w-WALL_EXTRA;}}
#endif
ZR w;}ZS ull rngS=0x9E3779B97F4A7C15ULL;ZS Z18 ull rng(void){rngS ^= rngS>>12;rngS ^= rngS<<25;rngS ^= rngS>>27;ZR rngS*0x2545F4914F6CDD1DULL;}
ZS Z18 ZI HM(HG r,ZI n){ZR (ZI)(((ull)r*(ull)(HG)n)>>32);}ZS ZI popc(ull x){ZI c=0;Z13(x){x&=x-1;c++;} ZR c;}
ZS Z18 ZI HS(Z09 ull *b,ZI i){ZR (ZI)((b[i>>6]>>(i & 63)) & 1ULL);}ZS Z18 void setBit(ull *b,ZI i){b[i>>6]|=1ULL<<(i & 63);}ZS char *inBuf;
ZS size_t inLen,inPos;ZS void readAll(void){size_t cap=(size_t)1<<22,n=0;inBuf=(char *)malloc(cap+1);for(;;){size_t got=fread(inBuf+n,1,cap-n,stdin);n+=got;if(n<cap) break;
cap <<= 1;inBuf=(char *)realloc(inBuf,cap+1);}inBuf[n]=0;inLen=n;inPos=0;}
ZS Z18 void skipWs(void) { Z13 (inPos < inLen && (Z01 char)inBuf[inPos] <= ' ') inPos++; }
ZS ll readInt(void){ll v=0;skipWs();
	Z13 (inPos < inLen && inBuf[inPos] >= '0' && inBuf[inPos] <= '9') v = v * 10 + (inBuf[inPos++] - '0');
ZR v;}ZS ZI readMilli(void){ZI v=0;skipWs();
	Z13 (inPos < inLen && inBuf[inPos] >= '0' && inBuf[inPos] <= '9') v = v * 10 + (inBuf[inPos++] - '0');
v*=1000;
	if (inPos < inLen && inBuf[inPos] == '.') {
ZI mul=100;inPos++;
	Z13 (inPos < inLen && inBuf[inPos] >= '0' && inBuf[inPos] <= '9') {
	v += (inBuf[inPos++] - '0') * mul;
mul/=10;}}ZR v;}ZS void readInput(void){ZI i,j;readAll();N=(ZI)readInt();L0=readInt();Bud=readInt();Qsum=0;for(i=0;i<N;i++){Qsum+=readMilli();
OO[i]=(ZI)readInt();PI[i]=(ZI)readInt();PO[i]=(ZI)readInt();}for(i=0;i<N;i++) for(j=0;j<N;j++) W[i*SZ+j]=(HG)readMilli()<<12;
for(i=0;i<N;i++) for(j=0;j<N;j++) W[i*SZ+j]|=(HG)readMilli();M=(ZI)readInt();if(M>MAXM-8) M=MAXM-8;for(i=0;i<M;i++){eu[i]=(ZI)readInt()-1;ev[i]=(ZI)readInt()-1;}
for(i=0;i<N;i++){lo0[i]=(ZI)readInt();hi0[i]=(ZI)readInt();}free(inBuf);}ZS void preprocess(void){
ZS ZI rs[SZ+1],ra[MAXM],fillp[SZ+1],indeg[SZ],queue[SZ],inTopo[SZ],ku[MAXM],kv[MAXM];ZI i,t,w,qh=0,qt=0,m2=0;for(i=0;i<M;i++) rs[eu[i]+1]++;for(i=0;i<N;i++) rs[i+1]+=rs[i];
HI(fillp,rs,Z05(rs));for(i=0;i<M;i++) ra[fillp[eu[i]]++]=ev[i];for(i=0;i<M;i++) indeg[ev[i]]++;for(i=0;i<N;i++) if(!indeg[i]) queue[qt++]=i;Z13(qh<qt){ZI u=queue[qh++];
inTopo[u]=1;for(t=rs[u];t<rs[u+1];t++) if(--indeg[ra[t]]==0) queue[qt++]=ra[t];}for(i=0;i<N;i++) if(!inTopo[i]) queue[qt++]=i;HI(topo,queue,Z05(ZI)*(size_t)N);
for(t=N-1;t>=0;t--){ZI u=topo[t],e;for(e=rs[u];e<rs[u+1];e++){ZI v=ra[e];for(w=0;w<8;w++) Hn[u][w]|=Hn[v][w];setBit(Hn[u],v);}}
for(i=0;i<N;i++){ZI v;for(v=0;v<N;v++) if(HS(Hn[i],v)) setBit(ancs[v],i);}for(i=0;i<N;i++){ull un[8];ZI e;CLEAR(un);
for(e=rs[i];e<rs[i+1];e++) for(w=0;w<8;w++) un[w]|=Hn[ra[e]][w];for(e=rs[i];e<rs[i+1];e++) if(!HS(un,ra[e])){ku[m2]=i;kv[m2]=ra[e];m2++;}}CLEAR(HB);CLEAR(HA);
for(i=0;i<m2;i++){HB[ku[i]+1]++;HA[kv[i]+1]++;}for(i=0;i<N;i++){HB[i+1]+=HB[i];HA[i+1]+=HA[i];}HI(fillp,HB,Z05(HB));
for(i=0;i<m2;i++) Hg[fillp[ku[i]]++]=kv[i];HI(fillp,HA,Z05(HA));for(i=0;i<m2;i++) Hm[fillp[kv[i]]++]=ku[i];for(i=0;i<N;i++){ZI na=0,nd=0;
for(w=0;w<8;w++){na+=popc(ancs[i][w]);nd+=popc(Hn[i][w]);}lo[i]=lo0[i]>na+1?lo0[i]:na+1;hi[i]=hi0[i]<N-nd?hi0[i]:N-nd;}for(t=0;t<N;t++){ZI u=topo[t],e;
for(e=HB[u];e<HB[u+1];e++) if(lo[Hg[e]]<lo[u]+1) lo[Hg[e]]=lo[u]+1;}for(t=N-1;t>=0;t--){ZI u=topo[t],e;
for(e=HB[u];e<HB[u+1];e++) if(hi[u]>hi[Hg[e]]-1) hi[u]=hi[Hg[e]]-1;}for(i=0;i<N;i++){ZI y;for(y=0;y<N;y++){ZI a,b,ok=1;if(y==i||HS(Hn[y],i)) Z00;
for(w=0;w<8&&ok;w++) if(Hn[i][w] & ancs[y][w]) ok=0;if(!ok) Z00;a=lo[i]>lo[y]-1?lo[i]:lo[y]-1;b=hi[i]<hi[y]-1?hi[i]:hi[y]-1;if(a<=b) setBit(canF[i],y);}}}
ZS ZI ZQ[SZ+2];ZS ZI HE[SZ+1];ZS db_ ZO[SZ+2],ZP[SZ+2];ZS db_ dOO[SZ+1],dPI[SZ+1];ZS ZI Hz[SZ+2],slR[SZ+2];ZS Z02 LW[SZ*SZ],LWT[SZ*SZ];
ZS Z02 HH[SZ+2];ZS ZI lwKind=-1;ZS ll curG,curE,Z07,gRef;ZS db_ curF,invB,HN,Hc,curT;ZS db_ gMu=1.0;ZS db_ muRate=0.03,muMax=200.0;
ZS ZI nUp,nBlk;ZS ZI costMode;ZS ZI Z04[SZ+2];ZS db_ Ht;ZS ZI haveBest;ZS ZI Hp[SZ+2];ZS Z02 tmpF[SZ+2];
#define LOGN 4096
ZS db_ logTab[LOGN];ZS ZI candS[SZ+1][KC],candP[SZ+1][KC],HZ[SZ+1],HY[SZ+1];ZS Z02 Hi[SZ+1][KC],Hh[SZ+1][KC];
ZS void Hb(Z09 ZI *p,ll *G,ll *E,ll *C){ll g=0,e=0,c=0,tok=L0;ZI k;for(k=1;k<=N;k++){ZI x=p[k];c+=(ll)PI[x]*tok+(ll)PO[x]*OO[x];tok+=OO[x];
if(k>1){HG w=W[p[k-1]*SZ+x];g+=(ll)(w>>12);e+=(ll)(w & 4095);}}*G=g;*E=e;*C=c;}ZS db_ HP(ll G,ll E,ll C){
ZR log((db_)(Qsum+G)+1e-9)-(db_)C*invB-2e-6*(db_)E;}ZS Z18 db_ Ha(HG weight,db_ HF){ZR (weight>>12)*HF-2e-6*(weight&4095);}
ZS void fillLW(void){ZI x,y,p;if(costMode){if(lwKind!=0){CLEAR(LW);CLEAR(LWT);lwKind=0;}for(p=0;p<=N;p++) HH[p]=0;ZR;}{db_ lam=1.0/((db_)(Qsum+curG)+1e-9);
gRef=curG;lwKind=1;for(x=0;x<N;x++){Z09 HG *w=W+x*SZ;Z02 *o=LW+x*SZ;for(y=0;y<N;y++) o[y]=(Z02)(Ha(w[y],lam));}for(x=0;x<N;x+=16) for(y=0;y<N;y+=16){
ZI x1=x+16<N?x+16:N,y1=y+16<N?y+16:N,u,v;for(u=x;u<x1;u++) for(v=y;v<y1;v++) LWT[v*SZ+u]=LW[u*SZ+v];}}for(p=0;p<=N;p++) HH[p]=LW[ZQ[p]*SZ+ZQ[p+1]];}
ZS Z18 ZI lwStale(void){db_ d=(db_)(curG-gRef);if(d<0) d=-d;ZR d>0.01*((db_)(Qsum+gRef)+1.0);}ZS void refreshF(void){
curF=costMode?-(db_)Z07*invB:HP(curG,curE,Z07);Hc=costMode?1e300:(db_)(Bud-Z07);}ZS void precPlaces(void);ZS void bkFix(ZI a,ZI b);
ZS void Z03(Z09 ZI *ord){ZI p;ZQ[0]=N;ZQ[N+1]=N;ZO[0]=0;ZP[0]=0;for(p=1;p<=N;p++){ZI x=ord[p];ZQ[p]=x;HE[x]=p;
ZO[p]=ZO[p-1]+OO[x];ZP[p]=ZP[p-1]+PI[x];Hz[p]=p-lo0[x];slR[p]=hi0[x]-p;}Hb(ZQ,&curG,&curE,&Z07);if(costMode||lwKind!=1||lwStale()) fillLW();
else for(p=0;p<=N;p++) HH[p]=LW[ZQ[p]*SZ+ZQ[p+1]];HN=invB*gMu;refreshF();precPlaces();bkFix(1,N);}ZS void Z15(ZI *to,Z09 ZI *from){
HI(to,from,(N+2)*Z05(*to));}ZS Z18 void HL(void){if(Hc<0) ZR;if(!haveBest||curF>Ht){haveBest=1;Ht=curF;Z15(Z04,ZQ);}}
ZS ZI Z11,Z17,hasCons;ZS ZI Hu[SZ+1],Hs[SZ+1];ZS void precRefS(ZI u){ZI e,f=N+1,a=N;
for(e=HB[u];e<HB[u+1];e++){ZI s=Hg[e],q=HE[s];if(q<f){f=q;a=s;}}Hu[u]=a;}ZS void precRefP(ZI w){ZI e,l=0,a=N+1;
for(e=HA[w];e<HA[w+1];e++){ZI s=Hm[e],q=HE[s];if(q>l){l=q;a=s;}}Hs[w]=a;}ZS void precPlaces(void){ZI x;HE[N]=N+1;HE[N+1]=0;
for(x=0;x<N;x++){precRefS(x);precRefP(x);}}ZS Z18 void precMovedL(ZI v){ZI t=HE[v],e;for(e=HA[v];e<HA[v+1];e++){ZI u=Hm[e];if(t<HE[Hu[u]]) Hu[u]=v;}
for(e=HB[v];e<HB[v+1];e++){ZI w=Hg[e];if(Hs[w]==v) precRefP(w);}}ZS Z18 void precMovedR(ZI v){ZI t=HE[v],e;
for(e=HB[v];e<HB[v+1];e++){ZI w=Hg[e];if(t>HE[Hs[w]]) Hs[w]=v;}for(e=HA[v];e<HA[v+1];e++){ZI u=Hm[e];if(Hu[u]==v) precRefS(u);}}
ZS ZI Hr(ZI i,ZI j,ZI k){ZI lenL=j-i+1,lenR=k-j,p,e;if(Z17){for(p=i;p<=j;p++) if(slR[p]<lenR) ZR 0;for(p=j+1;p<=k;p++) if(Hz[p]<lenL) ZR 0;}
if(!Z11) ZR 1;if(lenL<=lenR){for(p=i;p<=j;p++){ZI u=ZQ[p],f=HE[Hu[u]];if(f>k) Z00;if(f>j) ZR 0;
for(e=HB[u];e<HB[u+1];e++){ZI q=HE[Hg[e]];if(q>j&&q<=k) ZR 0;}}} else {for(p=j+1;p<=k;p++){ZI v=ZQ[p],l=HE[Hs[v]];if(l<i) Z00;if(l<=j) ZR 0;
for(e=HA[v];e<HA[v+1];e++){ZI q=HE[Hm[e]];if(q>=i&&q<=j) ZR 0;}}}ZR 1;}ZS void applyExchange(ZI i,ZI j,ZI k){ZI lenL=j-i+1,lenR=k-j,p;if(lenL<=lenR){
HI(Hp,ZQ+i,Z05(ZI)*(size_t)lenL);memmove(ZQ+i,ZQ+j+1,Z05(ZI)*(size_t)lenR);HI(ZQ+i+lenR,Hp,Z05(ZI)*(size_t)lenL);} else {
HI(Hp,ZQ+j+1,Z05(ZI)*(size_t)lenR);memmove(ZQ+i+lenR,ZQ+i,Z05(ZI)*(size_t)lenL);HI(ZQ+i,Hp,Z05(ZI)*(size_t)lenR);}for(p=i;p<=k;p++){
ZI x=ZQ[p];HE[x]=p;ZO[p]=ZO[p-1]+dOO[x];ZP[p]=ZP[p-1]+dPI[x];Hz[p]=p-lo0[x];slR[p]=hi0[x]-p;}if(Z17) bkFix(i,k);if(Z11){ZI m=i+lenR;
if(lenR<=lenL){for(p=i;p<m;p++) precMovedL(ZQ[p]);}else {for(p=m;p<=k;p++) precMovedR(ZQ[p]);}}}ZS void doExchange(ZI i,ZI j,ZI k,db_ dC){
ZI a=ZQ[i-1],b=ZQ[i],c=ZQ[j],d=ZQ[j+1],e=ZQ[k],f=ZQ[k+1];ZI lenL=j-i+1,lenR=k-j;HG wo=W[a*SZ+b]+W[c*SZ+d]+W[e*SZ+f],wn=W[a*SZ+d]+W[e*SZ+b]+W[c*SZ+f];
if(lenL>1) HI(tmpF,HH+i,Z05(Z02)*(size_t)(lenL-1));if(lenR>1) memmove(HH+i,HH+j+1,Z05(Z02)*(size_t)(lenR-1));
if(lenL>1) HI(HH+i+lenR,tmpF,Z05(Z02)*(size_t)(lenL-1));HH[i-1]=LW[a*SZ+d];HH[i+lenR-1]=LW[e*SZ+b];HH[k]=LW[c*SZ+f];applyExchange(i,j,k);
curG+=(ll)(wn>>12)-(ll)(wo>>12);curE+=(ll)(wn & 4095)-(ll)(wo & 4095);Z07+=(ll)dC;refreshF();HL();}ZS Z18 ZI acceptDelta(db_ d){if(d>=0) ZR 1;
ZR d>curT*logTab[rng()>>52];}ZS ZI tryExchange(ZI i,ZI j,ZI k){db_ OL=ZO[j]-ZO[i-1],PL=ZP[j]-ZP[i-1],OR_=ZO[k]-ZO[j],PR=ZP[k]-ZP[j];
db_ dC=OR_*PL-OL*PR,d;if(dC>0){nUp++;if(dC>Hc){nBlk++;ZR 0;}}d=(db_)LW[ZQ[i-1]*SZ+ZQ[j+1]]+(db_)LW[ZQ[k]*SZ+ZQ[i]]+(db_)LW[ZQ[j]*SZ+ZQ[k+1]]
- (db_)HH[i-1]-(db_)HH[j]-(db_)HH[k]-dC*HN;if(!acceptDelta(d)) ZR 0;if(!Hr(i,j,k)) ZR 0;doExchange(i,j,k,dC);ZR 1;}
ZS void swapLight(ZI a,ZI b,db_ dC){ZI x=ZQ[a],y=ZQ[b],A=ZQ[a-1],Cn=ZQ[a+1],Dp=ZQ[b-1],Fn=ZQ[b+1],p;HG wo=W[A*SZ+x]+W[x*SZ+Cn]+W[Dp*SZ+y]+W[y*SZ+Fn];
HG wn=W[A*SZ+y]+W[y*SZ+Cn]+W[Dp*SZ+x]+W[x*SZ+Fn];db_ dO=dOO[y]-dOO[x],dP=dPI[y]-dPI[x];ZQ[a]=y;ZQ[b]=x;HE[y]=a;HE[x]=b;if(Z11){precMovedL(y);precMovedR(x);}
HH[a-1]=LW[A*SZ+y];HH[a]=LW[y*SZ+Cn];HH[b-1]=LW[Dp*SZ+x];HH[b]=LW[x*SZ+Fn];for(p=a;p<b;p++){ZO[p]+=dO;ZP[p]+=dP;}
Hz[a]=a-lo0[y];slR[a]=hi0[y]-a;Hz[b]=b-lo0[x];slR[b]=hi0[x]-b;if(Z17){bkFix(a,a);bkFix(b,b);}
curG+=(ll)(wn>>12)-(ll)(wo>>12);curE+=(ll)(wn & 4095)-(ll)(wo & 4095);Z07+=(ll)dC;Hc-=dC;}ZS void doSwap(ZI a,ZI b,db_ dC){swapLight(a,b,dC);refreshF();HL();}
ZS ZI trySwap(ZI a,ZI b){ZI x,y,dist;db_ sOM,sPM,dC,d;if(a>b){ZI t=a;a=b;b=t;}if(a==b) ZR 0;if(b==a+1) ZR tryExchange(a,a,b);x=ZQ[a];y=ZQ[b];dist=b-a;
if(slR[a]<dist||Hz[b]<dist) ZR 0;if(Z11&&(HE[Hu[x]]<=b||HE[Hs[y]]>=a)) ZR 0;sOM=ZO[b-1]-ZO[a];sPM=ZP[b-1]-ZP[a];
dC=(dPI[x]-dPI[y])*sOM+(dOO[y]-dOO[x])*sPM+dOO[y]*dPI[x]-dOO[x]*dPI[y];if(dC>0){nUp++;if(dC>Hc){nBlk++;ZR 0;}}
d=(db_)LW[ZQ[a-1]*SZ+y]+(db_)LW[y*SZ+ZQ[a+1]]+(db_)LW[ZQ[b-1]*SZ+x]+(db_)LW[x*SZ+ZQ[b+1]]
- (db_)HH[a-1]-(db_)HH[a]-(db_)HH[b-1]-(db_)HH[b]-dC*HN;if(!acceptDelta(d)) ZR 0;doSwap(a,b,dC);ZR 1;}
#define LIM_ADD(n)
ZS ZI bkR[SZ/16+2],bkL[SZ/16+2];ZS ZI winLong=48;ZS db_ limG=1.5;ZS void bkFix(ZI a,ZI b){ZI t,u;for(t=a>>4;t<=b>>4;t++){
ZI u0=t<<4,u1=u0+15,mr=1<<30,ml=1<<30;if(u0<1) u0=1;if(u1>N) u1=N;for(u=u0;u<=u1;u++){if(slR[u]<mr) mr=slR[u];if(Hz[u]<ml) ml=Hz[u];}bkR[t]=mr;bkL[t]=ml;}}
ZS ZI minOver(Z09 ZI *v,Z09 ZI *bk,ZI a,ZI b){ZI m=1<<30,t;if(b-a<24){for(t=a;t<=b;t++) if(v[t]<m) m=v[t];LIM_ADD((b-a+2)>>1);ZR m;}{ZI ba=(a+15)>>4,bb=(b+1)>>4;
for(t=a;t<(ba<<4);t++) if(v[t]<m) m=v[t];for(t=ba;t<bb;t++) if(bk[t]<m) m=bk[t];for(t=bb<<4;t<=b;t++) if(v[t]<m) m=v[t];LIM_ADD(8+((bb-ba)>>1));}ZR m;}
ZS ZI rP,rQ,rL,aV,aStop,cV,cStop,aCap,cCap,capKnown,rOut,rSteps,rCnt;ZS db_ limC=0;ZS ZI limM(ZI p,ZI q,ZI *kHiOut,ZI *iLoOut){ZI L=q-1-p,kHi=N,iLo=1,t,e;
if(Z17){if(Hz[q]<L) kHi=q-1;if(slR[p]<L) iLo=p+1;}if(Z11){if(HE[Hs[ZQ[q]]]>p) kHi=q-1;if(HE[Hu[ZQ[p]]]<q) iLo=p+1;}if(kHi<q&&iLo>p) ZR 0;for(t=p+1;t<q;t++){
if(Z17){if(q-1+slR[t]<kHi) kHi=q-1+slR[t];if(p+1-Hz[t]>iLo) iLo=p+1-Hz[t];}if(Z11){ZI u=ZQ[t],f=HE[Hu[u]],l=HE[Hs[u]];if(f<=kHi){
if(f<q){f=N+1;for(e=HB[u];e<HB[u+1];e++){ZI z=HE[Hg[e]];if(z>=q&&z<f) f=z;}}if(f-1<kHi) kHi=f-1;}if(l>=iLo){
if(l>p){l=0;for(e=HA[u];e<HA[u+1];e++){ZI z=HE[Hm[e]];if(z<=p&&z>l) l=z;}}if(l+1>iLo) iLo=l+1;}}if(kHi<q&&iLo>p){LIM_ADD(t-p);ZR 0;}}LIM_ADD(L);if(Z17){
for(t=q;t<=kHi&&Hz[t]>=L;t++){}LIM_ADD(t-q);kHi=t-1;for(t=p;t>=iLo&&slR[t]>=L;t--){}LIM_ADD(p-t);iLo=t+1;if(kHi<q&&iLo>p) ZR 0;}*kHiOut=kHi;*iLoOut=iLo;ZR 1;}
ZS void rowCaps(void){aCap=rQ-1+minOver(slR,bkR,rP+1,rQ-1);cCap=rP+1-minOver(Hz,bkL,rP+1,rQ-1);capKnown=1;}ZS Z18 ZI okA(ZI k){Z13(aV<k){ZI t=aV+1;
if(aStop) ZR 0;LIM_ADD(1);rSteps++;if(Z17&&Hz[t]<rL){aStop=1;ZR 0;}if(Z11){ZI w=ZQ[t],l=HE[Hs[w]],e;if(l>rP){if(l<rQ){aStop=1;ZR 0;}
for(e=HA[w];e<HA[w+1];e++){ZI z=HE[Hm[e]];if(z>rP&&z<rQ){aStop=1;ZR 0;}}}}aV=t;}if(Z17){if(!capKnown) rowCaps();if(k>aCap) ZR 0;}ZR 1;}
ZS Z18 ZI okC(ZI i){Z13(cV>i){ZI t=cV-1;if(cStop) ZR 0;LIM_ADD(1);rSteps++;if(Z17&&slR[t]<rL){cStop=1;ZR 0;}if(Z11){ZI v=ZQ[t],f=HE[Hu[v]],e;
if(f<rQ){if(f>rP){cStop=1;ZR 0;}for(e=HB[v];e<HB[v+1];e++){ZI z=HE[Hg[e]];if(z>rP&&z<rQ){cStop=1;ZR 0;}}}}cV=t;}
if(Z17){if(!capKnown) rowCaps();if(i<cCap) ZR 0;}ZR 1;}ZS ZI bP,bQ,bLo,bHi,bA,bB,wA,wB;ZS ZI bMaxS[SZ+2],bMinP[SZ+2],bMinR[SZ+2],bMinL[SZ+2];
ZS ZI limB(ZI p,ZI q){ZI jLo=q,jHi=p-1,e;bP=p;bQ=q;if(Z17){if(p-slR[q]>jLo) jLo=p-slR[q];if(q-1+Hz[p]<jHi) jHi=q-1+Hz[p];}if(Z11){ZI y=ZQ[q],x=ZQ[p];
if(HE[Hu[y]]<=p){ZI l=0;for(e=HB[y];e<HB[y+1];e++){ZI z=HE[Hg[e]];if(z<=p&&z>l) l=z;} if(l>jLo) jLo=l;}
if(HE[Hs[x]]>=q){ZI f=N+1;for(e=HA[x];e<HA[x+1];e++){ZI z=HE[Hm[e]];if(z>=q&&z<f) f=z;} if(f-1<jHi) jHi=f-1;}}if(jLo>jHi) ZR 0;
bLo=jLo;bHi=jHi;bA=q-1;bB=p+1;wA=q-1;wB=p+1;bMaxS[q-1]=0;bMinP[p+1]=1<<30;bMinR[q-1]=1<<30;bMinL[p+1]=1<<30;ZR 1;}ZS Z18 ZI okB(ZI j){ZI e;if(j<bLo||j>bHi) ZR 0;
if(Z11){if(bA<j&&bB>j+1){if(bMaxS[bA]>j||bMinP[bB]<=j) ZR 0;if(j-bA<=bB-j-1){Z13(bA<j){ZI t=++bA,z=bMaxS[t-1],u=ZQ[t];
if(HE[Hu[u]]<=bP) for(e=HB[u];e<HB[u+1];e++){ZI w=HE[Hg[e]];if(w<=bP&&w>z) z=w;}bMaxS[t]=z;LIM_ADD(1);if(z>j) ZR 0;}} else {Z13(bB>j+1){
ZI t=--bB,m=bMinP[t+1],v=ZQ[t];if(HE[Hs[v]]>=bQ) for(e=HA[v];e<HA[v+1];e++){ZI w=HE[Hm[e]];if(w>=bQ&&w<m) m=w;}bMinP[t]=m;LIM_ADD(1);if(m<=j) ZR 0;}}}
if(bA>=j){if(bMaxS[j]>j) ZR 0;}else if(bMinP[j+1]<=j) ZR 0;}if(Z17){if(bP-bQ>=winLong) ZR minOver(slR,bkR,bQ,j)>=bP-j&&minOver(Hz,bkL,j+1,bP)>=j-bQ+1;
if(bMinR[wA<j?wA:j]<bP-j||bMinL[wB>j+1?wB:j+1]<j-bQ+1) ZR 0;Z13(wA<j){ZI t=++wA,m=bMinR[t-1];if(slR[t]<m) m=slR[t];bMinR[t]=m;LIM_ADD(1);if(m<bP-j) ZR 0;}
Z13(wB>j+1){ZI t=--wB,m=bMinL[t+1];if(Hz[t]<m) m=Hz[t];bMinL[t]=m;LIM_ADD(1);if(m<j-bQ+1) ZR 0;}}ZR 1;}
#define MAXC (2*KC+16)
ZS ZI cI[MAXC],cJ[MAXC],cK[MAXC],cM[MAXC];ZS db_ cD[MAXC],cC[MAXC],cWt[MAXC];ZS Z02 cE1[MAXC],cE2[MAXC],cE3[MAXC];ZS ZI stampA[SZ+2],stampB[SZ+2],HW;
#define PUT_S(aa,bb){ ZI a_=(aa),b_=(bb),u_=ZQ[a_],v_=ZQ[b_],dist=b_-a_;\
if((!Z17||(slR[a_]>=dist&&Hz[b_]>=dist))&&(!Z11||(HE[Hu[u_]]>b_&&HE[Hs[v_]]<a_))){ \
db_ dC=(dPI[u_]-dPI[v_])*(ZO[b_-1]-ZO[a_])+(dOO[v_]-dOO[u_])*(ZP[b_-1]-ZP[a_])+dOO[v_]*dPI[u_]-dOO[u_]*dPI[v_];\
cI[n]=a_;cJ[n]=-1;cK[n]=b_;cC[n]=dC;\
cD[n]=(db_)LW[ZQ[a_-1]*SZ+v_]+(db_)LW[v_*SZ+ZQ[a_+1]]+(db_)LW[ZQ[b_-1]*SZ+u_]+(db_)LW[u_*SZ+ZQ[b_+1]] \
- (db_)HH[a_-1]-(db_)HH[a_]-(db_)HH[b_-1]-(db_)HH[b_]-dC*HN;n++;} }
#define bswN 4
#define pcS 1
#define bswGate 0.1
ZS ZI bswOn;ZS ZI putBsw(ZI n,ZI i1,ZI i2,ZI a){ZI j1=i1+a-1,j2=i2+a-1,d=i2-i1,t,e;db_ OC,PC,OA,PA,OM,PM,dC;if(i1<1||j2>N||i2<j1+2||n>=MAXC) ZR n;
for(t=0;t<a;t++){ZI u=ZQ[i1+t],v=ZQ[i2+t];if(slR[i1+t]<d||Hz[i2+t]<d) ZR n;if(Z11){
if(HE[Hu[u]]<=j2) for(e=HB[u];e<HB[u+1];e++){ZI z=HE[Hg[e]];if(z>j1&&z<=j2) ZR n;}
if(HE[Hs[v]]>=i1) for(e=HA[v];e<HA[v+1];e++){ZI z=HE[Hm[e]];if(z>=i1&&z<i2) ZR n;}}}
OC=ZO[j1]-ZO[i1-1];PC=ZP[j1]-ZP[i1-1];OA=ZO[j2]-ZO[i2-1];PA=ZP[j2]-ZP[i2-1];OM=ZO[i2-1]-ZO[j1];PM=ZP[i2-1]-ZP[j1];
dC=(PC-PA)*OM+(OA-OC)*PM+OA*PC-OC*PA;cI[n]=i1;cJ[n]=-4;cK[n]=i2;cM[n]=a;cC[n]=dC;
cD[n]=(db_)LW[ZQ[i1-1]*SZ+ZQ[i2]]+(db_)LW[ZQ[j2]*SZ+ZQ[j1+1]]+(db_)LW[ZQ[i2-1]*SZ+ZQ[i1]]+(db_)LW[ZQ[j1]*SZ+ZQ[j2+1]]
- (db_)HH[i1-1]-(db_)HH[j1]-(db_)HH[i2-1]-(db_)HH[j2]-dC*HN;ZR n+1;}ZS ZI nGS[SZ+1],nGP[SZ+1];ZS ZI inG=4,inL=2;ZS ZI badW=24;
#define LSPLIT(n,ng){ a1=(n);b0=b1=0;if(swaps!=1){ ZI g_=(ng);if(g_>(n)) g_=(n);a1=inG<g_ ? inG : g_;b0=g_;b1=g_+inL<(n) ? g_+inL : (n);} }
#define LLOOP for(r=0;r<2;r++) for(t=r ? b0 : 0;t<(r ? b1 : a1);t++)
ZS Z18 ZI weakestEdge(Z09 Z02 *v,ZI a,ZI b,ZI reverse){Z09 Z02 *w=v+a;ZI n=b-a+1,i,k=-1;Z02 mv=1e30f;
#ifdef __SSE2__
if(n>=8){__m128 m=_mm_loadu_ps(w);for(i=4;i+4<=n;i+=4) m=_mm_min_ps(m,_mm_loadu_ps(w+i));m=_mm_min_ps(m,_mm_loadu_ps(w+n-4));m=_mm_min_ps(m,_mm_shuffle_ps(m,m,0x4E));
m=_mm_min_ps(m,_mm_shuffle_ps(m,m,0x11));ZI step=reverse?-4:4;for(i=reverse?n-4:0;i>=0&&i+4<=n;i+=step){Z01 z=(Z01)_mm_movemask_ps(_mm_cmpeq_ps(_mm_loadu_ps(w+i),m));
if(z) ZR a+i+(reverse?31-__builtin_clz(z):__builtin_ctz(z));}mv=_mm_cvtss_f32(m);for(i+=reverse?3:0;i>=0&&i<n;i+=reverse?-1:1)
if(w[i]==mv) ZR a+i;}
#endif
for(ZI h=0;h<n;h++){i=reverse?n-1-h:h;if(w[i]<mv){mv=w[i];k=a+i;}}ZR k;}ZS ZI rowEnum(ZI x,ZI y,db_ wxy,ZI swaps){ZI p=HE[x],q=HE[y],n=0,t,r,a1,b0,b1;
db_ base;if(q==p+1) ZR 0;HW++;if(q>p+1){ZI b=ZQ[p+1],c=ZQ[q-1],nb=HY[b],nc=HZ[c];
db_ OM=ZO[q-1]-ZO[p],PM=ZP[q-1]-ZP[p],oq=ZO[q-1],pq=ZP[q-1],op=ZO[p],pp=ZP[p];Z09 Z02 *inB=LWT+b*SZ,*outC=LW+c*SZ,*wb=Hh[b],*wc=Hi[c];
Z09 ZI *lb=candP[b],*lc=candS[c];if(hasCons){rP=p;rQ=q;rL=q-1-p;rSteps=0;rOut=limG*(db_)rL*(db_)rL>limC||(++rCnt & 31)==0;
if(rOut){aV=q-1;cV=p+1;aStop=0;cStop=0;capKnown=0;}else {ZI kHi=N,iLo=1;if(!limM(p,q,&kHi,&iLo)){nb=0;nc=0;kHi=q-1;iLo=p+1;}
aV=kHi;cV=iLo;aStop=1;cStop=1;capKnown=1;aCap=N+1;cCap=0;}}base=wxy-(db_)HH[p]-(db_)HH[q-1];
#define PUT_A(kk,win,wout){ ZI k_=(kk);if(stampA[k_]!=HW&&(!hasCons||okA(k_))){ db_ dC=(ZO[k_]-oq)*PM-OM*(ZP[k_]-pq);stampA[k_]=HW;\
{ Z02 e2=(win),e3=(wout);cI[n]=p+1;cJ[n]=q-1;cK[n]=k_;cC[n]=dC;cE1[n]=(Z02)wxy;cE2[n]=e2;cE3[n]=e3;\
cD[n]=base+(db_)e2+(db_)e3-(db_)HH[k_]-dC*HN;n++;} } }
#define PUT_C(ii,win,wout){ ZI i_=(ii);if(stampB[i_]!=HW&&(!hasCons||okC(i_))){ db_ dC=OM*(pp-ZP[i_-1])-(op-ZO[i_-1])*PM;stampB[i_]=HW;\
{ Z02 e1=(win),e2=(wout);cI[n]=i_;cJ[n]=p;cK[n]=q-1;cC[n]=dC;cE1[n]=e1;cE2[n]=e2;cE3[n]=(Z02)wxy;\
cD[n]=base+(db_)e1+(db_)e2-(db_)HH[i_-1]-dC*HN;n++;} } }
for(t=0;t<3&&q+t<=N;t++) PUT_A(q+t,inB[ZQ[q+t]],outC[ZQ[q+t+1]])
for(t=0;t<3&&p-t>=1;t++) PUT_C(p-t,inB[ZQ[p-t-1]],outC[ZQ[p-t]])
if(hasCons&&aStop&&cStop&&aV<q&&cV>p){nb=0;nc=0;}else if(badW>0){ZI kb,lim=q+badW;if(lim>N) lim=N;kb=weakestEdge(HH,q+3,lim,0);if(kb>=0) PUT_A(kb,inB[ZQ[kb]],outC[ZQ[kb+1]])
lim=p-badW;if(lim<1) lim=1;kb=weakestEdge(HH,lim-1,p-4,1)+1;if(kb>0) PUT_C(kb,inB[ZQ[kb-1]],outC[ZQ[kb]])}LSPLIT(nb,nGP[b])
LLOOP {ZI pe=HE[lb[t]];if(pe>=q) PUT_A(pe,wb[t],outC[ZQ[pe+1]])
else if(pe<p) PUT_C(pe+1,wb[t],outC[ZQ[pe+1]])}LSPLIT(nc,nGS[c])
LLOOP {ZI pg=HE[lc[t]];if(pg>q) PUT_A(pg-1,inB[ZQ[pg-1]],wc[t])
else if(pg<=p) PUT_C(pg,inB[ZQ[pg-1]],wc[t])}if(swaps&&q>=p+3){PUT_S(p+1,q) PUT_S(p,q-1)}if(swaps&&bswOn){ZI d=q-p-1,c1=slR[p+1]>=d&&Hz[q]>=d,c2=slR[p]>=d&&Hz[q-1]>=d;
if(c1 | c2) for(t=2;t<=bswN;t++){if(c1) n=putBsw(n,p+1,q,t);if(c2) n=putBsw(n,p-t+1,q-t,t);}}if(hasCons&&rOut) limC+=((db_)rSteps*(db_)rL-limC)*(1.0/64.0);} else {
ZI a=ZQ[q-1],f=ZQ[p+1],na=HZ[a],nf=HY[f];Z09 Z02 *outA=LW+a*SZ,*inF=LWT+f*SZ,*wa=Hi[a],*wf=Hh[f];Z09 ZI *la=candS[a],*lf=candP[f];
db_ oq=ZO[q-1],pq=ZP[q-1],op=ZO[p],pp=ZP[p];if(hasCons&&!limB(p,q)){na=0;nf=0;bLo=1;bHi=0;}base=wxy-(db_)HH[q-1]-(db_)HH[p];
#define PUT_B(jj,wout,win){ ZI j_=(jj);if(stampA[j_]!=HW&&(!hasCons||okB(j_))){ db_ dC=(op-ZO[j_])*(ZP[j_]-pq)-(ZO[j_]-oq)*(pp-ZP[j_]);stampA[j_]=HW;\
{ Z02 e1=(wout),e3=(win);cI[n]=q;cJ[n]=j_;cK[n]=p;cC[n]=dC;cE1[n]=e1;cE2[n]=(Z02)wxy;cE3[n]=e3;\
cD[n]=base+(db_)e1+(db_)e3-(db_)HH[j_]-dC*HN;n++;} } }
if(!hasCons||bLo<=bHi){for(t=0;t<3;t++){if(q+t<=p-1) PUT_B(q+t,outA[ZQ[q+t+1]],inF[ZQ[q+t]])
if(p-1-t>=q) PUT_B(p-1-t,outA[ZQ[p-t]],inF[ZQ[p-1-t]])}if(badW>0&&p-q>7){ZI jb,lim=q+badW;if(lim>p-4) lim=p-4;jb=weakestEdge(HH,q+3,lim,0);
if(jb>=0) PUT_B(jb,outA[ZQ[jb+1]],inF[ZQ[jb]])
lim=p-1-badW;if(lim<q+3) lim=q+3;jb=weakestEdge(HH,lim,p-4,1);if(jb>=0) PUT_B(jb,outA[ZQ[jb+1]],inF[ZQ[jb]])}LSPLIT(na,nGS[a])
LLOOP {ZI j=HE[la[t]]-1;if(j>=q&&j<=p-1) PUT_B(j,wa[t],inF[ZQ[j]])}LSPLIT(nf,nGP[f])
LLOOP {ZI j=HE[lf[t]];if(j>=q&&j<=p-1) PUT_B(j,outA[ZQ[j+1]],wf[t])}}if(swaps&&p<N) PUT_S(q,p+1)
if(swaps&&q>1) PUT_S(q-1,p)
if(swaps&&bswOn){ZI d=p+1-q,c1=p<N&&slR[q]>=d&&Hz[p+1]>=d,c2=q>1&&slR[q-1]>=d&&Hz[p]>=d;
if(c1 | c2) for(t=2;t<=bswN;t++){if(c1&&q+t-1<p) n=putBsw(n,q,p+1,t);if(c2&&p-t+1>q) n=putBsw(n,q-t,p-t+1,t);}}}ZR n;}ZS db_ hu[SZ+2],hv[SZ+2],du[SZ+2],dv[SZ+2],lamD;
ZS ZI Z14=0,useDual=1;ZS Z02 penF[SZ*SZ];ZS db_ kapP=1.0,muD=1.0;ZS ZI usePen=1,pCon=1,preAP=1;ZS db_ gEst=0.93;
ZS ZI cmpSmith(Z09 void *a,Z09 void *b);ZS void buildPen(void){ZS ZI o[SZ];db_ *I=(db_ *)malloc(Z05(db_)*N*N);ZI a,b,c;if(!I){usePen=0;ZR;}
for(a=0;a<N;a++) o[a]=a;qsort(o,(size_t)N,Z05(ZI),cmpSmith);for(a=0;a<N;a++) for(c=0;c<N;c++){ZI u=o[a],z=o[c];
db_ d=(db_)OO[u]*(db_)PI[z]-(db_)OO[z]*(db_)PI[u];if(d<0) d=-d;if(pCon&&c!=a){ZI zFirst=HS(ancs[u],z)||hi[z]<lo[u],zLast=HS(Hn[u],z)||lo[z]>hi[u];
if(c>a?zFirst:zLast) d=0;else if(c>a?zLast:zFirst) d=1e30;}I[a*N +c]=d;}for(a=0;a<N;a++){Z09 db_ *Ia=I+a*N;penF[o[a]*SZ+o[a]]=0;for(b=a+1;b<N;b++){Z09 db_ *Ib=I+b*N;
db_ sum=0;for(c=a+1;c<b;c++) sum+=Ia[c]<Ib[c]?Ia[c]:Ib[c];if(sum>1e30) sum=1e30;penF[o[a]*SZ+o[b]]=(Z02)(sum*invB);penF[o[b]*SZ+o[a]]=(Z02)((sum+Ia[b])*invB);}}free(I);}
#define CELLS 24
ZS Z02 places[SZ][CELLS];ZS void priceLocations(db_ blend){ZI n=N<CELLS?N:CELLS;for(ZI i=1;i<=N;i++){ZI x=ZQ[i];Z02 *row=places[x];db_ lowest=1e50;
for(ZI t=0;t<n;t++)row[t]=1e30f;ZI left=HE[Hs[x]]+1,Ho=HE[Hu[x]]-1;if(left<lo[x])left=lo[x];if(Ho>hi[x])Ho=hi[x];for(ZI k=1;k<=N;k++){db_ o,p;
if(k>=i){o=ZO[k]-ZO[i];p=ZP[k]-ZP[i];}else {o=ZO[k-1]-ZO[i-1];p=ZP[k-1]-ZP[i-1];}db_ value=(dPI[x]*o-dOO[x]*p)*invB;
ZI miss=k<left?left-k:k>Ho?k-Ho:0;if(miss){db_ dist=miss/(db_)N;value+=8*dist*dist/N+0.08/N;}ZI t=(k-1)*n/N;if(value<row[t])row[t]=(Z02)value;
if(value<lowest)lowest=value;}for(ZI t=0;t<n;t++)row[t]-=(Z02)lowest;}ZS Z02 field[2][2][SZ][CELLS];for(ZI outgoing=0;outgoing<2;outgoing++)
HI(field[0][outgoing],places,Z05(places));for(ZI step=1;step<=2;step++){for(ZI outgoing=0;outgoing<2;outgoing++){Z02 (*previous)[CELLS]=field[(step-1) & 1][outgoing];
Z02 (*next)[CELLS]=field[step & 1][outgoing];for(ZI x=0;x<N;x++){Z02 *row=next[x];for(ZI t=0;t<n;t++) row[t]=1e25f;ZI count=outgoing?HZ[x]:HY[x];
for(ZI i=0;i<count;i++){ZI y=outgoing?candS[x][i]:candP[x][i];ZI a=outgoing?x:y,b=outgoing?y:x;Z02 loss=(Z02)(-Ha(W[a*SZ+b],lamD)-du[a+1]-dv[b+1]);
for(ZI t=0;t<n;t++){Z02 value=loss+previous[y][t]*gMu;if(value<row[t]) row[t]=value;}}Z02 low=row[0];for(ZI t=1;t<n;t++) if(row[t]<low) low=row[t];for(ZI t=0;t<n;t++)
row[t]=places[x][t]+(Z02)(0.6/gMu)*(row[t]-low);}}}ZS db_ kernel[SZ][CELLS];db_ scaling[CELLS],mass[CELLS],bias[CELLS],thermal=0.1/N;for(ZI t=0;t<n;t++) scaling[t]=1;
for(ZI x=0;x<N;x++){db_ low=1e90;for(ZI t=0;t<n;t++){db_ v=field[0][0][x][t]+field[0][1][x][t]-places[x][t];kernel[x][t]=v;if(v<low) low=v;}for(ZI t=0;t<n;t++)
kernel[x][t]=exp(fmax(-45.,(low-kernel[x][t])/thermal));}for(ZI it=0;it<48;it++){memset(mass,0,Z05(mass));for(ZI x=0;x<N;x++){db_ sum=0;
for(ZI t=0;t<n;t++) sum+=kernel[x][t]*scaling[t];db_ inv=1/sum;for(ZI t=0;t<n;t++) mass[t]+=kernel[x][t]*inv;}for(ZI t=0;t<n;t++){ZI capacity=((t+1)*N+n-1)/n-(t*N+n-1)/n;
scaling[t]=capacity/mass[t];}}for(ZI t=0;t<n;t++) bias[t]=-thermal*0.65*log(scaling[t]);for(ZI side=0;side<2;side++) for(ZI x=0;x<N;x++){Z02 *row=field[0][side][x];
db_ low=1e90;for(ZI t=0;t<n;t++){row[t]+=(Z02)bias[t];if(row[t]<low) low=row[t];}for(ZI t=0;t<n;t++) row[t]-=(Z02)low;}ZS Z02 likelihood[2][SZ][CELLS];
db_ smooth=0.055/N;for(ZI side=0;side<2;side++) for(ZI x=0;x<N;x++){Z02 *p=likelihood[side][x];db_ sum=0;for(ZI t=0;t<n;t++){
p[t]=(Z02)exp(fmax(-45.,-field[0][side][x][t]/smooth));sum+=p[t];}for(ZI t=0;t<n;t++) p[t]/=(Z02)sum;}for(ZI x=0;x<N;x++) for(ZI y=x+1;y<N;y++){
Z02 forward=1e30f,back=1e30f;for(ZI t=0;t<n;t++){Z02 v=field[0][0][x][t]+field[0][1][y][t];if(v<forward) forward=v;v=field[0][0][y][t]+field[0][1][x][t];if(v<back) back=v;}
db_ ab=0,ba=0;for(ZI t=0;t<n;t++){ab+=likelihood[0][x][t]*likelihood[1][y][t];ba+=likelihood[0][y][t]*likelihood[1][x][t];}forward=.45*forward - .55*smooth*log(n*ab+1e-40);
back=.45*back - .55*smooth*log(n*ba+1e-40);db_ old=penF[x*SZ+y],reverse=penF[y*SZ+x];db_ base=old<reverse?old:reverse;if(base<10){
penF[x*SZ+y]=(Z02)(old+blend*(forward-base));penF[y*SZ+x]=(Z02)(reverse+blend*(back-base));}}}ZS ZI locW=0;
ZS void insertCand(ZI *lst,Z02 *val,ZI *cnt,ZI cap,ZI y,Z02 v){ZI t;if(*cnt==cap&&v<=val[cap-1]) ZR;t=*cnt<cap?*cnt:cap-1;
Z13(t>0&&val[t-1]<v){val[t]=val[t-1];lst[t]=lst[t-1];t--;}val[t]=v;lst[t]=y;if(*cnt<cap) (*cnt)++;}ZS db_ sdu[SZ+2],sdv[SZ+2];ZS ZI rcG=-1;
ZS Z18 __attribute__((always_inline)) void buildList(ZI x,ZI global,ZI Z08){ZI *ids=Z08?candP[x]:candS[x],*ng=Z08?nGP+x:nGS+x;
ZI *count=Z08?HY+x:HZ+x;Z02 *weights=Z08?Hh[x]:Hi[x];Z09 Z02 *row=(Z08?LWT:LW)+x*SZ;if(global){ZI n=0;for(ZI y=0;y<N;y++){
ZI a=Z08?y:x,b=Z08?x:y;if(!HS(canF[a],b))Z00;Z02 v=row[y];if(Z14&&useDual){ZI k=a*SZ+b;HG w=W[k];
v=(Z02)(Ha(w,lamD)-muD*(db_)penF[k]+du[a+1]+dv[b+1]);}insertCand(ids,weights,&n,kG,y,v);}*ng=n;}*count=*ng;if(locW<=0||kL<=0)ZR;
ZI low=HE[x]-locW,high=HE[x]+locW,n=0;if(low<1)low=1;if(high>N)high=N;Z02 Z16=-3e38f;for(ZI q=low;q<=high;q++){ZI y=ZQ[q],a=Z08?y:x,b=Z08?x:y;
Z02 v=row[y];if(v<=Z16||y==x||!HS(canF[a],b))Z00;ZI t=0;Z13(t<*ng&&ids[t]!=y)t++;if(t<*ng)Z00;insertCand(ids+*ng,weights+*ng,&n,kL,y,v);
if(n==kL)Z16=weights[*ng+kL-1];}*count+=n;}ZS void buildCandidates(ZI global){for(ZI x=0;x<N;x++){buildList(x,global,0);buildList(x,global,1);}}
typedef struct {ZI i,j,k,q,m;db_ d,c,of;Z02 e1,e2,e3;} ChCand;ZS ZI chDepth=12;ZS ZI chFirst=1;ZS db_ HC[SZ+1],HQ[SZ+1],wMaxAll,wMaxB;
ZS db_ rcThr=0.085;ZS void bestEdges(void){ZI x,t;for(x=0;x<N;x++){for(t=0;t<HZ[x];t++) Hi[x][t]=LW[x*SZ+candS[x][t]];
for(t=0;t<HY[x];t++) Hh[x][t]=LW[candP[x][t]*SZ+x];HC[x]=-1e300;HQ[x]=-1e300;
for(t=0;t<nGS[x];t++) if((db_)Hi[x][t]>HC[x]) HC[x]=(db_)Hi[x][t];
for(t=0;t<nGP[x];t++) if((db_)Hh[x][t]>HQ[x]) HQ[x]=(db_)Hh[x][t];}HC[N]=0;HQ[N]=0;
if(Z14){db_ r=1.0/(((db_)(Qsum+gRef)+1e-9)*lamD);for(x=0;x<=N;x++){sdu[x]=du[x+1]*r;sdv[x]=dv[x+1]*r;}}wMaxAll=-1e300;
for(x=0;x<N;x++) if(HC[x]>wMaxAll) wMaxAll=HC[x];wMaxB=0;for(x=0;x<N;x++){if(HC[x]>wMaxB) wMaxB=HC[x];if(HQ[x]>wMaxB) wMaxB=HQ[x];}}
ZS void applyLight(ZI i,ZI j,ZI k,db_ dC,Z02 e1,Z02 e2,Z02 e3){ZI lenL=j-i+1,lenR=k-j;{ZI a=ZQ[i-1],b=ZQ[i],c=ZQ[j],d=ZQ[j+1],e=ZQ[k],f=ZQ[k+1];
HG wo=W[a*SZ+b]+W[c*SZ+d]+W[e*SZ+f],wn=W[a*SZ+d]+W[e*SZ+b]+W[c*SZ+f];curG+=(ll)(wn>>12)-(ll)(wo>>12);curE+=(ll)(wn & 4095)-(ll)(wo & 4095);Z07+=(ll)dC;}
if(lenL>1) HI(tmpF,HH+i,Z05(Z02)*(size_t)(lenL-1));if(lenR>1) memmove(HH+i,HH+j+1,Z05(Z02)*(size_t)(lenR-1));
if(lenL>1) HI(HH+i+lenR,tmpF,Z05(Z02)*(size_t)(lenL-1));HH[i-1]=e1;HH[i+lenR-1]=e2;HH[k]=e3;applyExchange(i,j,k);Hc-=dC;}
ZS void bswLight(ZI i1,ZI i2,ZI a,db_ dC){ZI j1=i1+a-1,j2=i2+a-1,t,p;
HG wo=W[ZQ[i1-1]*SZ+ZQ[i1]]+W[ZQ[j1]*SZ+ZQ[j1+1]]+W[ZQ[i2-1]*SZ+ZQ[i2]]+W[ZQ[j2]*SZ+ZQ[j2+1]],wn;
for(t=0;t<a;t++){ZI u=ZQ[i1+t];ZQ[i1+t]=ZQ[i2+t];ZQ[i2+t]=u;}for(t=0;t+1<a;t++){Z02 f=HH[i1+t];HH[i1+t]=HH[i2+t];HH[i2+t]=f;}
wn=W[ZQ[i1-1]*SZ+ZQ[i1]]+W[ZQ[j1]*SZ+ZQ[j1+1]]+W[ZQ[i2-1]*SZ+ZQ[i2]]+W[ZQ[j2]*SZ+ZQ[j2+1]];HH[i1-1]=LW[ZQ[i1-1]*SZ+ZQ[i1]];HH[j1]=LW[ZQ[j1]*SZ+ZQ[j1+1]];
HH[i2-1]=LW[ZQ[i2-1]*SZ+ZQ[i2]];HH[j2]=LW[ZQ[j2]*SZ+ZQ[j2+1]];for(p=i1;p<=j2;p++){ZI x=ZQ[p];ZO[p]=ZO[p-1]+dOO[x];ZP[p]=ZP[p-1]+dPI[x];
if(p<=j1||p>=i2){HE[x]=p;Hz[p]=p-lo0[x];slR[p]=hi0[x]-p;}}bkFix(i1,j1);bkFix(i2,j2);if(Z11) for(t=0;t<a;t++){precMovedL(ZQ[i1+t]);precMovedR(ZQ[i2+t]);}
curG+=(ll)(wn>>12)-(ll)(wo>>12);curE+=(ll)(wn & 4095)-(ll)(wo & 4095);Z07+=(ll)dC;Hc-=dC;}ZS void chCommit(void){refreshF();HL();}
ZS db_ gCum,HU,Hk;ZS ZI gHave,gCap,gNTop,gNoI,gNoJ,gNoK;ZS ChCand gBc,gTop;
ZS void chTake(ZI i,ZI j,ZI k,db_ dC,db_ tot,Z02 e1,Z02 e2,Z02 e3){if(i==gNoI&&k==gNoK&&j==gNoJ) ZR;
if(tot>HU&&dC<=Hc&&(gNoK<0||tot>1e-10||tot<-1e-10)){HU=tot;gHave=1;gBc.i=i;gBc.j=j;gBc.k=k;gBc.d=tot-gCum;gBc.c=dC;gBc.e1=e1;gBc.e2=e2;gBc.e3=e3;ZR;}if(gCap){
ZI q2=-1,cc=N,ff=N;db_ w=1e300,of;if(rcG>0&&Z14){
db_ r1=(db_)e1+sdu[ZQ[i-1]]+sdv[ZQ[j+1]],r2=(db_)e2+sdu[ZQ[k]]+sdv[ZQ[i]],r3=(db_)e3+sdu[ZQ[j]]+sdv[ZQ[k+1]];if(i>1){w=r1;q2=i-1;}
if(r2<w){w=r2;q2=i+(k-j)-1;}if(k<N&&r3<w){w=r3;q2=k;}of=tot-w;} else {if(i>1){w=(db_)e1;q2=i-1;cc=ZQ[i-1];ff=ZQ[j+1];}
if((db_)e2<w){w=(db_)e2;q2=i+(k-j)-1;cc=ZQ[k];ff=ZQ[i];}if(k<N&&(db_)e3<w){w=(db_)e3;q2=k;cc=ZQ[j];ff=ZQ[k+1];}
of=tot-w+(HC[cc]>HQ[ff]?HC[cc]:HQ[ff]);}if(of<=Hk) ZR;gTop.i=i;gTop.j=j;gTop.k=k;gTop.q=q2;gTop.d=tot-gCum;gTop.c=dC;gTop.of=of;
gTop.e1=e1;gTop.e2=e2;gTop.e3=e3;gNTop=1;Hk=of;}}
#define pcD 1
ZS void chTakeSwap(ZI i1,ZI i2,ZI a,db_ dC,db_ tot){ZI j1=i1+a-1,j2=i2+a-1;ZI kind=a==1?-1:-4;if(gNoJ==kind&&i1==gNoI&&i2==gNoK) ZR;
if(tot>HU&&dC<=Hc&&(gNoK<0||tot>1e-10||tot<-1e-10)){HU=tot;gHave=1;gBc.i=i1;gBc.j=kind;gBc.k=i2;gBc.m=a;gBc.d=tot-gCum;gBc.c=dC;ZR;}if(gCap){ZI q2=-1,cc=N,ff=N;
db_ w=1e300,of,e;e=(db_)LW[ZQ[i1-1]*SZ+ZQ[i2]];if(i1>1){w=e;q2=i1-1;cc=ZQ[i1-1];ff=ZQ[i2];}
e=(db_)LW[ZQ[j2]*SZ+ZQ[j1+1]];if(e<w){w=e;q2=j1;cc=ZQ[j2];ff=ZQ[j1+1];}e=(db_)LW[ZQ[i2-1]*SZ+ZQ[i1]];if(e<w){w=e;q2=i2-1;cc=ZQ[i2-1];ff=ZQ[i1];}
e=(db_)LW[ZQ[j1]*SZ+ZQ[j2+1]];if(j2<N&&e<w){w=e;q2=j2;cc=ZQ[j1];ff=ZQ[j2+1];}of=tot-w+(HC[cc]>HQ[ff]?HC[cc]:HQ[ff]);if(of<=Hk) ZR;
gTop.i=i1;gTop.j=kind;gTop.k=i2;gTop.m=a;gTop.q=q2;gTop.d=tot-gCum;gTop.c=dC;gTop.of=of;gNTop=1;Hk=of;}}ZS void chRow(ZI x,ZI y,db_ wxy){
ZI n=rowEnum(x,y,wxy,pcD==2||(pcD==1&&Z17)||(pcD==3&&hasCons)?2:0),t,rg=rcG>0&&Z14;for(t=0;t<n;t++){if(cJ[t]<0) chTakeSwap(cI[t],cK[t],cJ[t]==-4?cM[t]:1,cC[t],gCum+cD[t]);
else {db_ tot=gCum+cD[t];if(tot<=HU){if(!gCap) Z00;if(!rg){Z02 m=cE1[t]<cE2[t]?cE1[t]:cE2[t];if(cE3[t]<m) m=cE3[t];if(tot-(db_)m+wMaxB<=Hk) Z00;}}
chTake(cI[t],cJ[t],cK[t],cC[t],tot,cE1[t],cE2[t],cE3[t]);}}}ZS ZI chainRepair(ZI q,db_ cum,ZI HR,db_ thr,ZI ni,ZI nj,ZI nk);
ZS ZI chFinish(db_ cum,ZI HR,db_ thr){if(gHave){if(gBc.j==-4) bswLight(gBc.i,gBc.k,gBc.m,gBc.c);else if(gBc.j<0) swapLight(gBc.i,gBc.k,gBc.c);
else applyLight(gBc.i,gBc.j,gBc.k,gBc.c,gBc.e1,gBc.e2,gBc.e3);ZR 1;}if(gNTop&&gTop.j<0){ChCand z=gTop;if(z.j==-4) bswLight(z.i,z.k,z.m,z.c);else swapLight(z.i,z.k,z.c);
if(chainRepair(z.q,cum+z.d,HR+1,thr,z.i,z.j,z.k)) ZR 1;if(z.j==-4) bswLight(z.i,z.k,z.m,-z.c);else swapLight(z.i,z.k,-z.c);ZR 0;}if(gNTop){ChCand z=gTop;
ZI lenR=z.k-z.j;Z02 o1=HH[z.i-1],o2=HH[z.j],o3=HH[z.k];applyLight(z.i,z.j,z.k,z.c,z.e1,z.e2,z.e3);if(chainRepair(z.q,cum+z.d,HR+1,thr,z.i,z.i+lenR-1,z.k)) ZR 1;
applyLight(z.i,z.i+lenR-1,z.k,-z.c,o1,o2,o3);}ZR 0;}ZS ZI extendChain(ZI q,db_ cum,ZI HR,db_ thr,ZI ni,ZI nj,ZI nk){
ZI c=ZQ[q],f=ZQ[q+1],t,rg=rcG>0&&Z14;db_ g0=cum-(db_)HH[q]-thr;gCum=cum;HU=thr;gHave=0;gNTop=0;Hk=thr;gNoI=ni;gNoJ=nj;gNoK=nk;gCap=HR<chDepth-1;
for(t=0;t<HZ[c];t++){ZI y=candS[c][t];db_ w1=(db_)Hi[c][t];if(y==f||g0+w1+(rg?sdv[y]-sdv[f]:0.0)<=0) Z00;chRow(c,y,w1);
if(chFirst&&gHave) ZR chFinish(cum,HR,thr);}for(t=0;t<HY[f];t++){ZI x=candP[f][t];db_ w1=(db_)Hh[f][t];if(x==c||g0+w1+(rg?sdu[x]-sdu[c]:0.0)<=0) Z00;
chRow(x,f,w1);if(chFirst&&gHave) break;}ZR chFinish(cum,HR,thr);}
#define CHAIN_HISTORY 32
ZS ZI pathArc[CHAIN_HISTORY];ZS db_ pathMargin[CHAIN_HISTORY];ZS HG failedChainKey[SZ*SZ],chainRetries;ZS Z02 failedChainMargin[SZ*SZ];
ZS ZI chainRepair(ZI q,db_ cum,ZI HR,db_ thr,ZI ni,ZI nj,ZI nk){ZI x=ZQ[q],y=ZQ[q+1],id=x*SZ+y;db_ margin=cum-thr;ZI remembered=HR;
for(ZI j=1;j<remembered;j++){if(pathArc[j]==id&&pathMargin[j]>=margin) ZR 0;}{pathArc[HR]=id;pathMargin[HR]=margin;}
HG key=(HG)(ZQ[q-1]+1)*0x9e3779b1u ^ (HG)(ZQ[q+2]+1)*0x85ebca6bu
^ (HG)(q>>3)*0xc2b2ae35u;key|=1;if(HR>0&&failedChainKey[id]==key&&failedChainMargin[id]>=margin&&(++chainRetries & 7)) ZR 0;
ZI result=extendChain(q,cum,HR,thr,ni,nj,nk);if(!result){failedChainKey[id]=key;failedChainMargin[id]=(Z02)margin;}ZR result;}
ZS ZI tryReverse(ZI a,ZI b,db_ Z16){if(b<=a)ZR 0;ZI left=ZQ[a-1],first=ZQ[a],last=ZQ[b],Ho=ZQ[b+1];
HG old=W[left*SZ+first]+W[last*SZ+Ho],add=W[left*SZ+last]+W[first*SZ+Ho];ll g=(ZI)(add>>12)-(ZI)(old>>12),e=(ZI)(add&4095)-(ZI)(old&4095),dc=0;for(ZI p=a;p<=b;p++){
ZI x=ZQ[p],dest=a+b-p;if(dest<lo[x]||dest>hi[x]||HE[Hs[x]]>=a)ZR 0;if(p>a){ZI y=ZQ[p-1];old=W[y*SZ+x];add=W[x*SZ+y];
g+=(ZI)(add>>12)-(ZI)(old>>12);e+=(ZI)(add&4095)-(ZI)(old&4095);dc+=(ll)(dOO[x]*(ZP[p-1]-ZP[a-1])-dPI[x]*(ZO[p-1]-ZO[a-1]));}}
if(dc>Hc||log1p(g/((db_)(Qsum+curG)+1e-9))-2e-6*e-dc*HN<=Z16)ZR 0;for(ZI i=a,j=b;i<j;i++,j--){ZI x=ZQ[i];ZQ[i]=ZQ[j];ZQ[j]=x;}
ll previous=gRef;Z03(ZQ);HL();if(gRef!=previous)bestEdges();ZR 1;}ZS ZI rowStep(ZI x,ZI y,db_ wxy,db_ thr){ZI n,t,r;db_ HD=-1e300;
if(reciprocal){HG z=(HG)rng();if((z&255)<100){ZI a=HE[x],b=HE[y];if(a>b){ZI t=a;a=b;b=t;}if((z&256)?tryReverse(a+1,b,thr):tryReverse(a,b-1,thr))ZR 1;}}
n=rowEnum(x,y,wxy,1);if(n==0) ZR 0;for(t=0;t<n;t++) if(cC[t]<=Hc&&cD[t]>HD) HD=cD[t];if(HD>-30.0*curT){
db_ invT=1.0/curT,ref=HD>0?HD:0,lim=ref-30.0*curT,stayW=exp(-ref*invT),sum=stayW,rr;for(t=0;t<n;t++){
if(cD[t]>lim&&cC[t]<=Hc){cWt[t]=exp((cD[t]-ref)*invT);sum+=cWt[t];} else cWt[t]=0;}rr=(db_)(rng()>>11)*(1.0/9007199254740992.0)*sum-stayW;if(rr>=0){
for(t=0;t<n;t++){if(cWt[t]>0){rr-=cWt[t];if(rr<0) break;}}if(t>=n) for(t=n-1;t>=0&&cWt[t]<=0;t--){}if(t>=0){if(cJ[t]==-4){bswLight(cI[t],cK[t],cM[t],cC[t]);chCommit();}
else if(cJ[t]<0) doSwap(cI[t],cK[t],cC[t]);else doExchange(cI[t],cJ[t],cK[t],cC[t]);ZR 1;}}}if(HD<-1e299) ZR 0;gCum=0;HU=1e300;gHave=0;gNTop=0;Hk=thr;
gNoI=-1;gNoJ=-1;gNoK=-1;gCap=1;for(t=0;t<n;t++){if(cJ[t]>=0){
if(!(rcG>0&&Z14)){Z02 m=cE1[t]<cE2[t]?cE1[t]:cE2[t];if(cE3[t]<m) m=cE3[t];if(cD[t]-(db_)m+wMaxB<=Hk) Z00;}
chTake(cI[t],cJ[t],cK[t],cC[t],cD[t],cE1[t],cE2[t],cE3[t]);}else if(pcS&&bswOn) chTakeSwap(cI[t],cK[t],cJ[t]==-4?cM[t]:1,cC[t],cD[t]);}r=chFinish(0.0,0,thr);if(r) chCommit();
ZR r;}ZS ZI pRow=180,pBlk=225,pSwp=248;ZS db_ cT0=0.5,cT1=0.008;ZS db_ cT1m=0.03;ZS ZI minCalls=4000;ZS db_ cTB0=0.05;ZS db_ fracP=0.12;
ZS ZI minNB=40;ZS db_ cLocW=0.1;ZS db_ candStep=0.025;ZS ZI cmBlock=128,cmSwap=224;ZS db_ cmT0=1.0,cmT1=0.0003,cmSlice=0.2,cmGrow=2.0;
ZS Z01 short distTab[1024];ZS Z09 Z01 char sizeTab[16]={1,1,1,1,1,1,1,1,2,2,2,2,3,3,4,5};
#define NBIN 40
ZS ZI aN[NBIN],aA[NBIN],aBin;ZS db_ aStart=0.3,aEnd=0.01;ZS db_ t0Min=0.1,t1Max=0.08;ZS db_ qFr=0.04,qRat=0.2;ZS db_ fitC[NBIN],fitV[NBIN];
ZS ZI fitN;ZS void fitAcc(void){ZS db_ bw[NBIN],bs[NBIN],bc[NBIN];ZI k,n=0;for(k=0;k<NBIN;k++){db_ w=(db_)aN[k]+1e-9;
bw[n]=w;bs[n]=(db_)aA[k];bc[n]=w*((db_)k+0.5);n++;Z13(n>=2&&bs[n-2]*bw[n-1]<bs[n-1]*bw[n-2]){bw[n-2]+=bw[n-1];bs[n-2]+=bs[n-1];bc[n-2]+=bc[n-1];n--;}}
for(k=0;k<n;k++){db_ v=bs[k]/bw[k];fitC[k]=bc[k]/bw[k]/NBIN;fitV[k]=log(v>1e-7?v:1e-7);}fitN=n;}ZS db_ progAt(db_ a){db_ la=log(a);ZI k;
if(fitN==0||fitV[0]<=la) ZR 0.0;for(k=1;k<fitN;k++) if(fitV[k]<=la) ZR fitC[k-1]+(fitC[k]-fitC[k-1])*(fitV[k-1]-la)/(fitV[k-1]-fitV[k]);ZR 1.0;}
ZS ZI verify(Z09 ZI *p);
#define BANK 512
#define BUCKETS 2048
ZS Z01 short routes[BANK][SZ],ancestry[SZ][BANK];ZS ZI samples,cursor;ZS ull salt[SZ],hashes[BANK],keys[BUCKETS];
ZS ZI heads[BUCKETS],links[BANK],groups[BANK],ages[BUCKETS];ZS ZI uniqueLast[SZ],edgeSource[SZ],edgeEpoch[SZ],edgeChoice[SZ];
ZS db_ values[2][BANK],tokens[BANK],edgeValue[SZ];ZS ZI generation,joinEpoch;ZS void sampleOrder(Z09 ZI *order){ZI slot=cursor++%(BANK-1);
if(samples<BANK-1)samples++;for(ZI t=0;t<N;t++) routes[slot][t]=(Z01 short)order[t+1];}ZS void combineOrders(db_ until){if(!samples)ZR;
for(ZI t=0;t<N;t++) routes[samples][t]=(Z01 short)Z04[t+1];ZI count=samples+1;for(ZI x=0;x<N;x++){ull z=(ull)(x+1)*0x9e3779b97f4a7c15ULL;
z=(z^(z>>30))*0xbf58476d1ce4e5b9ULL;z=(z^(z>>27))*0x94d049bb133111ebULL;salt[x]=z^(z>>31);}for(ZI i=0;i<count;i++){hashes[i]=0;tokens[i]=L0;values[0][i]=0;}ZI layer=0;
for(ZI t=0;t<N;t++,layer^=1){if(!(t&7)&&Z06()>=until)ZR;++generation;ZI num=0;for(ZI i=0;i<count;i++){ull h=hashes[i];Z01 b=(Z01)(h>>41)&(BUCKETS-1);
Z13(ages[b]==generation&&keys[b]!=h)b=(b+1)&(BUCKETS-1);if(ages[b]!=generation){ages[b]=generation;keys[b]=h;heads[b]=-1;groups[num++]=b;}links[i]=heads[b];heads[b]=i;}
for(ZI h=0;h<num;h++){ZI i=heads[groups[h]];if(links[i]<0){ZI x=routes[i][t],last=t?routes[i][t-1]:N;values[layer^1][i]=values[layer][i]+LW[last*SZ+x]-tokens[i]*dPI[x]*HN;
ancestry[t][i]=(Z01 short)i;Z00;}ZI n=0;++joinEpoch;for(ZI j=i;j>=0;j=links[j]){ZI last=t?routes[j][t-1]:N;
if(edgeEpoch[last]!=joinEpoch){edgeEpoch[last]=joinEpoch;uniqueLast[n++]=last;edgeSource[last]=j;}else if(values[layer][j]>values[layer][edgeSource[last]])edgeSource[last]=j;}
++joinEpoch;for(ZI j=i;j>=0;j=links[j]){ZI x=routes[j][t];if(edgeEpoch[x]!=joinEpoch){edgeEpoch[x]=joinEpoch;db_ HD=-1e100;ZI parent=i;for(ZI k=0;k<n;k++){
ZI last=uniqueLast[k],p=edgeSource[last];db_ v=values[layer][p]+LW[last*SZ+x];if(v>HD){HD=v;parent=p;}}edgeValue[x]=HD-tokens[j]*dPI[x]*HN;edgeChoice[x]=parent;}
values[layer^1][j]=edgeValue[x];ancestry[t][j]=(Z01 short)edgeChoice[x];}}for(ZI i=0;i<count;i++){ZI x=routes[i][t];tokens[i]+=dOO[x];hashes[i]^=salt[x];}}ZI pick=0;
for(ZI i=1;i<count;i++)if(values[layer][i]>values[layer][pick])pick=i;ZI HJ[SZ+2];HJ[0]=HJ[N+1]=N;
for(ZI t=N-1;t>=0;t--){HJ[t+1]=routes[pick][t];pick=ancestry[t][pick];}ll g,e,c;Hb(HJ,&g,&e,&c);db_ f=HP(g,e,c);
if(c<=Bud&&f>Ht&&verify(HJ)){Z15(Z04,HJ);Ht=f;}}ZS HG rejected[SZ][SZ];ZS Z02 HO[SZ][SZ];
ZS Z18 HG routeSignature(ZI x,ZI y){ZI p=HE[x],q=HE[y];HG h=(HG)(ZQ[p-1]+1)*0x9e3779b1u ^ (HG)(ZQ[p+1]+1)*0x85ebca6bu;
h ^= (HG)(ZQ[q-1]+1)*0xc2b2ae35u ^ (HG)(ZQ[q+1]+1)*0x27d4eb2fu;h ^= (HG)((p-q+SZ)>>4)*0x165667b1u;ZR h | 1u;}ZS ZI slotTarget(ZI x,HG bits){if(bits&1){
if(!HY[x])ZR 0;ZI y=candP[x][HM(bits*2654435761u,HY[x])];ZR HE[y]+1;}if(!HZ[x])ZR 0;ZI y=candS[x][HM(bits*2654435761u,HZ[x])];ZR HE[y]-1;}
ZS db_ cycleValue(Z09 ZI *r,ZI n,ll *Hj){db_ delta=0,c=0,od[5],pd[5];for(ZI i=0;i<n;i++){ZI p=r[i],x=ZQ[r[i?i-1:n-1]],y=ZQ[p];
if(p<lo[x]||p>hi[x])ZR -1e90;ZI l=ZQ[p-1],h=ZQ[p+1];delta+=(db_)LW[l*SZ+x]+LW[x*SZ+h]-HH[p-1]-HH[p];od[i]=dOO[x]-dOO[y];pd[i]=dPI[x]-dPI[y];
c+=pd[i]*ZO[p-1]+od[i]*(ZP[N]-ZP[p]);}for(ZI i=0;i<n;i++)for(ZI j=0;j<n;j++)if(r[i]<r[j])c+=od[i]*pd[j];*Hj=(ll)c;ZR c<=Hc?delta-c*HN:-1e90;}
ZS ZI cycleAllowed(Z09 ZI *r,ZI n){for(ZI i=0;i<n;i++){ZI x=ZQ[r[i]],dest=r[(i+1)%n];for(ZI e=HA[x];e<HA[x+1];e++){ZI p=HE[Hm[e]];
for(ZI j=0;j<n;j++)if(r[j]==p){p=r[(j+1)%n];break;}if(p>=dest)ZR 0;}for(ZI e=HB[x];e<HB[x+1];e++){ZI p=HE[Hg[e]];
for(ZI j=0;j<n;j++)if(r[j]==p){p=r[(j+1)%n];break;}if(p<=dest)ZR 0;}}ZR 1;}ZS ZI extendSlots(ZI *r,ZI n,ZI maxDepth,ZI Hq,db_ Z16){ZI x=ZQ[r[n-1]];
for(ZI t=0;t<Hq;t++){ZI p=slotTarget(x,(HG)rng());if(p<1||p>N||p<lo[x]||p>hi[x])Z00;ZI j=0;Z13(j<n&&abs(p-r[j])>1)j++;if(j<n)Z00;r[n]=p;if(n>=2){ll Hj=0;
if(cycleValue(r,n+1,&Hj)>Z16&&(!Z11||cycleAllowed(r,n+1))){ZI HJ[SZ+2];Z15(HJ,ZQ);for(j=0;j<=n;j++)HJ[r[(j+1)%(n+1)]]=ZQ[r[j]];
ll gain,risk,cost;Hb(HJ,&gain,&risk,&cost);if(cost<=Bud&&HP(gain,risk,cost)-curF-Hj*(HN-invB)>Z16){
ll old=gRef;Z03(HJ);HL();if(old!=gRef)bestEdges();ZR 1;}}}if(n+1<maxDepth&&extendSlots(r,n+1,maxDepth,Hq,Z16))ZR 1;}ZR 0;}ZS ZI He;
ZS void anneal(db_ tStart,db_ tEnd,db_ T0,db_ T1){db_ logRatio=log(T1/T0),nextCand=0.0,nextGlob=0.0;ull it=0;ZI maxLen=N/2<40?N/2:40;
ZI tRow=costMode?0:pRow,tBlk=costMode?cmBlock:pBlk,tSwp=costMode?cmSwap:pSwp;db_ nextSample=0;curT=T0;if(N<2) ZR;CLEAR(aN);CLEAR(aA);aBin=0;for(;;){ull r1,r2;
HG a1,a2,b1,b2;ZI type;if((it & 255)==0){db_ now=Z06(),pr;if(now>=tEnd) break;pr=(now-tStart)/(tEnd-tStart);curT=T0*exp(logRatio*pr);aBin=(ZI)(pr*NBIN);
if(aBin>=NBIN) aBin=NBIN-1;if(aBin<0) aBin=0;if(He&&pr>=nextSample){ZI saveBest=(cursor & 3)==0;if(pr>=(He==1?0.25:0.0)&&(curF>Ht-0.020||saveBest))
sampleOrder(saveBest?Z04:ZQ);nextSample=pr+(He==1?0.74/(BANK-1):0.008);}if(costMode&&Z07<=Bud) break;if(!costMode&&muRate>0&&nUp>=48){
if(2*nBlk>nUp){gMu*=1.0+muRate;if(gMu>muMax) gMu=muMax;}else if(4*nBlk<nUp&&gMu>1.0){gMu/=1.0+muRate;if(gMu<1.0) gMu=1.0;}nUp=0;nBlk=0;HN=invB*gMu;}if(!costMode){ZI fresh=0;
if(lwStale()){fillLW();fresh=1;}if(pr>=nextCand){ZI g=pr>=nextGlob;buildCandidates(g);if(g){nextGlob+=Z14&&useDual?9.0:0.2;fresh=1;}nextCand+=locW>0?candStep:0.2;}
if(fresh) bestEdges();}}it++;r1=rng();r2=rng();a1=(HG)r1;a2=(HG)(r1>>32);b1=(HG)r2;b2=(HG)(r2>>32);type=(ZI)(a1 & 255);a1 >>= 8;if(type<tRow){ZI x,y,t;db_ w;
ZI pivot=HM(a2,N);if(Z11&&He&&(a1&1023)<36){ZI ranks[5]={HE[pivot]};if(extendSlots(ranks,1,4,2,0.85*curT*logTab[b2>>20]))Z00;}
if(((a1>>2)&255)<(reciprocal?48:150)&&!costMode){ZI p=HE[pivot]-(ZI)(!(a1&1));db_ weakness=HH[p]+(Z14?sdu[ZQ[p]]+sdv[ZQ[p+1]]:0);HG bits=b2;for(ZI k=1;k<3;k++){
bits=bits*1664525u+1013904223u;ZI q=HM(bits,N-1)+1;db_ score=HH[q]+(Z14?sdu[ZQ[q]]+sdv[ZQ[q+1]]:0);
if(score<weakness){weakness=score;pivot=(a1&1)?ZQ[q]:ZQ[q+1];}}}if(a1 & 1){x=pivot;if(!HZ[x]) Z00;t=HM(b1,HZ[x]);y=candS[x][t];w=(db_)Hi[x][t];} else {
y=pivot;if(!HY[y]) Z00;t=HM(b1,HY[y]);x=candP[y][t];w=(db_)Hh[y][t];}if(HE[y]!=HE[x]+1){HG key=routeSignature(x,y);db_ Z16=curT*logTab[b2>>20];
if(He&&rejected[x][y]==key&&(b2 & 255)<252 &&
(Z16>=HO[x][y]||(a2 & 255)<120)) Z00;aN[aBin]++;ZI success=rowStep(x,y,w,Z16);aA[aBin]+=success;
if(rejected[x][y]!=key||Z16<HO[x][y])
HO[x][y]=(Z02)Z16;rejected[x][y]=success?0:key;}} else if(type<tBlk){ZI s=sizeTab[a1 & 15],a,e,q;a1 >>= 4;if(s>=N) s=1;a=1+HM(a2,N-s+1);e=a+s-1;
{ZI d=distTab[b1>>22];q=(a1 & 8)?e+d:a-d;}if(q>e){if(q<=N) tryExchange(a,e,q);}else if(q<a){if(q>=1) tryExchange(q,a-1,e);}} else if(type<tSwp){ZI a=1+HM(a2,N),d,b;
d=distTab[b1>>22];b=(a1 & 16)?a+d:a-d;if(b>=1&&b<=N) trySwap(a,b);} else {ZI lenL=1+HM(a2,maxLen),lenR=1+HM(b1,maxLen),i=1+HM(b2,N),j=i+lenL-1,k=j+lenR;
if(k<=N) tryExchange(i,j,k);}}}ZS db_ calibrate(void){db_ sum=0;ZI cnt=0,tries;if(N<2) ZR 1e-9;for(tries=0;tries<20000&&cnt<2000;tries++){ull r=rng();
ZI i=1+HM((HG)r,N-1),d=1+(ZI)((r>>40) & 3),k=i+d;db_ dC,dl;if(k>N) Z00;if(!Hr(i,i,k)) Z00;
dC=(ZO[k]-ZO[i])*(ZP[i]-ZP[i-1])-(ZO[i]-ZO[i-1])*(ZP[k]-ZP[i]);
dl=(db_)LW[ZQ[i-1]*SZ+ZQ[i+1]]+(db_)LW[ZQ[k]*SZ+ZQ[i]]+(db_)LW[ZQ[i]*SZ+ZQ[k+1]]
- (db_)HH[i-1]-(db_)HH[i]-(db_)HH[k]-dC*HN;sum+=fabs(dl);cnt++;}if(cnt==0||sum<=0) ZR 1e-9;ZR sum/cnt;}ZS void edfOrder(ZI *ord){
ZS ZI done[SZ],need[SZ];ZI t,x,e;CLEAR(done);for(x=0;x<N;x++) need[x]=HA[x+1]-HA[x];for(t=1;t<=N;t++){ZI HD=-1;for(x=0;x<N;x++){
if(done[x]||need[x]||lo[x]>t) Z00;if(HD<0||hi[x]<hi[HD] ||
(hi[x]==hi[HD]&&(ll)OO[x]*PI[HD]<(ll)OO[HD]*PI[x])) HD=x;}if(HD<0) for(x=0;x<N;x++) if(!done[x]&&!need[x]&&(HD<0||hi[x]<hi[HD])) HD=x;
if(HD<0) for(x=0;x<N;x++) if(!done[x]){HD=x;break;}ord[t]=HD;done[HD]=1;for(e=HB[HD];e<HB[HD+1];e++) need[Hg[e]]--;}}ZS ZI byLo[SZ];
ZS ZI feasibleRest(Z09 char *placed,ZI t0){ZS ZI heap[SZ+1];ZI hn=0,ptr=0,t;for(t=t0;t<=N;t++){ZI top,last,i;Z13(ptr<N&&lo[byLo[ptr]]<=t){ZI x=byLo[ptr++];
if(!placed[x]){ZI v=hi[x];i=++hn;Z13(i>1&&heap[i>>1]>v){heap[i]=heap[i>>1];i >>= 1;}heap[i]=v;}}if(hn==0) ZR 0;top=heap[1];if(top<t) ZR 0;last=heap[hn--];i=1;for(;;){
ZI c=i<<1;if(c>hn) break;if(c<hn&&heap[c+1]<heap[c]) c++;if(heap[c]>=last) break;heap[i]=heap[c];i=c;}heap[i]=last;}ZR 1;}ZS ZI cmpLo(Z09 void *a,Z09 void *b){
ZI x=*(Z09 ZI *)a,y=*(Z09 ZI *)b;ZR lo[x]!=lo[y]?(lo[x]<lo[y]?-1:1):(x<y?-1:(x>y));}ZS ZI cmpSmith(Z09 void *a,Z09 void *b){
ZI x=*(Z09 ZI *)a,y=*(Z09 ZI *)b;ll l=(ll)OO[x]*PI[y],r=(ll)OO[y]*PI[x];ZR l!=r?(l<r?-1:1):(x<y?-1:(x>y));}ZS void smithOrder(ZI *ord){ZS char placed[SZ];
ZS ZI need[SZ],bySmith[SZ];ZI t,x,e,i;CLEAR(placed);for(x=0;x<N;x++){need[x]=HA[x+1]-HA[x];bySmith[x]=x;}qsort(bySmith,(size_t)N,Z05(ZI),cmpSmith);
for(t=1;t<=N;t++){ZI chosen=-1,checks=0;for(i=0;i<N&&checks<12;i++){x=bySmith[i];if(placed[x]||need[x]||lo[x]>t||hi[x]<t) Z00;checks++;placed[x]=1;
if(feasibleRest(placed,t+1)){chosen=x;break;}placed[x]=0;}if(chosen<0){for(x=0;x<N;x++) if(!placed[x]&&!need[x]&&lo[x]<=t&&(chosen<0||hi[x]<hi[chosen])) chosen=x;
if(chosen<0) for(x=0;x<N;x++) if(!placed[x]&&!need[x]&&(chosen<0||hi[x]<hi[chosen])) chosen=x;if(chosen<0) for(x=0;x<N;x++) if(!placed[x]){chosen=x;break;}placed[chosen]=1;}
ord[t]=chosen;for(e=HB[chosen];e<HB[chosen+1];e++) need[Hg[e]]--;}}ZS void costDescent(db_ tLimit){ZI improved=1,sweeps=0;Z13(improved&&sweeps<2000){ZI x;
improved=0;sweeps++;for(x=0;x<N;x++){ZI a=HE[x],p,e,bestT=a,lim;ll cum=0,HD=0;lim=hi[x];for(e=HB[x];e<HB[x+1];e++) if(HE[Hg[e]]-1<lim) lim=HE[Hg[e]]-1;
for(p=a+1;p<=lim;p++){ZI y=ZQ[p];if(Hz[p]<1) break;cum+=(ll)PI[x]*OO[y]-(ll)OO[x]*PI[y];if(cum<HD){HD=cum;bestT=p;}}lim=lo[x];
for(e=HA[x];e<HA[x+1];e++) if(HE[Hm[e]]+1>lim) lim=HE[Hm[e]]+1;cum=0;for(p=a-1;p>=lim;p--){ZI y=ZQ[p];if(slR[p]<1) break;cum+=(ll)OO[x]*PI[y]-(ll)PI[x]*OO[y];
if(cum<HD){HD=cum;bestT=p;}}if(HD<0){if(bestT>a) applyExchange(a,a,bestT);else applyExchange(bestT,a-1,a);Z07+=HD;improved=1;}}
if((sweeps & 3)==0&&Z06()>tLimit) break;}Z15(Hp,ZQ);Z03(Hp);}
#define KW 12
ZS Z01 char segPc[1<<KW],segLow[1<<KW];ZS ZI segK=KW,segStride=3;ZS ZI segBest(ZI s,ZI k){ZS ll dp[1<<KW],so[1<<KW];ZS Z01 char par[1<<KW];
ZI el[KW],pm[KW],nel[KW],full=(1<<k)-1,mask,t,e;ll cur=0,acc=0;Z09 ll INF=(ll)4e18;for(t=0;t<k;t++){ZI x=ZQ[s+t];el[t]=x;pm[t]=0;cur+=(ll)PI[x]*acc;acc+=OO[x];}
for(t=0;t<k;t++)
for(e=HA[el[t]];e<HA[el[t]+1];e++){ZI q=HE[Hm[e]];if(q>=s) pm[t]|=1<<(q-s);}dp[0]=0;so[0]=0;
for(mask=1;mask<=full;mask++){so[mask]=so[mask & (mask-1)]+OO[el[segLow[mask]]];dp[mask]=INF;}for(mask=0;mask<full;mask++){ll base=dp[mask],sm;ZI p,rest;if(base>=INF) Z00;
p=s+segPc[mask];sm=so[mask];for(rest=full & ~mask;rest;rest&=rest-1){ZI j=segLow[rest],x=el[j],nm;ll c;if((pm[j] & ~mask)||lo[x]>p||hi[x]<p) Z00;
c=base+(ll)PI[x]*sm;nm=mask | (1<<j);if(c<dp[nm]){dp[nm]=c;par[nm]=(Z01 char)j;}}}if(dp[full]>=cur) ZR 0;
for(mask=full,t=k-1;t>=0;t--){ZI j=par[mask];nel[t]=el[j];mask ^= 1<<j;}for(t=0;t<k;t++){ZI x=nel[t],p=s+t;ZQ[p]=x;HE[x]=p;ZO[p]=ZO[p-1]+OO[x];ZP[p]=ZP[p-1]+PI[x];
Hz[p]=p-lo0[x];slR[p]=hi0[x]-p;}Z07+=dp[full]-cur;ZR 1;}ZS void segDescent(db_ tLimit){ZI k=segK<N?segK:N,improved=1,s,rounds=0;if(k<3) ZR;
Z13(improved&&rounds<200){improved=0;rounds++;for(s=1;;s+=segStride){if(s>N-k+1) s=N-k+1;improved|=segBest(s,k);if(s==N-k+1) break;}if(Z06()>tLimit) break;}
Z15(Hp,ZQ);Z03(Hp);}ZS HG exPred[SZ];ZS ZI exCur[SZ+2],exBest[SZ+2],exFound;ZS db_ exBestF;
ZS void exDfs(ZI k,ZI last,ll G,ll E,ll cost,ll tok,HG used){ZI j;if(k>N){db_ F=HP(G,E,cost);
if(!exFound||F>exBestF){exFound=1;exBestF=F;HI(exBest,exCur,Z05(exCur));}ZR;}for(j=0;j<N;j++){ll nc;HG w;if((used>>j) & 1u) Z00;if(exPred[j] & ~used) Z00;
if(lo[j]>k||hi[j]<k) Z00;nc=cost+(ll)PI[j]*tok+(ll)PO[j]*OO[j];if(nc>Bud) Z00;w=W[last*SZ+j];exCur[k]=j;
exDfs(k+1,j,G+(ll)(w>>12),E+(ll)(w & 4095),nc,tok+OO[j],used | (1u<<j));}}ZS ZI dpMinCost(ZI *ord){ZI full=1<<N,mask,j,k,ok=0;ll *dp=(ll *)malloc(Z05(ll)*(size_t)full);
ZI *so=(ZI *)malloc(Z05(ZI)*(size_t)full);Z01 char *par=(Z01 char *)malloc((size_t)full),*pc=(Z01 char *)malloc((size_t)full);if(dp&&so&&par&&pc){
for(mask=0;mask<full;mask++) dp[mask]=-1;dp[0]=0;so[0]=0;pc[0]=0;for(mask=0;mask<full;mask++){ll tok;if(mask){ZI low=0,rest=mask & (mask-1);Z13(!((mask>>low) & 1)) low++;
so[mask]=so[rest]+OO[low];pc[mask]=(Z01 char)(pc[rest]+1);}if(dp[mask]<0) Z00;k=pc[mask]+1;tok=L0+so[mask];for(j=0;j<N;j++){ll nc;ZI nm;if((mask>>j) & 1) Z00;
if(exPred[j] & ~(HG)mask) Z00;if(lo[j]>k||hi[j]<k) Z00;nc=dp[mask]+(ll)PI[j]*tok;nm=mask | (1<<j);if(dp[nm]<0||nc<dp[nm]){dp[nm]=nc;par[nm]=(Z01 char)j;}}}
if(dp[full-1]>=0){mask=full-1;for(k=N;k>=1;k--){j=par[mask];ord[k]=j;mask ^= 1<<j;}ok=1;}}free(dp);free(so);free(par);free(pc);ZR ok;}
ZS ZI hungarian(ZI n,Z09 db_ *cost,ZI *colOfRow){ZS db_ u[SZ+2],v[SZ+2],minv[SZ+2];ZS ZI p[SZ+2],way[SZ+2];ZS char used[SZ+2];ZI i,j;
for(j=0;j<=n;j++){u[j]=0;v[j]=0;p[j]=0;way[j]=0;}for(i=1;i<=n;i++){ZI j0=0;p[0]=i;for(j=0;j<=n;j++){minv[j]=1e300;used[j]=0;}do {ZI i0=p[j0],j1=0;db_ delta=1e300;
Z09 db_ *row=cost+i0*(n+1);used[j0]=1;for(j=1;j<=n;j++) if(!used[j]){db_ cur=row[j]-u[i0]-v[j];if(cur<minv[j]){minv[j]=cur;way[j]=j0;}
if(minv[j]<delta){delta=minv[j];j1=j;}}for(j=0;j<=n;j++){if(used[j]){u[p[j]]+=delta;v[j]-=delta;} else minv[j]-=delta;}j0=j1;} Z13(p[j0]!=0);
do {ZI j1=way[j0];p[j0]=p[j1];j0=j1;} Z13(j0);}for(j=1;j<=n;j++) colOfRow[p[j]]=j;for(j=1;j<=n;j++){hu[j]=u[j];hv[j]=v[j];}ZR 1;}ZS void assignDuals(db_ lam){
ZI n=N+1,i,j;db_ *cost=(db_ *)malloc(Z05(db_)*(n+1)*(n+1));ZS ZI col[SZ+2];Z09 db_ BIG=1e6;if(!cost) ZR;for(i=0;i<=N;i++) for(j=0;j<=N;j++){db_ c;
if(i==N&&j==N) c=BIG;else if(i==N) c=(lo[j]<=1&&HA[j+1]==HA[j])?0.0:BIG;else if(j==N) c=(hi[i]>=N&&HB[i+1]==HB[i])?0.0:BIG;
else c=HS(canF[i],j)?-(Ha(W[i*SZ+j],lam))+(muD*(db_)penF[i*SZ+j]<1e3?muD*(db_)penF[i*SZ+j]:1e3):BIG;cost[(i+1)*(n+1)+j+1]=c;}hungarian(n,cost,col);
Z14=1;lamD=lam;for(j=1;j<=n;j++){du[j]=hu[j];dv[j]=hv[j];}free(cost);}ZS ZI verify(Z09 ZI *p){ZS ZI ps[SZ],seen[SZ];ZI k,i;ll G,E,C;CLEAR(seen);
for(k=1;k<=N;k++){ZI x=p[k];if(x<0||x>=N||seen[x]) ZR 0;seen[x]=1;ps[x]=k;}for(i=0;i<N;i++) if(ps[i]<lo0[i]||ps[i]>hi0[i]) ZR 0;
for(i=0;i<M;i++) if(ps[eu[i]]>=ps[ev[i]]) ZR 0;Hb(p,&G,&E,&C);ZR C<=Bud;}
#define BS 8192
#define BHS 32768
ZS ZI bsBeam=2048,bsK0=8,bsStep=4,bsOn=-1,bsKmax=28;ZS db_ bsRes=0.015;ZS db_ bsFrac=0.06,bsOrdThr=0.8,ordShare;ZS ull bKey[2][BS],bPM[SZ+2];
ZS db_ bVal[2][BS];ZS ZI bHt[BHS],bHst[BHS],bStamp,bsCut;ZS HG *bBk;ZS ZI bsOrd[SZ+2];ZS ZI bsPass(ZI K,db_ tLim){
ZI W=2*K-1,t,s,cur=0,cnt=1,base=0,b,e;ull full=(1ULL<<W)-1;if(!bBk){bBk=(HG *)malloc(Z05(HG)*(size_t)(N+1)*BS);if(!bBk) ZR 0;}for(b=1;b<=N;b++){ZI x=ZQ[b];ull m=0;
for(e=HA[x];e<HA[x+1];e++){ZI d=b-HE[Hm[e]];if(d<=W) m|=1ULL<<(W-d);}bPM[b]=m;}bKey[0][0]=(((1ULL<<K)-1)<<6) | 63;bVal[0][0]=0;bsCut=0;for(t=0;t<N;t++){
ZI b0=t-K+1,nx=cur ^ 1,nc=0,nb=-1;db_ thr=-1e300;HG *bk=bBk+(size_t)(t+1)*BS;if((t & 3)==0&&Z06()>tLim) break;if(cnt>bsBeam){ZI hist[64],k;db_ vLo=1e300,vHi=-1e300,sc;
for(s=0;s<cnt;s++){if(bVal[cur][s]<vLo) vLo=bVal[cur][s];if(bVal[cur][s]>vHi) vHi=bVal[cur][s];}CLEAR(hist);sc=63.999/(vHi-vLo+1e-300);
for(s=0;s<cnt;s++) hist[(ZI)((bVal[cur][s]-vLo)*sc)]++;for(k=63,s=0;k>0&&s+hist[k]<bsBeam;k--) s+=hist[k];thr=vLo+(db_)k/sc;bsCut=1;}bStamp++;for(s=0;s<cnt;s++){
db_ v=bVal[cur][s],skippedO=0,skippedP=0;ZI previous=N,first=N;ull k0,mask,fr;ZI lb,la,z,rmax;if(v<thr&&s!=base) Z00;
k0=bKey[cur][s];mask=k0>>6;lb=(ZI)(k0 & 63);la=lb==63?N:ZQ[b0+lb-1];z=__builtin_ctzll(~mask);rmax=z?z+K-1:0;for(fr=(~mask & full) | (1ULL<<W);fr;fr&=fr-1){
ZI r=__builtin_ctzll(fr),x,i;ull need,nk;db_ nv;HG h;if(r>rmax) break;b=b0+r;if(b<1) Z00;if(b>N) break;x=ZQ[b];nv=v;if(previous!=N){
ull suffixBits=(fr & (fr-1)) | (1ULL<<(W+1));ZI nextPos=b0+__builtin_ctzll(suffixBits),next=nextPos>N?N:ZQ[nextPos];nv+=(db_)LW[la*SZ+x]+LW[x*SZ+first]+LW[previous*SZ+next]
- LW[la*SZ+first]-LW[previous*SZ+x]-LW[x*SZ+next]
- (dOO[x]*skippedP-dPI[x]*skippedO)*HN;} else first=x;previous=x;skippedO+=dOO[x];skippedP+=dPI[x];if(t+1<lo[x]||t+1>hi[x]) Z00;need=bPM[b]>>(W-r);
if((mask & need)!=need) Z00;nk=(((mask | (1ULL<<r))>>1)<<6) | (ull)r;h=(HG)((nk*0x9E3779B97F4A7C15ULL)>>40) & (BHS-1);
Z13(bHst[h]==bStamp&&bKey[nx][bHt[h]]!=nk) h=(h+1) & (BHS-1);if(bHst[h]!=bStamp){if(nc==BS) Z00;bHst[h]=bStamp;bHt[h]=i=nc++;
bKey[nx][i]=nk;bVal[nx][i]=nv;bk[i]=(HG)s<<6 | (HG)r;} else {i=bHt[h];if(nv>bVal[nx][i]){bVal[nx][i]=nv;bk[i]=(HG)s<<6 | (HG)r;}}if(s==base&&b==t+1) nb=i;}}if(!nc) ZR 0;
cur=nx;cnt=nc;base=nb;}if(!t) ZR 0;for(ZI HJ=0;HJ<6&&HJ<cnt;HJ++){ZI used[SZ]={0},end=t;for(s=0,b=1;b<cnt;b++) if(bVal[cur][b]>bVal[cur][s]) s=b;
if(bVal[cur][s]<=1e-13) ZR 0;bVal[cur][s]=-1e300;for(b=t;b>=1;b--){HG w=bBk[(size_t)b*BS+s];ZI rank=b-K+(ZI)(w&63);bsOrd[b]=ZQ[rank];used[rank]=1;s=(ZI)(w>>6);}
for(b=1;b<=N;b++) if(!used[b]) bsOrd[++end]=ZQ[b];bsOrd[0]=bsOrd[N+1]=N;ll G,E,C;Hb(bsOrd,&G,&E,&C);db_ gain=HP(G,E,C)-HP(curG,curE,Z07);
if(gain<=1e-12||C>Bud||!verify(bsOrd)) Z00;Z03(bsOrd);HL();ZR 1;}ZR 0;}ZS void bsPolish(db_ tLim){ZI K=bsK0,gained=0;
Z13(K<=bsKmax&&Z06()<tLim){if(bsPass(K,tLim)){gained=1;Z00;}if(bsCut&&!gained) break;K+=bsStep;gained=0;}}
#define BN 28
ZS ZI windowStart,jobs,path[BN],Hd[BN+1][BN+1],Z08[BN+1][BN+1],Hv[BN],Hf[BN];ZS HG HV[BN];ZS ZI cutPos[BN+1];ZS ZI HX[BN];
ZS db_ Z10[BN+1][BN+1],Z12,baseLoss,sliceEnd;ZS ll inversion[BN][BN],inversionBudget;ZS ZI Hl[BN+1][BN+1];ZS db_ fixedQuality,Hy;
ZS ZI allFit;ZS HG overdue[SZ+1];ZS ull memoKey[8192];ZS db_ memoLoss[8192];ZS ll memoInversions[8192];ZS ZI memoGain[8192];
ZS ZI visits,finished;ZS void Hx(ZI last,HG remaining,ZI HR,ZI offset,db_ spent,ll inv,ZI gain){
if(spent>=Z12||inv>inversionBudget||finished||(remaining & overdue[offset])) ZR;if((++visits&127)==0&&Z06()>=sliceEnd){finished=1;ZR;}if(!remaining){
spent+=Z10[last][jobs];if(spent<Z12){ZI HJ[SZ+2];ll g,e,c;Z15(HJ,ZQ);ZI dst=windowStart;for(ZI i=0;i<jobs;i++){ZI j=path[i],len=HX[j];
HI(HJ+dst,ZQ+cutPos[j],len*Z05(ZI));dst+=len;}Hb(HJ,&g,&e,&c);db_ f=HP(g,e,c);if(f>Ht&&c<=Bud&&verify(HJ)){Ht=f;Z15(Z04,HJ);
Z12=baseLoss-(f-curF);}}ZR;}ull key=((ull)remaining<<5)+last+1;ZI h=(ZI)((key*0x9E3779B97F4A7C15ULL)>>51);if(memoKey[h]==key&&(allFit||inv>=memoInversions[h])){
ZI dg=memoGain[h]-gain;db_ maxQ=fixedQuality+memoGain[h];if(dg>0) maxQ+=100000.0*(jobs-HR+1);db_ penalty=(memoLoss[h]-spent)+Hy*dg;
if((dg==0&&spent>=memoLoss[h]) ||
(maxQ>0&&penalty+1e-12<=dg/maxQ)) ZR;}memoKey[h]=key;memoLoss[h]=spent;memoInversions[h]=inv;memoGain[h]=gain;HG dest=remaining|(1u<<jobs);db_ bound=spent;
for(HG rows=remaining|(1u<<last);rows;rows&=rows-1){ZI u=__builtin_ctz(rows),k=0;Z13(!(dest&(1u<<Hd[u][k]))) k++;bound+=Z10[u][Hd[u][k]];
if(bound>=Z12) ZR;}db_ colBound=spent;HG rows=remaining|(1u<<last);for(HG cols=dest;cols;cols&=cols-1){ZI x=__builtin_ctz(cols),q=0;
Z13(!(rows&(1u<<Z08[x][q]))) q++;colBound+=Z10[Z08[x][q]][x];if(colBound>=Z12) ZR;}for(ZI t=0;t<=jobs;t++){ZI x=Hd[last][t];
db_ v=spent+Z10[last][x];if(v>=Z12) break;if(!(remaining&(1u<<x))||(remaining&HV[x])||offset<Hv[x]||offset>Hf[x]) Z00;HG rest=remaining^(1u<<x);
ll Hj=0;for(HG m=rest;m;m&=m-1) Hj+=inversion[x][__builtin_ctz(m)];path[HR]=x;
Hx(x,rest,HR+1,offset+HX[x],v+Hj*invB,inv+Hj,gain+Hl[last][x]);}}ZS void HT(ZI n,db_ end){
db_ cost[(BN+2)*(BN+2)],lam=1.0/((db_)(Qsum+curG)+1e-9);ZI col[BN+2],head[BN+1],tail[BN+1],owner[SZ+2];ll outputs[BN],prices[BN];ZI HK=cutPos[0];
windowStart=HK;jobs=n;sliceEnd=end;for(ZI i=0;i<n;i++){ZI a=cutPos[i],b=cutPos[i+1];head[i]=ZQ[a];tail[i]=ZQ[b-1];HX[i]=b-a;
outputs[i]=ZO[b-1]-ZO[a-1];prices[i]=ZP[b-1]-ZP[a-1];Hv[i]=0;Hf[i]=N;HV[i]=0;for(ZI p=a;p<b;p++){ZI x=ZQ[p],offset=HK+p-a;
if(lo[x]-offset>Hv[i]) Hv[i]=lo[x]-offset;if(hi[x]-offset<Hf[i]) Hf[i]=hi[x]-offset;owner[p]=i;for(ZI e=HA[x];e<HA[x+1];e++){ZI q=HE[Hm[e]];
if(q>=HK&&q<a) HV[i]|=1u<<owner[q];}}for(ZI j=0;j<i;j++)
if(HV[i] & (1u<<j)) HV[i]|=HV[j];}tail[n]=ZQ[HK-1];head[n]=ZQ[cutPos[n]];for(ZI i=0;i<=n;i++){ZI x=tail[i];for(ZI j=0;j<=n;j++){
ZI y=head[j];HG w=W[x*SZ+y];Hl[i][j]=(ZI)(w>>12);db_ c=-Ha(w,lam);if(i==j||(x!=N&&y!=N&&!HS(canF[x],y))) c=1e4;cost[(i+1)*(n+2)+j+1]=c;if(i<n&&j<n){
ll d=outputs[i]*prices[j]-outputs[j]*prices[i];inversion[i][j]=d>0&&!(HV[j] & (1u<<i))&&Hf[i]>=Hv[j]+HX[j]?d:0;}}}hungarian(n+1,cost,col);
for(ZI i=0;i<=n;i++) for(ZI j=0;j<=n;j++){db_ d=cost[(i+1)*(n+2)+j+1]-hu[i+1]-hv[j+1];Z10[i][j]=d>0?d:0;ZI t=j;Z13(t&&Z10[i][Hd[i][t-1]]>Z10[i][j]){
Hd[i][t]=Hd[i][t-1];t--;}Hd[i][t]=j;}for(ZI j=0;j<=n;j++) for(ZI i=0;i<=n;i++){ZI t=i;Z13(t&&Z10[Z08[j][t-1]][j]>Z10[i][j]){
Z08[j][t]=Z08[j][t-1];t--;}Z08[j][t]=i;}Z12=Z10[n][0]+Z10[n-1][n];ll startInv=0;for(ZI i=0;i<n;i++){if(i) Z12+=Z10[i-1][i];
for(ZI j=i+1;j<n;j++) startInv+=inversion[i][j];}Z12+=(db_)startInv*invB;baseLoss=Z12;inversionBudget=startInv+(Bud-Z07);
fixedQuality=(db_)(Qsum+curG)+1e-9-Hl[n][0]-Hl[n-1][n];Hy=lam;ll worst=0;for(ZI i=0;i<n;i++){if(i)fixedQuality-=Hl[i-1][i];
for(ZI j=0;j<i;j++)worst+=inversion[i][j]+inversion[j][i];}allFit=worst<=inversionBudget;ZI Hq=cutPos[n]-HK;memset(overdue,0,(Hq+1)*Z05(*overdue));
for(ZI i=0;i<n;i++)if(Hf[i]<Hq)overdue[Hf[i]+1]|=1u<<i;for(ZI i=1;i<=Hq;i++)overdue[i]|=overdue[i-1];CLEAR(memoKey);visits=finished=0;
Hx(n,(1u<<n)-1,0,0,0,0,0);}ZS void Hw(ZI HK,ZI n,db_ end){for(ZI i=0;i<=n;i++) cutPos[i]=HK+i;HT(n,end);}
ZS void groupSearch(db_ end){ZI bag[SZ],next[SZ],votes[SZ];for(ZI it=0;Z06()<end;it++){ZI n=10+it%9;if(n>N) n=N;ZI span=n+2+HM((HG)rng(),35);if(span>N) span=N;
ZI a=1+HM((HG)rng(),N-span+1),b=a+span;Z03(Z04);memset(votes+a,0,span*Z05(ZI));for(ZI h=0;samples&&h<4;h++){
Z09 Z01 short *route=routes[HM((HG)rng(),samples)];for(ZI p=1;p<N;p++) next[route[p-1]]=route[p];next[route[N-1]]=N;
for(ZI p=a+1;p<b;p++) votes[p]+=next[ZQ[p-1]]!=ZQ[p];}cutPos[0]=a;cutPos[n]=b;ZI live=0;for(ZI p=a+1;p<b;p++) bag[live++]=p;for(ZI j=1;j<n;j++){ZI pick=0;
db_ HD=-1e90;for(ZI t=0;t<4;t++){ZI idx=HM((HG)rng(),live),p=bag[idx];db_ value=(db_)votes[p]/N-HH[p-1];if(Z14) value-=sdu[ZQ[p-1]]+sdv[ZQ[p]];
if(value>HD){HD=value;pick=idx;}}ZI p=bag[pick],k=j;bag[pick]=bag[--live];Z13(p<cutPos[k-1]){cutPos[k]=cutPos[k-1];k--;}cutPos[k]=p;}db_ stop=Z06()+0.0003;
HT(n,stop<end?stop:end);}}ZS void refineDisagreements(db_ end){if(!samples)ZR;ZI rank[SZ],next[SZ],boundary[SZ+2];
ZI offset=HM((HG)rng(),samples),stride=samples%37?37:1;ull seen[1024]={0};Z03(Z04);for(ZI pass=0;pass<samples&&Z06()<end;pass++){
Z09 Z01 short *donor=routes[(offset+pass*stride)%samples];for(ZI j=0;j<N;j++){rank[donor[j]]=j+1;next[donor[j]]=j+1<N?donor[j+1]:N;}ZI first=1,furthest=0,cuts=0;
boundary[0]=1;for(ZI p=1;p<=N;p++){ZI x=ZQ[p];if(rank[x]>furthest)furthest=rank[x];if(p<N&&next[x]!=ZQ[p+1])boundary[++cuts]=p+1;if(furthest!=p)Z00;if(p>first){
if(boundary[cuts]!=p+1)boundary[++cuts]=p+1;Z09 ZI Hq=22;ZI left=cuts>Hq?HM((HG)rng(),cuts-Hq+1):0;ZI Ho=cuts>Hq?left+Hq:cuts;if(Ho-left>=3){ZI n=0;
if(!left&&first>1)cutPos[n++]=first-1;for(ZI j=left;j<=Ho;j++)cutPos[n++]=boundary[j];if(Ho==cuts&&p<N)cutPos[n++]=p+2;ull key=0xcbf29ce484222325ULL;
for(ZI j=0;j<n;j++)key=(key^(Z01)cutPos[j])*0x100000001b3ULL;Z01 k=(Z01)(key^(key>>36))&1023;if(seen[k]!=key){seen[k]=key;db_ now=Z06(),before=Ht;
if(now>=end)ZR;HT(n-1,fmin(end,now+.00024));if(Ht>before){Z03(Z04);memset(seen,0,Z05(seen));break;}}}}first=p+1;cuts=0;boundary[0]=first;}}}
ZS void printOrder(Z09 ZI *p){ZS char out[SZ*8];ZI k,n=0;
	for (k = 1; k <= N; k++) n += sprintf(out + n, k < N ? "%d " : "%d\n", p[k] + 1);
fwrite(out,1,(size_t)n,stdout);}ZI main(void){ZS ZI HK[SZ+2],safe[SZ+2];ZI i,e,haveSafe=0;db_ tl=TIME_LIMIT,HF,tNow;clk0=clock();readInput();
invB=1.0/(db_)Bud;HN=invB*gMu;for(i=0;i<N;i++){dOO[i]=(db_)OO[i];dPI[i]=(db_)PI[i];}preprocess();Z11=HB[N]>0;for(i=0;i<N;i++) if(lo0[i]>1||hi0[i]<N) Z17=1;
hasCons=Z11 | Z17;{ZI nar=0;for(i=0;i<N;i++) if((db_)(hi0[i]-lo0[i])<0.1*N) nar++;bswOn=nar>=bswGate*N;}for(i=0;i<LOGN;i++) logTab[i]=log(((db_)i+0.5)/(db_)LOGN);
for(i=0;i<1024;i++){ZI d=(ZI)exp(log((db_)(N>2?N-1:1)+0.999)*((db_)i+0.5)/1024.0);distTab[i]=(Z01 short)(d<1?1:(d>N-1&&N>1?N-1:d));}locW=cLocW>0?(ZI)(cLocW*N)+4:0;
if(hasCons&&N>=40){db_ sum=0,sq=0,cross=0;ZI pairs=0,step=(N+47)/48;for(ZI x=0;x<N;x+=step) for(ZI y=x+step;y<N;y+=step){db_ u=W[x*SZ+y]>>12,v=W[y*SZ+x]>>12;
sum+=u+v;sq+=u*u+v*v;cross+=u*v;pairs++;}db_ meanTerm=sum*sum/(2*pairs),spread=sq-meanTerm;if(spread>0&&2*cross-meanTerm>0.55*spread){reciprocal=1;kG=KG;}}if(N<=20){
for(i=0;i<N;i++){exPred[i]=0;for(e=HA[i];e<HA[i+1];e++) exPred[i]|=1u<<Hm[e];}}if(N<=10){exCur[0]=N;exCur[N+1]=N;exDfs(1,N,0,0,0,L0,0);
if(exFound&&verify(exBest)){printOrder(exBest);ZR 0;}}edfOrder(HK);HK[0]=N;HK[N+1]=N;if(N<=20){ZS ZI dpo[SZ+2];
if(dpMinCost(dpo)){dpo[0]=N;dpo[N+1]=N;HI(HK,dpo,Z05(dpo));}}for(i=0;i<N;i++) byLo[i]=i;qsort(byLo,(size_t)N,Z05(ZI),cmpLo);Z03(HK);costDescent(0.4);{
ZS ZI alt[SZ+2];ll c1=Z07;Z15(HK,ZQ);smithOrder(alt);alt[0]=N;alt[N+1]=N;Z03(alt);costDescent(0.6);if(Z07>=c1) Z03(HK);}if(Z07>Bud){
db_ slice=cmSlice,tc=tl-0.1;for(i=1;i<(1<<KW);i++){segPc[i]=(Z01 char)(segPc[i>>1]+(i & 1));segLow[i]=(Z01 char)((i & 1)?0:segLow[i>>1]+1);}costMode=1;segDescent(tc);
if(Z07>Bud){costDescent(tc);segDescent(tc);}refreshF();haveBest=0;HL();Z13(Z07>Bud&&Z06()<tc){db_ t0=Z06(),t1=t0+slice<tc?t0+slice:tc;HF=calibrate();
anneal(t0,t1,HF*cmT0,HF*cmT1);if(Z07>Bud){Z03(Z04);costDescent(tc);segDescent(tc);HL();}slice*=cmGrow;}costMode=0;Z15(HK,ZQ);Z03(HK);}
if(Z07<=Bud){Z15(safe,ZQ);haveSafe=1;}if(haveSafe){haveBest=0;HL();HF=calibrate();tNow=Z06();if(bsOn<0){ZI x,y;db_ c=0;
for(x=0;x<N;x++) for(y=x+1;y<N;y++) if(HS(Hn[x],y)||HS(Hn[y],x)||hi[x]<lo[y]||hi[y]<lo[x]) c+=1;ordShare=N>1?c/(0.5*N*(N-1)):0;bsOn=N>=minNB&&ordShare>=bsOrdThr;}
if(tl-tNow<0.5){anneal(tNow,tl,HF*cTB0,HF*cT1);} else if(N<minNB){ZI runs=N<=30?6:2,r;for(r=0;r<runs;r++){db_ a=tNow+(tl-tNow)*r/runs,b=tNow+(tl-tNow)*(r+1)/runs;
if(r>0) Z03(Z04);anneal(a,b,HF*cT0,HF*cT1);}} else {db_ t0m=HF*cT0,t1m=HF*cT1m;if(useDual&&usePen&&preAP){db_ gs=0;ZI x,y;
for(x=0;x<N;x++){HG m=0;for(y=0;y<N;y++) if(HS(canF[x],y)&&(W[x*SZ+y]>>12)>m) m=W[x*SZ+y]>>12;gs+=(db_)m;}buildPen();muD=kapP*gMu;
assignDuals(1.0/((db_)Qsum+gEst*gs+1e-9));if(rcG<0){ZS db_ bo[SZ],bi[SZ];db_ lam=1.0/((db_)Qsum+gEst*gs+1e-9),vLo=1e300,vHi=-1e300,so=0,qo=0,si=0,qi=0,d;
for(x=0;x<N;x++){bo[x]=-1e300;bi[x]=-1e300;}for(x=0;x<N;x++) for(y=0;y<N;y++) if(x!=y){db_ v=Ha(W[x*SZ+y],lam);if(v<vLo) vLo=v;if(v>vHi) vHi=v;if(v>bo[x]) bo[x]=v;
if(v>bi[y]) bi[y]=v;}for(x=0;x<N;x++){so+=bo[x];qo+=bo[x]*bo[x];si+=bi[x];qi+=bi[x]*bi[x];}qo=qo/N-so*so/N/N;qi=qi/N-si*si/N/N;
d=sqrt(qo>qi?(qo>0?qo:0):(qi>0?qi:0))/(vHi-vLo+1e-300);rcG=d>rcThr;}}tNow=Z06();if(fracP>0) anneal(tNow,tNow+(tl-tNow)*fracP,HF*cT0,HF*cT1);if(fracP>0){ZI k,calls=0;
for(k=0;k<NBIN;k++) calls+=aN[k];if(calls>=minCalls){db_ lr=log(cT1/cT0);fitAcc();t1m=HF*cT0*exp(lr*progAt(aEnd));if(t1m<HF*cT1) t1m=HF*cT1;
if(t1m>HF*t1Max) t1m=HF*t1Max;t0m=HF*cT0*exp(lr*progAt(aStart));if(t0m<HF*t0Min) t0m=HF*t0Min;if(t0m<2.0*t1m) t0m=2.0*t1m;}}Z03(Z04);if(useDual&&usePen){
if(!preAP) buildPen();priceLocations(0.8);muD=kapP*gMu;assignDuals(1.0/((db_)(Qsum+gRef)+1e-9));}{db_ ta,tq;Z03(safe);ta=Z06();tq=tl-(tl-ta)*(qFr+(bsOn?bsFrac:0.0));
He=1;anneal(ta,tq,t0m,t1m);He=2;Z03(Z04);if(bsOn){bsPolish(tq+(tl-ta)*bsFrac);Z03(Z04);anneal(Z06(),tl-bsRes*tl,t1m,t1m*qRat);Z03(Z04);
bsPolish(tl);} else
anneal(Z06(),tl,t1m,t1m*qRat);}}}if(haveSafe&&haveBest&&N>=40){Z09 db_ end=tl+0.08;Z03(Z04);db_ now=Z06();
if(now<tl-0.10) anneal(now,tl,HF*0.04,HF*0.004);Z03(Z04);HN=invB;combineOrders(end);for(ZI pass=0;Z06()<end;pass++){ZI n=14+3*(pass%5);Z03(Z04);
ZI HK=1+HM((HG)rng(),N-n+1);db_ slice=Z06()+0.001;Hw(HK,n,slice<end?slice:end);}}if(haveBest&&haveSafe&&N>10){db_ end=tl+0.112;if(N<=BN){
Z03(Z04);Hw(1,N,end);} else groupSearch(end);}if(haveSafe&&haveBest&&samples&&N>=40)
refineDisagreements(tl+.122);if(haveBest&&verify(Z04)) printOrder(Z04);else if(haveSafe) printOrder(safe);else printOrder(haveBest?Z04:HK);ZR 0;}
