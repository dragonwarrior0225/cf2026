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
typedef long long ll;typedef unsigned long long ull;typedef unsigned ZI u32;
#define CLEAR(array) memset((array),0,sizeof(array))
#define SZ 512
#define MAXM 5008
#define KG 16
#define KL 4
#define KC (KG+KL)
ZS ZI reciprocal;ZS ZI kG=8,kL=KL;
#define TIME_LIMIT 4.82
#define WALL_EXTRA 2.68
ZS ZI N,M;ZS ll L0,Bud,Qsum;ZS ZI OO[SZ],PI[SZ],PO[SZ];ZS u32 W[SZ*SZ];ZS ZI lo[SZ],hi[SZ];ZS ZI lo0[SZ],hi0[SZ];ZS ZI eu[MAXM],ev[MAXM];
ZS ZI sStart[SZ+1],sAdj[MAXM],pStart[SZ+1],pAdj[MAXM];ZS ull reach[SZ][8],ancs[SZ][8];ZS ull canF[SZ][8];ZS ZI topo[SZ];ZS clock_t clk0;
#ifdef _WIN64
typedef struct {unsigned long lo,hi;} WinFt;
extern void *winProc(void) __asm__("GetCurrentProcess");
extern ZI winTimes(void *, WinFt *, WinFt *, WinFt *, WinFt *) __asm__("GetProcessTimes");
#endif
ZS db_ elapsed(void){db_ w;w=(db_)(clock()-clk0)/CLOCKS_PER_SEC;
#ifdef _WIN64
{WinFt a,b,k,u;if(winTimes(winProc(),&a,&b,&k,&u)){db_ c=(((db_)k.hi+(db_)u.hi)*4294967296.0+(db_)k.lo+(db_)u.lo)*1e-7;ZR c>w-WALL_EXTRA?c:w-WALL_EXTRA;}}
#endif
ZR w;}ZS ull rngS=0x9E3779B97F4A7C15ULL;ZS inline ull rng(void){rngS ^= rngS>>12;rngS ^= rngS<<25;rngS ^= rngS>>27;ZR rngS*0x2545F4914F6CDD1DULL;}
ZS inline ZI rnd32(u32 r,ZI n){ZR (ZI)(((ull)r*(ull)(u32)n)>>32);}ZS ZI popc(ull x){ZI c=0;while(x){x&=x-1;c++;} ZR c;}
ZS inline ZI getBit(const ull *b,ZI i){ZR (ZI)((b[i>>6]>>(i & 63)) & 1ULL);}ZS inline void setBit(ull *b,ZI i){b[i>>6]|=1ULL<<(i & 63);}ZS char *inBuf;
ZS size_t inLen,inPos;ZS void readAll(void){size_t cap=(size_t)1<<22,n=0;inBuf=(char *)malloc(cap+1);for(;;){size_t got=fread(inBuf+n,1,cap-n,stdin);n+=got;if(n<cap) break;
cap <<= 1;inBuf=(char *)realloc(inBuf,cap+1);}inBuf[n]=0;inLen=n;inPos=0;}
ZS inline void skipWs(void) { while (inPos < inLen && (unsigned char)inBuf[inPos] <= ' ') inPos++; }
ZS ll readInt(void){ll v=0;skipWs();
	while (inPos < inLen && inBuf[inPos] >= '0' && inBuf[inPos] <= '9') v = v * 10 + (inBuf[inPos++] - '0');
ZR v;}ZS ZI readMilli(void){ZI v=0;skipWs();
	while (inPos < inLen && inBuf[inPos] >= '0' && inBuf[inPos] <= '9') v = v * 10 + (inBuf[inPos++] - '0');
v*=1000;
	if (inPos < inLen && inBuf[inPos] == '.') {
ZI mul=100;inPos++;
	while (inPos < inLen && inBuf[inPos] >= '0' && inBuf[inPos] <= '9') {
	v += (inBuf[inPos++] - '0') * mul;
mul/=10;}}ZR v;}ZS void readInput(void){ZI i,j;readAll();N=(ZI)readInt();L0=readInt();Bud=readInt();Qsum=0;for(i=0;i<N;i++){Qsum+=readMilli();
OO[i]=(ZI)readInt();PI[i]=(ZI)readInt();PO[i]=(ZI)readInt();}for(i=0;i<N;i++) for(j=0;j<N;j++) W[i*SZ+j]=(u32)readMilli()<<12;
for(i=0;i<N;i++) for(j=0;j<N;j++) W[i*SZ+j]|=(u32)readMilli();M=(ZI)readInt();if(M>MAXM-8) M=MAXM-8;for(i=0;i<M;i++){eu[i]=(ZI)readInt()-1;ev[i]=(ZI)readInt()-1;}
for(i=0;i<N;i++){lo0[i]=(ZI)readInt();hi0[i]=(ZI)readInt();}free(inBuf);}ZS void preprocess(void){
ZS ZI rs[SZ+1],ra[MAXM],fillp[SZ+1],indeg[SZ],queue[SZ],inTopo[SZ],ku[MAXM],kv[MAXM];ZI i,t,w,qh=0,qt=0,m2=0;for(i=0;i<M;i++) rs[eu[i]+1]++;for(i=0;i<N;i++) rs[i+1]+=rs[i];
memcpy(fillp,rs,sizeof(rs));for(i=0;i<M;i++) ra[fillp[eu[i]]++]=ev[i];for(i=0;i<M;i++) indeg[ev[i]]++;for(i=0;i<N;i++) if(!indeg[i]) queue[qt++]=i;while(qh<qt){ZI u=queue[qh++];
inTopo[u]=1;for(t=rs[u];t<rs[u+1];t++) if(--indeg[ra[t]]==0) queue[qt++]=ra[t];}for(i=0;i<N;i++) if(!inTopo[i]) queue[qt++]=i;memcpy(topo,queue,sizeof(ZI)*(size_t)N);
for(t=N-1;t>=0;t--){ZI u=topo[t],e;for(e=rs[u];e<rs[u+1];e++){ZI v=ra[e];for(w=0;w<8;w++) reach[u][w]|=reach[v][w];setBit(reach[u],v);}}
for(i=0;i<N;i++){ZI v;for(v=0;v<N;v++) if(getBit(reach[i],v)) setBit(ancs[v],i);}for(i=0;i<N;i++){ull un[8];ZI e;CLEAR(un);
for(e=rs[i];e<rs[i+1];e++) for(w=0;w<8;w++) un[w]|=reach[ra[e]][w];for(e=rs[i];e<rs[i+1];e++) if(!getBit(un,ra[e])){ku[m2]=i;kv[m2]=ra[e];m2++;}}CLEAR(sStart);CLEAR(pStart);
for(i=0;i<m2;i++){sStart[ku[i]+1]++;pStart[kv[i]+1]++;}for(i=0;i<N;i++){sStart[i+1]+=sStart[i];pStart[i+1]+=pStart[i];}memcpy(fillp,sStart,sizeof(sStart));
for(i=0;i<m2;i++) sAdj[fillp[ku[i]]++]=kv[i];memcpy(fillp,pStart,sizeof(pStart));for(i=0;i<m2;i++) pAdj[fillp[kv[i]]++]=ku[i];for(i=0;i<N;i++){ZI na=0,nd=0;
for(w=0;w<8;w++){na+=popc(ancs[i][w]);nd+=popc(reach[i][w]);}lo[i]=lo0[i]>na+1?lo0[i]:na+1;hi[i]=hi0[i]<N-nd?hi0[i]:N-nd;}for(t=0;t<N;t++){ZI u=topo[t],e;
for(e=sStart[u];e<sStart[u+1];e++) if(lo[sAdj[e]]<lo[u]+1) lo[sAdj[e]]=lo[u]+1;}for(t=N-1;t>=0;t--){ZI u=topo[t],e;
for(e=sStart[u];e<sStart[u+1];e++) if(hi[u]>hi[sAdj[e]]-1) hi[u]=hi[sAdj[e]]-1;}for(i=0;i<N;i++){ZI y;for(y=0;y<N;y++){ZI a,b,ok=1;if(y==i||getBit(reach[y],i)) continue;
for(w=0;w<8&&ok;w++) if(reach[i][w] & ancs[y][w]) ok=0;if(!ok) continue;a=lo[i]>lo[y]-1?lo[i]:lo[y]-1;b=hi[i]<hi[y]-1?hi[i]:hi[y]-1;if(a<=b) setBit(canF[i],y);}}}
ZS ZI ZQ[SZ+2];ZS ZI pos[SZ+1];ZS db_ ZO[SZ+2],ZP[SZ+2];ZS db_ dOO[SZ+1],dPI[SZ+1];ZS ZI slL[SZ+2],slR[SZ+2];ZS float LW[SZ*SZ],LWT[SZ*SZ];
ZS float ewf[SZ+2];ZS ZI lwKind=-1;ZS ll curG,curE,curCost,gRef;ZS db_ curF,invB,invBe,slack,curT;ZS db_ gMu=1.0;ZS db_ muRate=0.03,muMax=200.0;
ZS ZI nUp,nBlk;ZS ZI costMode;ZS ZI bestPerm[SZ+2];ZS db_ bestF;ZS ZI haveBest;ZS ZI tmpBuf[SZ+2];ZS float tmpF[SZ+2];
#define LOGN 4096
ZS db_ logTab[LOGN];ZS ZI candS[SZ+1][KC],candP[SZ+1][KC],nCandS[SZ+1],nCandP[SZ+1];ZS float candSW[SZ+1][KC],candPW[SZ+1][KC];
ZS void fullEval(const ZI *p,ll *G,ll *E,ll *C){ll g=0,e=0,c=0,tok=L0;ZI k;for(k=1;k<=N;k++){ZI x=p[k];c+=(ll)PI[x]*tok+(ll)PO[x]*OO[x];tok+=OO[x];
if(k>1){u32 w=W[p[k-1]*SZ+x];g+=(ll)(w>>12);e+=(ll)(w & 4095);}}*G=g;*E=e;*C=c;}ZS db_ objective(ll G,ll E,ll C){
ZR log((db_)(Qsum+G)+1e-9)-(db_)C*invB-2e-6*(db_)E;}ZS inline db_ arcValue(u32 weight,db_ scale){ZR (weight>>12)*scale-2e-6*(weight&4095);}
ZS void fillLW(void){ZI x,y,p;if(costMode){if(lwKind!=0){CLEAR(LW);CLEAR(LWT);lwKind=0;}for(p=0;p<=N;p++) ewf[p]=0;ZR;}{db_ lam=1.0/((db_)(Qsum+curG)+1e-9);
gRef=curG;lwKind=1;for(x=0;x<N;x++){const u32 *w=W+x*SZ;float *o=LW+x*SZ;for(y=0;y<N;y++) o[y]=(float)(arcValue(w[y],lam));}for(x=0;x<N;x+=16) for(y=0;y<N;y+=16){
ZI x1=x+16<N?x+16:N,y1=y+16<N?y+16:N,u,v;for(u=x;u<x1;u++) for(v=y;v<y1;v++) LWT[v*SZ+u]=LW[u*SZ+v];}}for(p=0;p<=N;p++) ewf[p]=LW[ZQ[p]*SZ+ZQ[p+1]];}
ZS inline ZI lwStale(void){db_ d=(db_)(curG-gRef);if(d<0) d=-d;ZR d>0.01*((db_)(Qsum+gRef)+1.0);}ZS void refreshF(void){
curF=costMode?-(db_)curCost*invB:objective(curG,curE,curCost);slack=costMode?1e300:(db_)(Bud-curCost);}ZS void precPlaces(void);ZS void bkFix(ZI a,ZI b);
ZS void setState(const ZI *ord){ZI p;ZQ[0]=N;ZQ[N+1]=N;ZO[0]=0;ZP[0]=0;for(p=1;p<=N;p++){ZI x=ord[p];ZQ[p]=x;pos[x]=p;
ZO[p]=ZO[p-1]+OO[x];ZP[p]=ZP[p-1]+PI[x];slL[p]=p-lo0[x];slR[p]=hi0[x]-p;}fullEval(ZQ,&curG,&curE,&curCost);if(costMode||lwKind!=1||lwStale()) fillLW();
else for(p=0;p<=N;p++) ewf[p]=LW[ZQ[p]*SZ+ZQ[p+1]];invBe=invB*gMu;refreshF();precPlaces();bkFix(1,N);}ZS void copyOrder(ZI *to,const ZI *from){
memcpy(to,from,(N+2)*sizeof(*to));}ZS inline void noteBest(void){if(slack<0) ZR;if(!haveBest||curF>bestF){haveBest=1;bestF=curF;copyOrder(bestPerm,ZQ);}}
ZS ZI hasPrec,hasWin,hasCons;ZS ZI fsAg[SZ+1],lpAg[SZ+1];ZS void precRefS(ZI u){ZI e,f=N+1,a=N;
for(e=sStart[u];e<sStart[u+1];e++){ZI s=sAdj[e],q=pos[s];if(q<f){f=q;a=s;}}fsAg[u]=a;}ZS void precRefP(ZI w){ZI e,l=0,a=N+1;
for(e=pStart[w];e<pStart[w+1];e++){ZI s=pAdj[e],q=pos[s];if(q>l){l=q;a=s;}}lpAg[w]=a;}ZS void precPlaces(void){ZI x;pos[N]=N+1;pos[N+1]=0;
for(x=0;x<N;x++){precRefS(x);precRefP(x);}}ZS inline void precMovedL(ZI v){ZI t=pos[v],e;for(e=pStart[v];e<pStart[v+1];e++){ZI u=pAdj[e];if(t<pos[fsAg[u]]) fsAg[u]=v;}
for(e=sStart[v];e<sStart[v+1];e++){ZI w=sAdj[e];if(lpAg[w]==v) precRefP(w);}}ZS inline void precMovedR(ZI v){ZI t=pos[v],e;
for(e=sStart[v];e<sStart[v+1];e++){ZI w=sAdj[e];if(t>pos[lpAg[w]]) lpAg[w]=v;}for(e=pStart[v];e<pStart[v+1];e++){ZI u=pAdj[e];if(fsAg[u]==v) precRefS(u);}}
ZS ZI validExchange(ZI i,ZI j,ZI k){ZI lenL=j-i+1,lenR=k-j,p,e;if(hasWin){for(p=i;p<=j;p++) if(slR[p]<lenR) ZR 0;for(p=j+1;p<=k;p++) if(slL[p]<lenL) ZR 0;}
if(!hasPrec) ZR 1;if(lenL<=lenR){for(p=i;p<=j;p++){ZI u=ZQ[p],f=pos[fsAg[u]];if(f>k) continue;if(f>j) ZR 0;
for(e=sStart[u];e<sStart[u+1];e++){ZI q=pos[sAdj[e]];if(q>j&&q<=k) ZR 0;}}} else {for(p=j+1;p<=k;p++){ZI v=ZQ[p],l=pos[lpAg[v]];if(l<i) continue;if(l<=j) ZR 0;
for(e=pStart[v];e<pStart[v+1];e++){ZI q=pos[pAdj[e]];if(q>=i&&q<=j) ZR 0;}}}ZR 1;}ZS void applyExchange(ZI i,ZI j,ZI k){ZI lenL=j-i+1,lenR=k-j,p;if(lenL<=lenR){
memcpy(tmpBuf,ZQ+i,sizeof(ZI)*(size_t)lenL);memmove(ZQ+i,ZQ+j+1,sizeof(ZI)*(size_t)lenR);memcpy(ZQ+i+lenR,tmpBuf,sizeof(ZI)*(size_t)lenL);} else {
memcpy(tmpBuf,ZQ+j+1,sizeof(ZI)*(size_t)lenR);memmove(ZQ+i+lenR,ZQ+i,sizeof(ZI)*(size_t)lenL);memcpy(ZQ+i,tmpBuf,sizeof(ZI)*(size_t)lenR);}for(p=i;p<=k;p++){
ZI x=ZQ[p];pos[x]=p;ZO[p]=ZO[p-1]+dOO[x];ZP[p]=ZP[p-1]+dPI[x];slL[p]=p-lo0[x];slR[p]=hi0[x]-p;}if(hasWin) bkFix(i,k);if(hasPrec){ZI m=i+lenR;
if(lenR<=lenL){for(p=i;p<m;p++) precMovedL(ZQ[p]);}else {for(p=m;p<=k;p++) precMovedR(ZQ[p]);}}}ZS void doExchange(ZI i,ZI j,ZI k,db_ dC){
ZI a=ZQ[i-1],b=ZQ[i],c=ZQ[j],d=ZQ[j+1],e=ZQ[k],f=ZQ[k+1];ZI lenL=j-i+1,lenR=k-j;u32 wo=W[a*SZ+b]+W[c*SZ+d]+W[e*SZ+f],wn=W[a*SZ+d]+W[e*SZ+b]+W[c*SZ+f];
if(lenL>1) memcpy(tmpF,ewf+i,sizeof(float)*(size_t)(lenL-1));if(lenR>1) memmove(ewf+i,ewf+j+1,sizeof(float)*(size_t)(lenR-1));
if(lenL>1) memcpy(ewf+i+lenR,tmpF,sizeof(float)*(size_t)(lenL-1));ewf[i-1]=LW[a*SZ+d];ewf[i+lenR-1]=LW[e*SZ+b];ewf[k]=LW[c*SZ+f];applyExchange(i,j,k);
curG+=(ll)(wn>>12)-(ll)(wo>>12);curE+=(ll)(wn & 4095)-(ll)(wo & 4095);curCost+=(ll)dC;refreshF();noteBest();}ZS inline ZI acceptDelta(db_ d){if(d>=0) ZR 1;
ZR d>curT*logTab[rng()>>52];}ZS ZI tryExchange(ZI i,ZI j,ZI k){db_ OL=ZO[j]-ZO[i-1],PL=ZP[j]-ZP[i-1],OR_=ZO[k]-ZO[j],PR=ZP[k]-ZP[j];
db_ dC=OR_*PL-OL*PR,d;if(dC>0){nUp++;if(dC>slack){nBlk++;ZR 0;}}d=(db_)LW[ZQ[i-1]*SZ+ZQ[j+1]]+(db_)LW[ZQ[k]*SZ+ZQ[i]]+(db_)LW[ZQ[j]*SZ+ZQ[k+1]]
- (db_)ewf[i-1]-(db_)ewf[j]-(db_)ewf[k]-dC*invBe;if(!acceptDelta(d)) ZR 0;if(!validExchange(i,j,k)) ZR 0;doExchange(i,j,k,dC);ZR 1;}
ZS void swapLight(ZI a,ZI b,db_ dC){ZI x=ZQ[a],y=ZQ[b],A=ZQ[a-1],Cn=ZQ[a+1],Dp=ZQ[b-1],Fn=ZQ[b+1],p;u32 wo=W[A*SZ+x]+W[x*SZ+Cn]+W[Dp*SZ+y]+W[y*SZ+Fn];
u32 wn=W[A*SZ+y]+W[y*SZ+Cn]+W[Dp*SZ+x]+W[x*SZ+Fn];db_ dO=dOO[y]-dOO[x],dP=dPI[y]-dPI[x];ZQ[a]=y;ZQ[b]=x;pos[y]=a;pos[x]=b;if(hasPrec){precMovedL(y);precMovedR(x);}
ewf[a-1]=LW[A*SZ+y];ewf[a]=LW[y*SZ+Cn];ewf[b-1]=LW[Dp*SZ+x];ewf[b]=LW[x*SZ+Fn];for(p=a;p<b;p++){ZO[p]+=dO;ZP[p]+=dP;}
slL[a]=a-lo0[y];slR[a]=hi0[y]-a;slL[b]=b-lo0[x];slR[b]=hi0[x]-b;if(hasWin){bkFix(a,a);bkFix(b,b);}
curG+=(ll)(wn>>12)-(ll)(wo>>12);curE+=(ll)(wn & 4095)-(ll)(wo & 4095);curCost+=(ll)dC;slack-=dC;}ZS void doSwap(ZI a,ZI b,db_ dC){swapLight(a,b,dC);refreshF();noteBest();}
ZS ZI trySwap(ZI a,ZI b){ZI x,y,dist;db_ sOM,sPM,dC,d;if(a>b){ZI t=a;a=b;b=t;}if(a==b) ZR 0;if(b==a+1) ZR tryExchange(a,a,b);x=ZQ[a];y=ZQ[b];dist=b-a;
if(slR[a]<dist||slL[b]<dist) ZR 0;if(hasPrec&&(pos[fsAg[x]]<=b||pos[lpAg[y]]>=a)) ZR 0;sOM=ZO[b-1]-ZO[a];sPM=ZP[b-1]-ZP[a];
dC=(dPI[x]-dPI[y])*sOM+(dOO[y]-dOO[x])*sPM+dOO[y]*dPI[x]-dOO[x]*dPI[y];if(dC>0){nUp++;if(dC>slack){nBlk++;ZR 0;}}
d=(db_)LW[ZQ[a-1]*SZ+y]+(db_)LW[y*SZ+ZQ[a+1]]+(db_)LW[ZQ[b-1]*SZ+x]+(db_)LW[x*SZ+ZQ[b+1]]
- (db_)ewf[a-1]-(db_)ewf[a]-(db_)ewf[b-1]-(db_)ewf[b]-dC*invBe;if(!acceptDelta(d)) ZR 0;doSwap(a,b,dC);ZR 1;}
#define LIM_ADD(n)
ZS ZI bkR[SZ/16+2],bkL[SZ/16+2];ZS ZI winLong=48;ZS db_ limG=1.5;ZS void bkFix(ZI a,ZI b){ZI t,u;for(t=a>>4;t<=b>>4;t++){
ZI u0=t<<4,u1=u0+15,mr=1<<30,ml=1<<30;if(u0<1) u0=1;if(u1>N) u1=N;for(u=u0;u<=u1;u++){if(slR[u]<mr) mr=slR[u];if(slL[u]<ml) ml=slL[u];}bkR[t]=mr;bkL[t]=ml;}}
ZS ZI minOver(const ZI *v,const ZI *bk,ZI a,ZI b){ZI m=1<<30,t;if(b-a<24){for(t=a;t<=b;t++) if(v[t]<m) m=v[t];LIM_ADD((b-a+2)>>1);ZR m;}{ZI ba=(a+15)>>4,bb=(b+1)>>4;
for(t=a;t<(ba<<4);t++) if(v[t]<m) m=v[t];for(t=ba;t<bb;t++) if(bk[t]<m) m=bk[t];for(t=bb<<4;t<=b;t++) if(v[t]<m) m=v[t];LIM_ADD(8+((bb-ba)>>1));}ZR m;}
ZS ZI rP,rQ,rL,aV,aStop,cV,cStop,aCap,cCap,capKnown,rOut,rSteps,rCnt;ZS db_ limC=0;ZS ZI limM(ZI p,ZI q,ZI *kHiOut,ZI *iLoOut){ZI L=q-1-p,kHi=N,iLo=1,t,e;
if(hasWin){if(slL[q]<L) kHi=q-1;if(slR[p]<L) iLo=p+1;}if(hasPrec){if(pos[lpAg[ZQ[q]]]>p) kHi=q-1;if(pos[fsAg[ZQ[p]]]<q) iLo=p+1;}if(kHi<q&&iLo>p) ZR 0;for(t=p+1;t<q;t++){
if(hasWin){if(q-1+slR[t]<kHi) kHi=q-1+slR[t];if(p+1-slL[t]>iLo) iLo=p+1-slL[t];}if(hasPrec){ZI u=ZQ[t],f=pos[fsAg[u]],l=pos[lpAg[u]];if(f<=kHi){
if(f<q){f=N+1;for(e=sStart[u];e<sStart[u+1];e++){ZI z=pos[sAdj[e]];if(z>=q&&z<f) f=z;}}if(f-1<kHi) kHi=f-1;}if(l>=iLo){
if(l>p){l=0;for(e=pStart[u];e<pStart[u+1];e++){ZI z=pos[pAdj[e]];if(z<=p&&z>l) l=z;}}if(l+1>iLo) iLo=l+1;}}if(kHi<q&&iLo>p){LIM_ADD(t-p);ZR 0;}}LIM_ADD(L);if(hasWin){
for(t=q;t<=kHi&&slL[t]>=L;t++){}LIM_ADD(t-q);kHi=t-1;for(t=p;t>=iLo&&slR[t]>=L;t--){}LIM_ADD(p-t);iLo=t+1;if(kHi<q&&iLo>p) ZR 0;}*kHiOut=kHi;*iLoOut=iLo;ZR 1;}
ZS void rowCaps(void){aCap=rQ-1+minOver(slR,bkR,rP+1,rQ-1);cCap=rP+1-minOver(slL,bkL,rP+1,rQ-1);capKnown=1;}ZS inline ZI okA(ZI k){while(aV<k){ZI t=aV+1;
if(aStop) ZR 0;LIM_ADD(1);rSteps++;if(hasWin&&slL[t]<rL){aStop=1;ZR 0;}if(hasPrec){ZI w=ZQ[t],l=pos[lpAg[w]],e;if(l>rP){if(l<rQ){aStop=1;ZR 0;}
for(e=pStart[w];e<pStart[w+1];e++){ZI z=pos[pAdj[e]];if(z>rP&&z<rQ){aStop=1;ZR 0;}}}}aV=t;}if(hasWin){if(!capKnown) rowCaps();if(k>aCap) ZR 0;}ZR 1;}
ZS inline ZI okC(ZI i){while(cV>i){ZI t=cV-1;if(cStop) ZR 0;LIM_ADD(1);rSteps++;if(hasWin&&slR[t]<rL){cStop=1;ZR 0;}if(hasPrec){ZI v=ZQ[t],f=pos[fsAg[v]],e;
if(f<rQ){if(f>rP){cStop=1;ZR 0;}for(e=sStart[v];e<sStart[v+1];e++){ZI z=pos[sAdj[e]];if(z>rP&&z<rQ){cStop=1;ZR 0;}}}}cV=t;}
if(hasWin){if(!capKnown) rowCaps();if(i<cCap) ZR 0;}ZR 1;}ZS ZI bP,bQ,bLo,bHi,bA,bB,wA,wB;ZS ZI bMaxS[SZ+2],bMinP[SZ+2],bMinR[SZ+2],bMinL[SZ+2];
ZS ZI limB(ZI p,ZI q){ZI jLo=q,jHi=p-1,e;bP=p;bQ=q;if(hasWin){if(p-slR[q]>jLo) jLo=p-slR[q];if(q-1+slL[p]<jHi) jHi=q-1+slL[p];}if(hasPrec){ZI y=ZQ[q],x=ZQ[p];
if(pos[fsAg[y]]<=p){ZI l=0;for(e=sStart[y];e<sStart[y+1];e++){ZI z=pos[sAdj[e]];if(z<=p&&z>l) l=z;} if(l>jLo) jLo=l;}
if(pos[lpAg[x]]>=q){ZI f=N+1;for(e=pStart[x];e<pStart[x+1];e++){ZI z=pos[pAdj[e]];if(z>=q&&z<f) f=z;} if(f-1<jHi) jHi=f-1;}}if(jLo>jHi) ZR 0;
bLo=jLo;bHi=jHi;bA=q-1;bB=p+1;wA=q-1;wB=p+1;bMaxS[q-1]=0;bMinP[p+1]=1<<30;bMinR[q-1]=1<<30;bMinL[p+1]=1<<30;ZR 1;}ZS inline ZI okB(ZI j){ZI e;if(j<bLo||j>bHi) ZR 0;
if(hasPrec){if(bA<j&&bB>j+1){if(bMaxS[bA]>j||bMinP[bB]<=j) ZR 0;if(j-bA<=bB-j-1){while(bA<j){ZI t=++bA,z=bMaxS[t-1],u=ZQ[t];
if(pos[fsAg[u]]<=bP) for(e=sStart[u];e<sStart[u+1];e++){ZI w=pos[sAdj[e]];if(w<=bP&&w>z) z=w;}bMaxS[t]=z;LIM_ADD(1);if(z>j) ZR 0;}} else {while(bB>j+1){
ZI t=--bB,m=bMinP[t+1],v=ZQ[t];if(pos[lpAg[v]]>=bQ) for(e=pStart[v];e<pStart[v+1];e++){ZI w=pos[pAdj[e]];if(w>=bQ&&w<m) m=w;}bMinP[t]=m;LIM_ADD(1);if(m<=j) ZR 0;}}}
if(bA>=j){if(bMaxS[j]>j) ZR 0;}else if(bMinP[j+1]<=j) ZR 0;}if(hasWin){if(bP-bQ>=winLong) ZR minOver(slR,bkR,bQ,j)>=bP-j&&minOver(slL,bkL,j+1,bP)>=j-bQ+1;
if(bMinR[wA<j?wA:j]<bP-j||bMinL[wB>j+1?wB:j+1]<j-bQ+1) ZR 0;while(wA<j){ZI t=++wA,m=bMinR[t-1];if(slR[t]<m) m=slR[t];bMinR[t]=m;LIM_ADD(1);if(m<bP-j) ZR 0;}
while(wB>j+1){ZI t=--wB,m=bMinL[t+1];if(slL[t]<m) m=slL[t];bMinL[t]=m;LIM_ADD(1);if(m<j-bQ+1) ZR 0;}}ZR 1;}
#define MAXC (2*KC+16)
ZS ZI cI[MAXC],cJ[MAXC],cK[MAXC],cM[MAXC];ZS db_ cD[MAXC],cC[MAXC],cWt[MAXC];ZS float cE1[MAXC],cE2[MAXC],cE3[MAXC];ZS ZI stampA[SZ+2],stampB[SZ+2],stampCur;
#define PUT_S(aa,bb){ ZI a_=(aa),b_=(bb),u_=ZQ[a_],v_=ZQ[b_],dist=b_-a_;\
if((!hasWin||(slR[a_]>=dist&&slL[b_]>=dist))&&(!hasPrec||(pos[fsAg[u_]]>b_&&pos[lpAg[v_]]<a_))){ \
db_ dC=(dPI[u_]-dPI[v_])*(ZO[b_-1]-ZO[a_])+(dOO[v_]-dOO[u_])*(ZP[b_-1]-ZP[a_])+dOO[v_]*dPI[u_]-dOO[u_]*dPI[v_];\
cI[n]=a_;cJ[n]=-1;cK[n]=b_;cC[n]=dC;\
cD[n]=(db_)LW[ZQ[a_-1]*SZ+v_]+(db_)LW[v_*SZ+ZQ[a_+1]]+(db_)LW[ZQ[b_-1]*SZ+u_]+(db_)LW[u_*SZ+ZQ[b_+1]] \
- (db_)ewf[a_-1]-(db_)ewf[a_]-(db_)ewf[b_-1]-(db_)ewf[b_]-dC*invBe;n++;} }
#define bswN 4
#define pcS 1
#define bswGate 0.1
ZS ZI bswOn;ZS ZI putBsw(ZI n,ZI i1,ZI i2,ZI a){ZI j1=i1+a-1,j2=i2+a-1,d=i2-i1,t,e;db_ OC,PC,OA,PA,OM,PM,dC;if(i1<1||j2>N||i2<j1+2||n>=MAXC) ZR n;
for(t=0;t<a;t++){ZI u=ZQ[i1+t],v=ZQ[i2+t];if(slR[i1+t]<d||slL[i2+t]<d) ZR n;if(hasPrec){
if(pos[fsAg[u]]<=j2) for(e=sStart[u];e<sStart[u+1];e++){ZI z=pos[sAdj[e]];if(z>j1&&z<=j2) ZR n;}
if(pos[lpAg[v]]>=i1) for(e=pStart[v];e<pStart[v+1];e++){ZI z=pos[pAdj[e]];if(z>=i1&&z<i2) ZR n;}}}
OC=ZO[j1]-ZO[i1-1];PC=ZP[j1]-ZP[i1-1];OA=ZO[j2]-ZO[i2-1];PA=ZP[j2]-ZP[i2-1];OM=ZO[i2-1]-ZO[j1];PM=ZP[i2-1]-ZP[j1];
dC=(PC-PA)*OM+(OA-OC)*PM+OA*PC-OC*PA;cI[n]=i1;cJ[n]=-4;cK[n]=i2;cM[n]=a;cC[n]=dC;
cD[n]=(db_)LW[ZQ[i1-1]*SZ+ZQ[i2]]+(db_)LW[ZQ[j2]*SZ+ZQ[j1+1]]+(db_)LW[ZQ[i2-1]*SZ+ZQ[i1]]+(db_)LW[ZQ[j1]*SZ+ZQ[j2+1]]
- (db_)ewf[i1-1]-(db_)ewf[j1]-(db_)ewf[i2-1]-(db_)ewf[j2]-dC*invBe;ZR n+1;}ZS ZI nGS[SZ+1],nGP[SZ+1];ZS ZI inG=4,inL=2;ZS ZI badW=24;
#define LSPLIT(n,ng){ a1=(n);b0=b1=0;if(swaps!=1){ ZI g_=(ng);if(g_>(n)) g_=(n);a1=inG<g_ ? inG : g_;b0=g_;b1=g_+inL<(n) ? g_+inL : (n);} }
#define LLOOP for(r=0;r<2;r++) for(t=r ? b0 : 0;t<(r ? b1 : a1);t++)
ZS inline ZI weakestEdge(const float *v,ZI a,ZI b,ZI reverse){const float *w=v+a;ZI n=b-a+1,i,k=-1;float mv=1e30f;
#ifdef __SSE2__
if(n>=8){__m128 m=_mm_loadu_ps(w);for(i=4;i+4<=n;i+=4) m=_mm_min_ps(m,_mm_loadu_ps(w+i));m=_mm_min_ps(m,_mm_loadu_ps(w+n-4));m=_mm_min_ps(m,_mm_shuffle_ps(m,m,0x4E));
m=_mm_min_ps(m,_mm_shuffle_ps(m,m,0x11));ZI step=reverse?-4:4;for(i=reverse?n-4:0;i>=0&&i+4<=n;i+=step){unsigned z=(unsigned)_mm_movemask_ps(_mm_cmpeq_ps(_mm_loadu_ps(w+i),m));
if(z) ZR a+i+(reverse?31-__builtin_clz(z):__builtin_ctz(z));}mv=_mm_cvtss_f32(m);for(i+=reverse?3:0;i>=0&&i<n;i+=reverse?-1:1)
if(w[i]==mv) ZR a+i;}
#endif
for(ZI h=0;h<n;h++){i=reverse?n-1-h:h;if(w[i]<mv){mv=w[i];k=a+i;}}ZR k;}ZS ZI rowEnum(ZI x,ZI y,db_ wxy,ZI swaps){ZI p=pos[x],q=pos[y],n=0,t,r,a1,b0,b1;
db_ base;if(q==p+1) ZR 0;stampCur++;if(q>p+1){ZI b=ZQ[p+1],c=ZQ[q-1],nb=nCandP[b],nc=nCandS[c];
db_ OM=ZO[q-1]-ZO[p],PM=ZP[q-1]-ZP[p],oq=ZO[q-1],pq=ZP[q-1],op=ZO[p],pp=ZP[p];const float *inB=LWT+b*SZ,*outC=LW+c*SZ,*wb=candPW[b],*wc=candSW[c];
const ZI *lb=candP[b],*lc=candS[c];if(hasCons){rP=p;rQ=q;rL=q-1-p;rSteps=0;rOut=limG*(db_)rL*(db_)rL>limC||(++rCnt & 31)==0;
if(rOut){aV=q-1;cV=p+1;aStop=0;cStop=0;capKnown=0;}else {ZI kHi=N,iLo=1;if(!limM(p,q,&kHi,&iLo)){nb=0;nc=0;kHi=q-1;iLo=p+1;}
aV=kHi;cV=iLo;aStop=1;cStop=1;capKnown=1;aCap=N+1;cCap=0;}}base=wxy-(db_)ewf[p]-(db_)ewf[q-1];
#define PUT_A(kk,win,wout){ ZI k_=(kk);if(stampA[k_]!=stampCur&&(!hasCons||okA(k_))){ db_ dC=(ZO[k_]-oq)*PM-OM*(ZP[k_]-pq);stampA[k_]=stampCur;\
{ float e2=(win),e3=(wout);cI[n]=p+1;cJ[n]=q-1;cK[n]=k_;cC[n]=dC;cE1[n]=(float)wxy;cE2[n]=e2;cE3[n]=e3;\
cD[n]=base+(db_)e2+(db_)e3-(db_)ewf[k_]-dC*invBe;n++;} } }
#define PUT_C(ii,win,wout){ ZI i_=(ii);if(stampB[i_]!=stampCur&&(!hasCons||okC(i_))){ db_ dC=OM*(pp-ZP[i_-1])-(op-ZO[i_-1])*PM;stampB[i_]=stampCur;\
{ float e1=(win),e2=(wout);cI[n]=i_;cJ[n]=p;cK[n]=q-1;cC[n]=dC;cE1[n]=e1;cE2[n]=e2;cE3[n]=(float)wxy;\
cD[n]=base+(db_)e1+(db_)e2-(db_)ewf[i_-1]-dC*invBe;n++;} } }
for(t=0;t<3&&q+t<=N;t++) PUT_A(q+t,inB[ZQ[q+t]],outC[ZQ[q+t+1]])
for(t=0;t<3&&p-t>=1;t++) PUT_C(p-t,inB[ZQ[p-t-1]],outC[ZQ[p-t]])
if(hasCons&&aStop&&cStop&&aV<q&&cV>p){nb=0;nc=0;}else if(badW>0){ZI kb,lim=q+badW;if(lim>N) lim=N;kb=weakestEdge(ewf,q+3,lim,0);if(kb>=0) PUT_A(kb,inB[ZQ[kb]],outC[ZQ[kb+1]])
lim=p-badW;if(lim<1) lim=1;kb=weakestEdge(ewf,lim-1,p-4,1)+1;if(kb>0) PUT_C(kb,inB[ZQ[kb-1]],outC[ZQ[kb]])}LSPLIT(nb,nGP[b])
LLOOP {ZI pe=pos[lb[t]];if(pe>=q) PUT_A(pe,wb[t],outC[ZQ[pe+1]])
else if(pe<p) PUT_C(pe+1,wb[t],outC[ZQ[pe+1]])}LSPLIT(nc,nGS[c])
LLOOP {ZI pg=pos[lc[t]];if(pg>q) PUT_A(pg-1,inB[ZQ[pg-1]],wc[t])
else if(pg<=p) PUT_C(pg,inB[ZQ[pg-1]],wc[t])}if(swaps&&q>=p+3){PUT_S(p+1,q) PUT_S(p,q-1)}if(swaps&&bswOn){ZI d=q-p-1,c1=slR[p+1]>=d&&slL[q]>=d,c2=slR[p]>=d&&slL[q-1]>=d;
if(c1 | c2) for(t=2;t<=bswN;t++){if(c1) n=putBsw(n,p+1,q,t);if(c2) n=putBsw(n,p-t+1,q-t,t);}}if(hasCons&&rOut) limC+=((db_)rSteps*(db_)rL-limC)*(1.0/64.0);} else {
ZI a=ZQ[q-1],f=ZQ[p+1],na=nCandS[a],nf=nCandP[f];const float *outA=LW+a*SZ,*inF=LWT+f*SZ,*wa=candSW[a],*wf=candPW[f];const ZI *la=candS[a],*lf=candP[f];
db_ oq=ZO[q-1],pq=ZP[q-1],op=ZO[p],pp=ZP[p];if(hasCons&&!limB(p,q)){na=0;nf=0;bLo=1;bHi=0;}base=wxy-(db_)ewf[q-1]-(db_)ewf[p];
#define PUT_B(jj,wout,win){ ZI j_=(jj);if(stampA[j_]!=stampCur&&(!hasCons||okB(j_))){ db_ dC=(op-ZO[j_])*(ZP[j_]-pq)-(ZO[j_]-oq)*(pp-ZP[j_]);stampA[j_]=stampCur;\
{ float e1=(wout),e3=(win);cI[n]=q;cJ[n]=j_;cK[n]=p;cC[n]=dC;cE1[n]=e1;cE2[n]=(float)wxy;cE3[n]=e3;\
cD[n]=base+(db_)e1+(db_)e3-(db_)ewf[j_]-dC*invBe;n++;} } }
if(!hasCons||bLo<=bHi){for(t=0;t<3;t++){if(q+t<=p-1) PUT_B(q+t,outA[ZQ[q+t+1]],inF[ZQ[q+t]])
if(p-1-t>=q) PUT_B(p-1-t,outA[ZQ[p-t]],inF[ZQ[p-1-t]])}if(badW>0&&p-q>7){ZI jb,lim=q+badW;if(lim>p-4) lim=p-4;jb=weakestEdge(ewf,q+3,lim,0);
if(jb>=0) PUT_B(jb,outA[ZQ[jb+1]],inF[ZQ[jb]])
lim=p-1-badW;if(lim<q+3) lim=q+3;jb=weakestEdge(ewf,lim,p-4,1);if(jb>=0) PUT_B(jb,outA[ZQ[jb+1]],inF[ZQ[jb]])}LSPLIT(na,nGS[a])
LLOOP {ZI j=pos[la[t]]-1;if(j>=q&&j<=p-1) PUT_B(j,wa[t],inF[ZQ[j]])}LSPLIT(nf,nGP[f])
LLOOP {ZI j=pos[lf[t]];if(j>=q&&j<=p-1) PUT_B(j,outA[ZQ[j+1]],wf[t])}}if(swaps&&p<N) PUT_S(q,p+1)
if(swaps&&q>1) PUT_S(q-1,p)
if(swaps&&bswOn){ZI d=p+1-q,c1=p<N&&slR[q]>=d&&slL[p+1]>=d,c2=q>1&&slR[q-1]>=d&&slL[p]>=d;
if(c1 | c2) for(t=2;t<=bswN;t++){if(c1&&q+t-1<p) n=putBsw(n,q,p+1,t);if(c2&&p-t+1>q) n=putBsw(n,q-t,p-t+1,t);}}}ZR n;}ZS db_ hu[SZ+2],hv[SZ+2],du[SZ+2],dv[SZ+2],lamD;
ZS ZI haveDual=0,useDual=1;ZS float penF[SZ*SZ];ZS db_ kapP=1.0,muD=1.0;ZS ZI usePen=1,pCon=1,preAP=1;ZS db_ gEst=0.93;
ZS ZI cmpSmith(const void *a,const void *b);ZS void buildPen(void){ZS ZI o[SZ];db_ *I=(db_ *)malloc(sizeof(db_)*N*N);ZI a,b,c;if(!I){usePen=0;ZR;}
for(a=0;a<N;a++) o[a]=a;qsort(o,(size_t)N,sizeof(ZI),cmpSmith);for(a=0;a<N;a++) for(c=0;c<N;c++){ZI u=o[a],z=o[c];
db_ d=(db_)OO[u]*(db_)PI[z]-(db_)OO[z]*(db_)PI[u];if(d<0) d=-d;if(pCon&&c!=a){ZI zFirst=getBit(ancs[u],z)||hi[z]<lo[u],zLast=getBit(reach[u],z)||lo[z]>hi[u];
if(c>a?zFirst:zLast) d=0;else if(c>a?zLast:zFirst) d=1e30;}I[a*N +c]=d;}for(a=0;a<N;a++){const db_ *Ia=I+a*N;penF[o[a]*SZ+o[a]]=0;for(b=a+1;b<N;b++){const db_ *Ib=I+b*N;
db_ sum=0;for(c=a+1;c<b;c++) sum+=Ia[c]<Ib[c]?Ia[c]:Ib[c];if(sum>1e30) sum=1e30;penF[o[a]*SZ+o[b]]=(float)(sum*invB);penF[o[b]*SZ+o[a]]=(float)((sum+Ia[b])*invB);}}free(I);}
#define CELLS 24
ZS float places[SZ][CELLS];ZS void priceLocations(db_ blend){ZI n=N<CELLS?N:CELLS;for(ZI i=1;i<=N;i++){ZI x=ZQ[i];float *row=places[x];db_ lowest=1e50;
for(ZI t=0;t<n;t++)row[t]=1e30f;ZI left=pos[lpAg[x]]+1,right=pos[fsAg[x]]-1;if(left<lo[x])left=lo[x];if(right>hi[x])right=hi[x];for(ZI k=1;k<=N;k++){db_ o,p;
if(k>=i){o=ZO[k]-ZO[i];p=ZP[k]-ZP[i];}else {o=ZO[k-1]-ZO[i-1];p=ZP[k-1]-ZP[i-1];}db_ value=(dPI[x]*o-dOO[x]*p)*invB;
ZI miss=k<left?left-k:k>right?k-right:0;if(miss){db_ dist=miss/(db_)N;value+=8*dist*dist/N+0.08/N;}ZI t=(k-1)*n/N;if(value<row[t])row[t]=(float)value;
if(value<lowest)lowest=value;}for(ZI t=0;t<n;t++)row[t]-=(float)lowest;}ZS float field[2][2][SZ][CELLS];for(ZI outgoing=0;outgoing<2;outgoing++)
memcpy(field[0][outgoing],places,sizeof(places));for(ZI step=1;step<=2;step++){for(ZI outgoing=0;outgoing<2;outgoing++){float (*previous)[CELLS]=field[(step-1) & 1][outgoing];
float (*next)[CELLS]=field[step & 1][outgoing];for(ZI x=0;x<N;x++){float *row=next[x];for(ZI t=0;t<n;t++) row[t]=1e25f;ZI count=outgoing?nCandS[x]:nCandP[x];
for(ZI i=0;i<count;i++){ZI y=outgoing?candS[x][i]:candP[x][i];ZI a=outgoing?x:y,b=outgoing?y:x;float loss=(float)(-arcValue(W[a*SZ+b],lamD)-du[a+1]-dv[b+1]);
for(ZI t=0;t<n;t++){float value=loss+previous[y][t]*gMu;if(value<row[t]) row[t]=value;}}float low=row[0];for(ZI t=1;t<n;t++) if(row[t]<low) low=row[t];for(ZI t=0;t<n;t++)
row[t]=places[x][t]+(float)(0.6/gMu)*(row[t]-low);}}}ZS db_ kernel[SZ][CELLS];db_ scaling[CELLS],mass[CELLS],bias[CELLS],thermal=0.1/N;for(ZI t=0;t<n;t++) scaling[t]=1;
for(ZI x=0;x<N;x++){db_ low=1e90;for(ZI t=0;t<n;t++){db_ v=field[0][0][x][t]+field[0][1][x][t]-places[x][t];kernel[x][t]=v;if(v<low) low=v;}for(ZI t=0;t<n;t++)
kernel[x][t]=exp(fmax(-45.,(low-kernel[x][t])/thermal));}for(ZI it=0;it<48;it++){memset(mass,0,sizeof(mass));for(ZI x=0;x<N;x++){db_ sum=0;
for(ZI t=0;t<n;t++) sum+=kernel[x][t]*scaling[t];db_ inv=1/sum;for(ZI t=0;t<n;t++) mass[t]+=kernel[x][t]*inv;}for(ZI t=0;t<n;t++){ZI capacity=((t+1)*N+n-1)/n-(t*N+n-1)/n;
scaling[t]=capacity/mass[t];}}for(ZI t=0;t<n;t++) bias[t]=-thermal*0.65*log(scaling[t]);for(ZI side=0;side<2;side++) for(ZI x=0;x<N;x++){float *row=field[0][side][x];
db_ low=1e90;for(ZI t=0;t<n;t++){row[t]+=(float)bias[t];if(row[t]<low) low=row[t];}for(ZI t=0;t<n;t++) row[t]-=(float)low;}ZS float likelihood[2][SZ][CELLS];
db_ smooth=0.055/N;for(ZI side=0;side<2;side++) for(ZI x=0;x<N;x++){float *p=likelihood[side][x];db_ sum=0;for(ZI t=0;t<n;t++){
p[t]=(float)exp(fmax(-45.,-field[0][side][x][t]/smooth));sum+=p[t];}for(ZI t=0;t<n;t++) p[t]/=(float)sum;}for(ZI x=0;x<N;x++) for(ZI y=x+1;y<N;y++){
float forward=1e30f,back=1e30f;for(ZI t=0;t<n;t++){float v=field[0][0][x][t]+field[0][1][y][t];if(v<forward) forward=v;v=field[0][0][y][t]+field[0][1][x][t];if(v<back) back=v;}
db_ ab=0,ba=0;for(ZI t=0;t<n;t++){ab+=likelihood[0][x][t]*likelihood[1][y][t];ba+=likelihood[0][y][t]*likelihood[1][x][t];}forward=.45*forward - .55*smooth*log(n*ab+1e-40);
back=.45*back - .55*smooth*log(n*ba+1e-40);db_ old=penF[x*SZ+y],reverse=penF[y*SZ+x];db_ base=old<reverse?old:reverse;if(base<10){
penF[x*SZ+y]=(float)(old+blend*(forward-base));penF[y*SZ+x]=(float)(reverse+blend*(back-base));}}}ZS ZI locW=0;
ZS void insertCand(ZI *lst,float *val,ZI *cnt,ZI cap,ZI y,float v){ZI t;if(*cnt==cap&&v<=val[cap-1]) ZR;t=*cnt<cap?*cnt:cap-1;
while(t>0&&val[t-1]<v){val[t]=val[t-1];lst[t]=lst[t-1];t--;}val[t]=v;lst[t]=y;if(*cnt<cap) (*cnt)++;}ZS db_ sdu[SZ+2],sdv[SZ+2];ZS ZI rcG=-1;
ZS inline __attribute__((always_inline)) void buildList(ZI x,ZI global,ZI incoming){ZI *ids=incoming?candP[x]:candS[x],*ng=incoming?nGP+x:nGS+x;
ZI *count=incoming?nCandP+x:nCandS+x;float *weights=incoming?candPW[x]:candSW[x];const float *row=(incoming?LWT:LW)+x*SZ;if(global){ZI n=0;for(ZI y=0;y<N;y++){
ZI a=incoming?y:x,b=incoming?x:y;if(!getBit(canF[a],b))continue;float v=row[y];if(haveDual&&useDual){ZI k=a*SZ+b;u32 w=W[k];
v=(float)(arcValue(w,lamD)-muD*(db_)penF[k]+du[a+1]+dv[b+1]);}insertCand(ids,weights,&n,kG,y,v);}*ng=n;}*count=*ng;if(locW<=0||kL<=0)ZR;
ZI low=pos[x]-locW,high=pos[x]+locW,n=0;if(low<1)low=1;if(high>N)high=N;float threshold=-3e38f;for(ZI q=low;q<=high;q++){ZI y=ZQ[q],a=incoming?y:x,b=incoming?x:y;
float v=row[y];if(v<=threshold||y==x||!getBit(canF[a],b))continue;ZI t=0;while(t<*ng&&ids[t]!=y)t++;if(t<*ng)continue;insertCand(ids+*ng,weights+*ng,&n,kL,y,v);
if(n==kL)threshold=weights[*ng+kL-1];}*count+=n;}ZS void buildCandidates(ZI global){for(ZI x=0;x<N;x++){buildList(x,global,0);buildList(x,global,1);}}
typedef struct {ZI i,j,k,q,m;db_ d,c,of;float e1,e2,e3;} ChCand;ZS ZI chDepth=12;ZS ZI chFirst=1;ZS db_ bestOutW[SZ+1],bestInW[SZ+1],wMaxAll,wMaxB;
ZS db_ rcThr=0.085;ZS void bestEdges(void){ZI x,t;for(x=0;x<N;x++){for(t=0;t<nCandS[x];t++) candSW[x][t]=LW[x*SZ+candS[x][t]];
for(t=0;t<nCandP[x];t++) candPW[x][t]=LW[candP[x][t]*SZ+x];bestOutW[x]=-1e300;bestInW[x]=-1e300;
for(t=0;t<nGS[x];t++) if((db_)candSW[x][t]>bestOutW[x]) bestOutW[x]=(db_)candSW[x][t];
for(t=0;t<nGP[x];t++) if((db_)candPW[x][t]>bestInW[x]) bestInW[x]=(db_)candPW[x][t];}bestOutW[N]=0;bestInW[N]=0;
if(haveDual){db_ r=1.0/(((db_)(Qsum+gRef)+1e-9)*lamD);for(x=0;x<=N;x++){sdu[x]=du[x+1]*r;sdv[x]=dv[x+1]*r;}}wMaxAll=-1e300;
for(x=0;x<N;x++) if(bestOutW[x]>wMaxAll) wMaxAll=bestOutW[x];wMaxB=0;for(x=0;x<N;x++){if(bestOutW[x]>wMaxB) wMaxB=bestOutW[x];if(bestInW[x]>wMaxB) wMaxB=bestInW[x];}}
ZS void applyLight(ZI i,ZI j,ZI k,db_ dC,float e1,float e2,float e3){ZI lenL=j-i+1,lenR=k-j;{ZI a=ZQ[i-1],b=ZQ[i],c=ZQ[j],d=ZQ[j+1],e=ZQ[k],f=ZQ[k+1];
u32 wo=W[a*SZ+b]+W[c*SZ+d]+W[e*SZ+f],wn=W[a*SZ+d]+W[e*SZ+b]+W[c*SZ+f];curG+=(ll)(wn>>12)-(ll)(wo>>12);curE+=(ll)(wn & 4095)-(ll)(wo & 4095);curCost+=(ll)dC;}
if(lenL>1) memcpy(tmpF,ewf+i,sizeof(float)*(size_t)(lenL-1));if(lenR>1) memmove(ewf+i,ewf+j+1,sizeof(float)*(size_t)(lenR-1));
if(lenL>1) memcpy(ewf+i+lenR,tmpF,sizeof(float)*(size_t)(lenL-1));ewf[i-1]=e1;ewf[i+lenR-1]=e2;ewf[k]=e3;applyExchange(i,j,k);slack-=dC;}
ZS void bswLight(ZI i1,ZI i2,ZI a,db_ dC){ZI j1=i1+a-1,j2=i2+a-1,t,p;
u32 wo=W[ZQ[i1-1]*SZ+ZQ[i1]]+W[ZQ[j1]*SZ+ZQ[j1+1]]+W[ZQ[i2-1]*SZ+ZQ[i2]]+W[ZQ[j2]*SZ+ZQ[j2+1]],wn;
for(t=0;t<a;t++){ZI u=ZQ[i1+t];ZQ[i1+t]=ZQ[i2+t];ZQ[i2+t]=u;}for(t=0;t+1<a;t++){float f=ewf[i1+t];ewf[i1+t]=ewf[i2+t];ewf[i2+t]=f;}
wn=W[ZQ[i1-1]*SZ+ZQ[i1]]+W[ZQ[j1]*SZ+ZQ[j1+1]]+W[ZQ[i2-1]*SZ+ZQ[i2]]+W[ZQ[j2]*SZ+ZQ[j2+1]];ewf[i1-1]=LW[ZQ[i1-1]*SZ+ZQ[i1]];ewf[j1]=LW[ZQ[j1]*SZ+ZQ[j1+1]];
ewf[i2-1]=LW[ZQ[i2-1]*SZ+ZQ[i2]];ewf[j2]=LW[ZQ[j2]*SZ+ZQ[j2+1]];for(p=i1;p<=j2;p++){ZI x=ZQ[p];ZO[p]=ZO[p-1]+dOO[x];ZP[p]=ZP[p-1]+dPI[x];
if(p<=j1||p>=i2){pos[x]=p;slL[p]=p-lo0[x];slR[p]=hi0[x]-p;}}bkFix(i1,j1);bkFix(i2,j2);if(hasPrec) for(t=0;t<a;t++){precMovedL(ZQ[i1+t]);precMovedR(ZQ[i2+t]);}
curG+=(ll)(wn>>12)-(ll)(wo>>12);curE+=(ll)(wn & 4095)-(ll)(wo & 4095);curCost+=(ll)dC;slack-=dC;}ZS void chCommit(void){refreshF();noteBest();}
ZS db_ gCum,gBestTot,gOfThr;ZS ZI gHave,gCap,gNTop,gNoI,gNoJ,gNoK;ZS ChCand gBc,gTop;
ZS void chTake(ZI i,ZI j,ZI k,db_ dC,db_ tot,float e1,float e2,float e3){if(i==gNoI&&k==gNoK&&j==gNoJ) ZR;
if(tot>gBestTot&&dC<=slack&&(gNoK<0||tot>1e-10||tot<-1e-10)){gBestTot=tot;gHave=1;gBc.i=i;gBc.j=j;gBc.k=k;gBc.d=tot-gCum;gBc.c=dC;gBc.e1=e1;gBc.e2=e2;gBc.e3=e3;ZR;}if(gCap){
ZI q2=-1,cc=N,ff=N;db_ w=1e300,of;if(rcG>0&&haveDual){
db_ r1=(db_)e1+sdu[ZQ[i-1]]+sdv[ZQ[j+1]],r2=(db_)e2+sdu[ZQ[k]]+sdv[ZQ[i]],r3=(db_)e3+sdu[ZQ[j]]+sdv[ZQ[k+1]];if(i>1){w=r1;q2=i-1;}
if(r2<w){w=r2;q2=i+(k-j)-1;}if(k<N&&r3<w){w=r3;q2=k;}of=tot-w;} else {if(i>1){w=(db_)e1;q2=i-1;cc=ZQ[i-1];ff=ZQ[j+1];}
if((db_)e2<w){w=(db_)e2;q2=i+(k-j)-1;cc=ZQ[k];ff=ZQ[i];}if(k<N&&(db_)e3<w){w=(db_)e3;q2=k;cc=ZQ[j];ff=ZQ[k+1];}
of=tot-w+(bestOutW[cc]>bestInW[ff]?bestOutW[cc]:bestInW[ff]);}if(of<=gOfThr) ZR;gTop.i=i;gTop.j=j;gTop.k=k;gTop.q=q2;gTop.d=tot-gCum;gTop.c=dC;gTop.of=of;
gTop.e1=e1;gTop.e2=e2;gTop.e3=e3;gNTop=1;gOfThr=of;}}
#define pcD 1
ZS void chTakeSwap(ZI i1,ZI i2,ZI a,db_ dC,db_ tot){ZI j1=i1+a-1,j2=i2+a-1;ZI kind=a==1?-1:-4;if(gNoJ==kind&&i1==gNoI&&i2==gNoK) ZR;
if(tot>gBestTot&&dC<=slack&&(gNoK<0||tot>1e-10||tot<-1e-10)){gBestTot=tot;gHave=1;gBc.i=i1;gBc.j=kind;gBc.k=i2;gBc.m=a;gBc.d=tot-gCum;gBc.c=dC;ZR;}if(gCap){ZI q2=-1,cc=N,ff=N;
db_ w=1e300,of,e;e=(db_)LW[ZQ[i1-1]*SZ+ZQ[i2]];if(i1>1){w=e;q2=i1-1;cc=ZQ[i1-1];ff=ZQ[i2];}
e=(db_)LW[ZQ[j2]*SZ+ZQ[j1+1]];if(e<w){w=e;q2=j1;cc=ZQ[j2];ff=ZQ[j1+1];}e=(db_)LW[ZQ[i2-1]*SZ+ZQ[i1]];if(e<w){w=e;q2=i2-1;cc=ZQ[i2-1];ff=ZQ[i1];}
e=(db_)LW[ZQ[j1]*SZ+ZQ[j2+1]];if(j2<N&&e<w){w=e;q2=j2;cc=ZQ[j1];ff=ZQ[j2+1];}of=tot-w+(bestOutW[cc]>bestInW[ff]?bestOutW[cc]:bestInW[ff]);if(of<=gOfThr) ZR;
gTop.i=i1;gTop.j=kind;gTop.k=i2;gTop.m=a;gTop.q=q2;gTop.d=tot-gCum;gTop.c=dC;gTop.of=of;gNTop=1;gOfThr=of;}}ZS void chRow(ZI x,ZI y,db_ wxy){
ZI n=rowEnum(x,y,wxy,pcD==2||(pcD==1&&hasWin)||(pcD==3&&hasCons)?2:0),t,rg=rcG>0&&haveDual;for(t=0;t<n;t++){if(cJ[t]<0) chTakeSwap(cI[t],cK[t],cJ[t]==-4?cM[t]:1,cC[t],gCum+cD[t]);
else {db_ tot=gCum+cD[t];if(tot<=gBestTot){if(!gCap) continue;if(!rg){float m=cE1[t]<cE2[t]?cE1[t]:cE2[t];if(cE3[t]<m) m=cE3[t];if(tot-(db_)m+wMaxB<=gOfThr) continue;}}
chTake(cI[t],cJ[t],cK[t],cC[t],tot,cE1[t],cE2[t],cE3[t]);}}}ZS ZI chainRepair(ZI q,db_ cum,ZI depth,db_ thr,ZI ni,ZI nj,ZI nk);
ZS ZI chFinish(db_ cum,ZI depth,db_ thr){if(gHave){if(gBc.j==-4) bswLight(gBc.i,gBc.k,gBc.m,gBc.c);else if(gBc.j<0) swapLight(gBc.i,gBc.k,gBc.c);
else applyLight(gBc.i,gBc.j,gBc.k,gBc.c,gBc.e1,gBc.e2,gBc.e3);ZR 1;}if(gNTop&&gTop.j<0){ChCand z=gTop;if(z.j==-4) bswLight(z.i,z.k,z.m,z.c);else swapLight(z.i,z.k,z.c);
if(chainRepair(z.q,cum+z.d,depth+1,thr,z.i,z.j,z.k)) ZR 1;if(z.j==-4) bswLight(z.i,z.k,z.m,-z.c);else swapLight(z.i,z.k,-z.c);ZR 0;}if(gNTop){ChCand z=gTop;
ZI lenR=z.k-z.j;float o1=ewf[z.i-1],o2=ewf[z.j],o3=ewf[z.k];applyLight(z.i,z.j,z.k,z.c,z.e1,z.e2,z.e3);if(chainRepair(z.q,cum+z.d,depth+1,thr,z.i,z.i+lenR-1,z.k)) ZR 1;
applyLight(z.i,z.i+lenR-1,z.k,-z.c,o1,o2,o3);}ZR 0;}ZS ZI extendChain(ZI q,db_ cum,ZI depth,db_ thr,ZI ni,ZI nj,ZI nk){
ZI c=ZQ[q],f=ZQ[q+1],t,rg=rcG>0&&haveDual;db_ g0=cum-(db_)ewf[q]-thr;gCum=cum;gBestTot=thr;gHave=0;gNTop=0;gOfThr=thr;gNoI=ni;gNoJ=nj;gNoK=nk;gCap=depth<chDepth-1;
for(t=0;t<nCandS[c];t++){ZI y=candS[c][t];db_ w1=(db_)candSW[c][t];if(y==f||g0+w1+(rg?sdv[y]-sdv[f]:0.0)<=0) continue;chRow(c,y,w1);
if(chFirst&&gHave) ZR chFinish(cum,depth,thr);}for(t=0;t<nCandP[f];t++){ZI x=candP[f][t];db_ w1=(db_)candPW[f][t];if(x==c||g0+w1+(rg?sdu[x]-sdu[c]:0.0)<=0) continue;
chRow(x,f,w1);if(chFirst&&gHave) break;}ZR chFinish(cum,depth,thr);}
#define CHAIN_HISTORY 32
ZS ZI pathArc[CHAIN_HISTORY];ZS db_ pathMargin[CHAIN_HISTORY];ZS u32 failedChainKey[SZ*SZ],chainRetries;ZS float failedChainMargin[SZ*SZ];
ZS ZI chainRepair(ZI q,db_ cum,ZI depth,db_ thr,ZI ni,ZI nj,ZI nk){ZI x=ZQ[q],y=ZQ[q+1],id=x*SZ+y;db_ margin=cum-thr;ZI remembered=depth;
for(ZI j=1;j<remembered;j++){if(pathArc[j]==id&&pathMargin[j]>=margin) ZR 0;}{pathArc[depth]=id;pathMargin[depth]=margin;}
u32 key=(u32)(ZQ[q-1]+1)*0x9e3779b1u ^ (u32)(ZQ[q+2]+1)*0x85ebca6bu
^ (u32)(q>>3)*0xc2b2ae35u;key|=1;if(depth>0&&failedChainKey[id]==key&&failedChainMargin[id]>=margin&&(++chainRetries & 7)) ZR 0;
ZI result=extendChain(q,cum,depth,thr,ni,nj,nk);if(!result){failedChainKey[id]=key;failedChainMargin[id]=(float)margin;}ZR result;}
ZS ZI tryReverse(ZI a,ZI b,db_ threshold){if(b<=a)ZR 0;ZI left=ZQ[a-1],first=ZQ[a],last=ZQ[b],right=ZQ[b+1];
u32 old=W[left*SZ+first]+W[last*SZ+right],add=W[left*SZ+last]+W[first*SZ+right];ll g=(ZI)(add>>12)-(ZI)(old>>12),e=(ZI)(add&4095)-(ZI)(old&4095),dc=0;for(ZI p=a;p<=b;p++){
ZI x=ZQ[p],dest=a+b-p;if(dest<lo[x]||dest>hi[x]||pos[lpAg[x]]>=a)ZR 0;if(p>a){ZI y=ZQ[p-1];old=W[y*SZ+x];add=W[x*SZ+y];
g+=(ZI)(add>>12)-(ZI)(old>>12);e+=(ZI)(add&4095)-(ZI)(old&4095);dc+=(ll)(dOO[x]*(ZP[p-1]-ZP[a-1])-dPI[x]*(ZO[p-1]-ZO[a-1]));}}
if(dc>slack||log1p(g/((db_)(Qsum+curG)+1e-9))-2e-6*e-dc*invBe<=threshold)ZR 0;for(ZI i=a,j=b;i<j;i++,j--){ZI x=ZQ[i];ZQ[i]=ZQ[j];ZQ[j]=x;}
ll previous=gRef;setState(ZQ);noteBest();if(gRef!=previous)bestEdges();ZR 1;}ZS ZI rowStep(ZI x,ZI y,db_ wxy,db_ thr){ZI n,t,r;db_ best=-1e300;
if(reciprocal){u32 z=(u32)rng();if((z&255)<100){ZI a=pos[x],b=pos[y];if(a>b){ZI t=a;a=b;b=t;}if((z&256)?tryReverse(a+1,b,thr):tryReverse(a,b-1,thr))ZR 1;}}
n=rowEnum(x,y,wxy,1);if(n==0) ZR 0;for(t=0;t<n;t++) if(cC[t]<=slack&&cD[t]>best) best=cD[t];if(best>-30.0*curT){
db_ invT=1.0/curT,ref=best>0?best:0,lim=ref-30.0*curT,stayW=exp(-ref*invT),sum=stayW,rr;for(t=0;t<n;t++){
if(cD[t]>lim&&cC[t]<=slack){cWt[t]=exp((cD[t]-ref)*invT);sum+=cWt[t];} else cWt[t]=0;}rr=(db_)(rng()>>11)*(1.0/9007199254740992.0)*sum-stayW;if(rr>=0){
for(t=0;t<n;t++){if(cWt[t]>0){rr-=cWt[t];if(rr<0) break;}}if(t>=n) for(t=n-1;t>=0&&cWt[t]<=0;t--){}if(t>=0){if(cJ[t]==-4){bswLight(cI[t],cK[t],cM[t],cC[t]);chCommit();}
else if(cJ[t]<0) doSwap(cI[t],cK[t],cC[t]);else doExchange(cI[t],cJ[t],cK[t],cC[t]);ZR 1;}}}if(best<-1e299) ZR 0;gCum=0;gBestTot=1e300;gHave=0;gNTop=0;gOfThr=thr;
gNoI=-1;gNoJ=-1;gNoK=-1;gCap=1;for(t=0;t<n;t++){if(cJ[t]>=0){
if(!(rcG>0&&haveDual)){float m=cE1[t]<cE2[t]?cE1[t]:cE2[t];if(cE3[t]<m) m=cE3[t];if(cD[t]-(db_)m+wMaxB<=gOfThr) continue;}
chTake(cI[t],cJ[t],cK[t],cC[t],cD[t],cE1[t],cE2[t],cE3[t]);}else if(pcS&&bswOn) chTakeSwap(cI[t],cK[t],cJ[t]==-4?cM[t]:1,cC[t],cD[t]);}r=chFinish(0.0,0,thr);if(r) chCommit();
ZR r;}ZS ZI pRow=180,pBlk=225,pSwp=248;ZS db_ cT0=0.5,cT1=0.008;ZS db_ cT1m=0.03;ZS ZI minCalls=4000;ZS db_ cTB0=0.05;ZS db_ fracP=0.12;
ZS ZI minNB=40;ZS db_ cLocW=0.1;ZS db_ candStep=0.025;ZS ZI cmBlock=128,cmSwap=224;ZS db_ cmT0=1.0,cmT1=0.0003,cmSlice=0.2,cmGrow=2.0;
ZS unsigned short distTab[1024];ZS const unsigned char sizeTab[16]={1,1,1,1,1,1,1,1,2,2,2,2,3,3,4,5};
#define NBIN 40
ZS ZI aN[NBIN],aA[NBIN],aBin;ZS db_ aStart=0.3,aEnd=0.01;ZS db_ t0Min=0.1,t1Max=0.08;ZS db_ qFr=0.04,qRat=0.2;ZS db_ fitC[NBIN],fitV[NBIN];
ZS ZI fitN;ZS void fitAcc(void){ZS db_ bw[NBIN],bs[NBIN],bc[NBIN];ZI k,n=0;for(k=0;k<NBIN;k++){db_ w=(db_)aN[k]+1e-9;
bw[n]=w;bs[n]=(db_)aA[k];bc[n]=w*((db_)k+0.5);n++;while(n>=2&&bs[n-2]*bw[n-1]<bs[n-1]*bw[n-2]){bw[n-2]+=bw[n-1];bs[n-2]+=bs[n-1];bc[n-2]+=bc[n-1];n--;}}
for(k=0;k<n;k++){db_ v=bs[k]/bw[k];fitC[k]=bc[k]/bw[k]/NBIN;fitV[k]=log(v>1e-7?v:1e-7);}fitN=n;}ZS db_ progAt(db_ a){db_ la=log(a);ZI k;
if(fitN==0||fitV[0]<=la) ZR 0.0;for(k=1;k<fitN;k++) if(fitV[k]<=la) ZR fitC[k-1]+(fitC[k]-fitC[k-1])*(fitV[k-1]-la)/(fitV[k-1]-fitV[k]);ZR 1.0;}
ZS ZI verify(const ZI *p);
#define BANK 512
#define BUCKETS 2048
ZS unsigned short routes[BANK][SZ],ancestry[SZ][BANK];ZS ZI samples,cursor;ZS ull salt[SZ],hashes[BANK],keys[BUCKETS];
ZS ZI heads[BUCKETS],links[BANK],groups[BANK],ages[BUCKETS];ZS ZI uniqueLast[SZ],edgeSource[SZ],edgeEpoch[SZ],edgeChoice[SZ];
ZS db_ values[2][BANK],tokens[BANK],edgeValue[SZ];ZS ZI generation,joinEpoch;ZS void sampleOrder(const ZI *order){ZI slot=cursor++%(BANK-1);
if(samples<BANK-1)samples++;for(ZI t=0;t<N;t++) routes[slot][t]=(unsigned short)order[t+1];}ZS void combineOrders(db_ until){if(!samples)ZR;
for(ZI t=0;t<N;t++) routes[samples][t]=(unsigned short)bestPerm[t+1];ZI count=samples+1;for(ZI x=0;x<N;x++){ull z=(ull)(x+1)*0x9e3779b97f4a7c15ULL;
z=(z^(z>>30))*0xbf58476d1ce4e5b9ULL;z=(z^(z>>27))*0x94d049bb133111ebULL;salt[x]=z^(z>>31);}for(ZI i=0;i<count;i++){hashes[i]=0;tokens[i]=L0;values[0][i]=0;}ZI layer=0;
for(ZI t=0;t<N;t++,layer^=1){if(!(t&7)&&elapsed()>=until)ZR;++generation;ZI num=0;for(ZI i=0;i<count;i++){ull h=hashes[i];unsigned b=(unsigned)(h>>41)&(BUCKETS-1);
while(ages[b]==generation&&keys[b]!=h)b=(b+1)&(BUCKETS-1);if(ages[b]!=generation){ages[b]=generation;keys[b]=h;heads[b]=-1;groups[num++]=b;}links[i]=heads[b];heads[b]=i;}
for(ZI h=0;h<num;h++){ZI i=heads[groups[h]];if(links[i]<0){ZI x=routes[i][t],last=t?routes[i][t-1]:N;values[layer^1][i]=values[layer][i]+LW[last*SZ+x]-tokens[i]*dPI[x]*invBe;
ancestry[t][i]=(unsigned short)i;continue;}ZI n=0;++joinEpoch;for(ZI j=i;j>=0;j=links[j]){ZI last=t?routes[j][t-1]:N;
if(edgeEpoch[last]!=joinEpoch){edgeEpoch[last]=joinEpoch;uniqueLast[n++]=last;edgeSource[last]=j;}else if(values[layer][j]>values[layer][edgeSource[last]])edgeSource[last]=j;}
++joinEpoch;for(ZI j=i;j>=0;j=links[j]){ZI x=routes[j][t];if(edgeEpoch[x]!=joinEpoch){edgeEpoch[x]=joinEpoch;db_ best=-1e100;ZI parent=i;for(ZI k=0;k<n;k++){
ZI last=uniqueLast[k],p=edgeSource[last];db_ v=values[layer][p]+LW[last*SZ+x];if(v>best){best=v;parent=p;}}edgeValue[x]=best-tokens[j]*dPI[x]*invBe;edgeChoice[x]=parent;}
values[layer^1][j]=edgeValue[x];ancestry[t][j]=(unsigned short)edgeChoice[x];}}for(ZI i=0;i<count;i++){ZI x=routes[i][t];tokens[i]+=dOO[x];hashes[i]^=salt[x];}}ZI pick=0;
for(ZI i=1;i<count;i++)if(values[layer][i]>values[layer][pick])pick=i;ZI trial[SZ+2];trial[0]=trial[N+1]=N;
for(ZI t=N-1;t>=0;t--){trial[t+1]=routes[pick][t];pick=ancestry[t][pick];}ll g,e,c;fullEval(trial,&g,&e,&c);db_ f=objective(g,e,c);
if(c<=Bud&&f>bestF&&verify(trial)){copyOrder(bestPerm,trial);bestF=f;}}ZS u32 rejected[SZ][SZ];ZS float blockedThreshold[SZ][SZ];
ZS inline u32 routeSignature(ZI x,ZI y){ZI p=pos[x],q=pos[y];u32 h=(u32)(ZQ[p-1]+1)*0x9e3779b1u ^ (u32)(ZQ[p+1]+1)*0x85ebca6bu;
h ^= (u32)(ZQ[q-1]+1)*0xc2b2ae35u ^ (u32)(ZQ[q+1]+1)*0x27d4eb2fu;h ^= (u32)((p-q+SZ)>>4)*0x165667b1u;ZR h | 1u;}ZS ZI collect;
ZS void anneal(db_ tStart,db_ tEnd,db_ T0,db_ T1){db_ logRatio=log(T1/T0),nextCand=0.0,nextGlob=0.0;ull it=0;ZI maxLen=N/2<40?N/2:40;
ZI tRow=costMode?0:pRow,tBlk=costMode?cmBlock:pBlk,tSwp=costMode?cmSwap:pSwp;db_ nextSample=0;curT=T0;if(N<2) ZR;CLEAR(aN);CLEAR(aA);aBin=0;for(;;){ull r1,r2;
u32 a1,a2,b1,b2;ZI type;if((it & 255)==0){db_ now=elapsed(),pr;if(now>=tEnd) break;pr=(now-tStart)/(tEnd-tStart);curT=T0*exp(logRatio*pr);aBin=(ZI)(pr*NBIN);
if(aBin>=NBIN) aBin=NBIN-1;if(aBin<0) aBin=0;if(collect&&pr>=nextSample){ZI saveBest=(cursor & 3)==0;if(pr>=(collect==1?0.25:0.0)&&(curF>bestF-0.020||saveBest))
sampleOrder(saveBest?bestPerm:ZQ);nextSample=pr+(collect==1?0.74/(BANK-1):0.008);}if(costMode&&curCost<=Bud) break;if(!costMode&&muRate>0&&nUp>=48){
if(2*nBlk>nUp){gMu*=1.0+muRate;if(gMu>muMax) gMu=muMax;}else if(4*nBlk<nUp&&gMu>1.0){gMu/=1.0+muRate;if(gMu<1.0) gMu=1.0;}nUp=0;nBlk=0;invBe=invB*gMu;}if(!costMode){ZI fresh=0;
if(lwStale()){fillLW();fresh=1;}if(pr>=nextCand){ZI g=pr>=nextGlob;buildCandidates(g);if(g){nextGlob+=haveDual&&useDual?9.0:0.2;fresh=1;}nextCand+=locW>0?candStep:0.2;}
if(fresh) bestEdges();}}it++;r1=rng();r2=rng();a1=(u32)r1;a2=(u32)(r1>>32);b1=(u32)r2;b2=(u32)(r2>>32);type=(ZI)(a1 & 255);a1 >>= 8;if(type<tRow){ZI x,y,t;db_ w;
ZI pivot=rnd32(a2,N);if(((a1>>2)&255)<(reciprocal?48:150)&&!costMode){ZI p=pos[pivot]-(ZI)(!(a1&1));db_ weakness=ewf[p]+(haveDual?sdu[ZQ[p]]+sdv[ZQ[p+1]]:0);u32 bits=b2;
for(ZI k=1;k<3;k++){bits=bits*1664525u+1013904223u;ZI q=rnd32(bits,N-1)+1;db_ score=ewf[q]+(haveDual?sdu[ZQ[q]]+sdv[ZQ[q+1]]:0);
if(score<weakness){weakness=score;pivot=(a1&1)?ZQ[q]:ZQ[q+1];}}}if(a1 & 1){x=pivot;if(!nCandS[x]) continue;t=rnd32(b1,nCandS[x]);y=candS[x][t];w=(db_)candSW[x][t];} else {
y=pivot;if(!nCandP[y]) continue;t=rnd32(b1,nCandP[y]);x=candP[y][t];w=(db_)candPW[y][t];}if(pos[y]!=pos[x]+1){u32 key=routeSignature(x,y);db_ threshold=curT*logTab[b2>>20];
if(collect&&rejected[x][y]==key&&(b2 & 255)<252 &&
(threshold>=blockedThreshold[x][y]||(a2 & 255)<120)) continue;aN[aBin]++;ZI success=rowStep(x,y,w,threshold);aA[aBin]+=success;
if(rejected[x][y]!=key||threshold<blockedThreshold[x][y])
blockedThreshold[x][y]=(float)threshold;rejected[x][y]=success?0:key;}} else if(type<tBlk){ZI s=sizeTab[a1 & 15],a,e,q;a1 >>= 4;if(s>=N) s=1;a=1+rnd32(a2,N-s+1);e=a+s-1;
{ZI d=distTab[b1>>22];q=(a1 & 8)?e+d:a-d;}if(q>e){if(q<=N) tryExchange(a,e,q);}else if(q<a){if(q>=1) tryExchange(q,a-1,e);}} else if(type<tSwp){ZI a=1+rnd32(a2,N),d,b;
d=distTab[b1>>22];b=(a1 & 16)?a+d:a-d;if(b>=1&&b<=N) trySwap(a,b);} else {ZI lenL=1+rnd32(a2,maxLen),lenR=1+rnd32(b1,maxLen),i=1+rnd32(b2,N),j=i+lenL-1,k=j+lenR;
if(k<=N) tryExchange(i,j,k);}}}ZS db_ calibrate(void){db_ sum=0;ZI cnt=0,tries;if(N<2) ZR 1e-9;for(tries=0;tries<20000&&cnt<2000;tries++){ull r=rng();
ZI i=1+rnd32((u32)r,N-1),d=1+(ZI)((r>>40) & 3),k=i+d;db_ dC,dl;if(k>N) continue;if(!validExchange(i,i,k)) continue;
dC=(ZO[k]-ZO[i])*(ZP[i]-ZP[i-1])-(ZO[i]-ZO[i-1])*(ZP[k]-ZP[i]);
dl=(db_)LW[ZQ[i-1]*SZ+ZQ[i+1]]+(db_)LW[ZQ[k]*SZ+ZQ[i]]+(db_)LW[ZQ[i]*SZ+ZQ[k+1]]
- (db_)ewf[i-1]-(db_)ewf[i]-(db_)ewf[k]-dC*invBe;sum+=fabs(dl);cnt++;}if(cnt==0||sum<=0) ZR 1e-9;ZR sum/cnt;}ZS void edfOrder(ZI *ord){
ZS ZI done[SZ],need[SZ];ZI t,x,e;CLEAR(done);for(x=0;x<N;x++) need[x]=pStart[x+1]-pStart[x];for(t=1;t<=N;t++){ZI best=-1;for(x=0;x<N;x++){
if(done[x]||need[x]||lo[x]>t) continue;if(best<0||hi[x]<hi[best] ||
(hi[x]==hi[best]&&(ll)OO[x]*PI[best]<(ll)OO[best]*PI[x])) best=x;}if(best<0) for(x=0;x<N;x++) if(!done[x]&&!need[x]&&(best<0||hi[x]<hi[best])) best=x;
if(best<0) for(x=0;x<N;x++) if(!done[x]){best=x;break;}ord[t]=best;done[best]=1;for(e=sStart[best];e<sStart[best+1];e++) need[sAdj[e]]--;}}ZS ZI byLo[SZ];
ZS ZI feasibleRest(const char *placed,ZI t0){ZS ZI heap[SZ+1];ZI hn=0,ptr=0,t;for(t=t0;t<=N;t++){ZI top,last,i;while(ptr<N&&lo[byLo[ptr]]<=t){ZI x=byLo[ptr++];
if(!placed[x]){ZI v=hi[x];i=++hn;while(i>1&&heap[i>>1]>v){heap[i]=heap[i>>1];i >>= 1;}heap[i]=v;}}if(hn==0) ZR 0;top=heap[1];if(top<t) ZR 0;last=heap[hn--];i=1;for(;;){
ZI c=i<<1;if(c>hn) break;if(c<hn&&heap[c+1]<heap[c]) c++;if(heap[c]>=last) break;heap[i]=heap[c];i=c;}heap[i]=last;}ZR 1;}ZS ZI cmpLo(const void *a,const void *b){
ZI x=*(const ZI *)a,y=*(const ZI *)b;ZR lo[x]!=lo[y]?(lo[x]<lo[y]?-1:1):(x<y?-1:(x>y));}ZS ZI cmpSmith(const void *a,const void *b){
ZI x=*(const ZI *)a,y=*(const ZI *)b;ll l=(ll)OO[x]*PI[y],r=(ll)OO[y]*PI[x];ZR l!=r?(l<r?-1:1):(x<y?-1:(x>y));}ZS void smithOrder(ZI *ord){ZS char placed[SZ];
ZS ZI need[SZ],bySmith[SZ];ZI t,x,e,i;CLEAR(placed);for(x=0;x<N;x++){need[x]=pStart[x+1]-pStart[x];bySmith[x]=x;}qsort(bySmith,(size_t)N,sizeof(ZI),cmpSmith);
for(t=1;t<=N;t++){ZI chosen=-1,checks=0;for(i=0;i<N&&checks<12;i++){x=bySmith[i];if(placed[x]||need[x]||lo[x]>t||hi[x]<t) continue;checks++;placed[x]=1;
if(feasibleRest(placed,t+1)){chosen=x;break;}placed[x]=0;}if(chosen<0){for(x=0;x<N;x++) if(!placed[x]&&!need[x]&&lo[x]<=t&&(chosen<0||hi[x]<hi[chosen])) chosen=x;
if(chosen<0) for(x=0;x<N;x++) if(!placed[x]&&!need[x]&&(chosen<0||hi[x]<hi[chosen])) chosen=x;if(chosen<0) for(x=0;x<N;x++) if(!placed[x]){chosen=x;break;}placed[chosen]=1;}
ord[t]=chosen;for(e=sStart[chosen];e<sStart[chosen+1];e++) need[sAdj[e]]--;}}ZS void costDescent(db_ tLimit){ZI improved=1,sweeps=0;while(improved&&sweeps<2000){ZI x;
improved=0;sweeps++;for(x=0;x<N;x++){ZI a=pos[x],p,e,bestT=a,lim;ll cum=0,best=0;lim=hi[x];for(e=sStart[x];e<sStart[x+1];e++) if(pos[sAdj[e]]-1<lim) lim=pos[sAdj[e]]-1;
for(p=a+1;p<=lim;p++){ZI y=ZQ[p];if(slL[p]<1) break;cum+=(ll)PI[x]*OO[y]-(ll)OO[x]*PI[y];if(cum<best){best=cum;bestT=p;}}lim=lo[x];
for(e=pStart[x];e<pStart[x+1];e++) if(pos[pAdj[e]]+1>lim) lim=pos[pAdj[e]]+1;cum=0;for(p=a-1;p>=lim;p--){ZI y=ZQ[p];if(slR[p]<1) break;cum+=(ll)OO[x]*PI[y]-(ll)PI[x]*OO[y];
if(cum<best){best=cum;bestT=p;}}if(best<0){if(bestT>a) applyExchange(a,a,bestT);else applyExchange(bestT,a-1,a);curCost+=best;improved=1;}}
if((sweeps & 3)==0&&elapsed()>tLimit) break;}copyOrder(tmpBuf,ZQ);setState(tmpBuf);}
#define KW 12
ZS unsigned char segPc[1<<KW],segLow[1<<KW];ZS ZI segK=KW,segStride=3;ZS ZI segBest(ZI s,ZI k){ZS ll dp[1<<KW],so[1<<KW];ZS unsigned char par[1<<KW];
ZI el[KW],pm[KW],nel[KW],full=(1<<k)-1,mask,t,e;ll cur=0,acc=0;const ll INF=(ll)4e18;for(t=0;t<k;t++){ZI x=ZQ[s+t];el[t]=x;pm[t]=0;cur+=(ll)PI[x]*acc;acc+=OO[x];}
for(t=0;t<k;t++)
for(e=pStart[el[t]];e<pStart[el[t]+1];e++){ZI q=pos[pAdj[e]];if(q>=s) pm[t]|=1<<(q-s);}dp[0]=0;so[0]=0;
for(mask=1;mask<=full;mask++){so[mask]=so[mask & (mask-1)]+OO[el[segLow[mask]]];dp[mask]=INF;}for(mask=0;mask<full;mask++){ll base=dp[mask],sm;ZI p,rest;if(base>=INF) continue;
p=s+segPc[mask];sm=so[mask];for(rest=full & ~mask;rest;rest&=rest-1){ZI j=segLow[rest],x=el[j],nm;ll c;if((pm[j] & ~mask)||lo[x]>p||hi[x]<p) continue;
c=base+(ll)PI[x]*sm;nm=mask | (1<<j);if(c<dp[nm]){dp[nm]=c;par[nm]=(unsigned char)j;}}}if(dp[full]>=cur) ZR 0;
for(mask=full,t=k-1;t>=0;t--){ZI j=par[mask];nel[t]=el[j];mask ^= 1<<j;}for(t=0;t<k;t++){ZI x=nel[t],p=s+t;ZQ[p]=x;pos[x]=p;ZO[p]=ZO[p-1]+OO[x];ZP[p]=ZP[p-1]+PI[x];
slL[p]=p-lo0[x];slR[p]=hi0[x]-p;}curCost+=dp[full]-cur;ZR 1;}ZS void segDescent(db_ tLimit){ZI k=segK<N?segK:N,improved=1,s,rounds=0;if(k<3) ZR;
while(improved&&rounds<200){improved=0;rounds++;for(s=1;;s+=segStride){if(s>N-k+1) s=N-k+1;improved|=segBest(s,k);if(s==N-k+1) break;}if(elapsed()>tLimit) break;}
copyOrder(tmpBuf,ZQ);setState(tmpBuf);}ZS u32 exPred[SZ];ZS ZI exCur[SZ+2],exBest[SZ+2],exFound;ZS db_ exBestF;
ZS void exDfs(ZI k,ZI last,ll G,ll E,ll cost,ll tok,u32 used){ZI j;if(k>N){db_ F=objective(G,E,cost);
if(!exFound||F>exBestF){exFound=1;exBestF=F;memcpy(exBest,exCur,sizeof(exCur));}ZR;}for(j=0;j<N;j++){ll nc;u32 w;if((used>>j) & 1u) continue;if(exPred[j] & ~used) continue;
if(lo[j]>k||hi[j]<k) continue;nc=cost+(ll)PI[j]*tok+(ll)PO[j]*OO[j];if(nc>Bud) continue;w=W[last*SZ+j];exCur[k]=j;
exDfs(k+1,j,G+(ll)(w>>12),E+(ll)(w & 4095),nc,tok+OO[j],used | (1u<<j));}}ZS ZI dpMinCost(ZI *ord){ZI full=1<<N,mask,j,k,ok=0;ll *dp=(ll *)malloc(sizeof(ll)*(size_t)full);
ZI *so=(ZI *)malloc(sizeof(ZI)*(size_t)full);unsigned char *par=(unsigned char *)malloc((size_t)full),*pc=(unsigned char *)malloc((size_t)full);if(dp&&so&&par&&pc){
for(mask=0;mask<full;mask++) dp[mask]=-1;dp[0]=0;so[0]=0;pc[0]=0;for(mask=0;mask<full;mask++){ll tok;if(mask){ZI low=0,rest=mask & (mask-1);while(!((mask>>low) & 1)) low++;
so[mask]=so[rest]+OO[low];pc[mask]=(unsigned char)(pc[rest]+1);}if(dp[mask]<0) continue;k=pc[mask]+1;tok=L0+so[mask];for(j=0;j<N;j++){ll nc;ZI nm;if((mask>>j) & 1) continue;
if(exPred[j] & ~(u32)mask) continue;if(lo[j]>k||hi[j]<k) continue;nc=dp[mask]+(ll)PI[j]*tok;nm=mask | (1<<j);if(dp[nm]<0||nc<dp[nm]){dp[nm]=nc;par[nm]=(unsigned char)j;}}}
if(dp[full-1]>=0){mask=full-1;for(k=N;k>=1;k--){j=par[mask];ord[k]=j;mask ^= 1<<j;}ok=1;}}free(dp);free(so);free(par);free(pc);ZR ok;}
ZS ZI hungarian(ZI n,const db_ *cost,ZI *colOfRow){ZS db_ u[SZ+2],v[SZ+2],minv[SZ+2];ZS ZI p[SZ+2],way[SZ+2];ZS char used[SZ+2];ZI i,j;
for(j=0;j<=n;j++){u[j]=0;v[j]=0;p[j]=0;way[j]=0;}for(i=1;i<=n;i++){ZI j0=0;p[0]=i;for(j=0;j<=n;j++){minv[j]=1e300;used[j]=0;}do {ZI i0=p[j0],j1=0;db_ delta=1e300;
const db_ *row=cost+i0*(n+1);used[j0]=1;for(j=1;j<=n;j++) if(!used[j]){db_ cur=row[j]-u[i0]-v[j];if(cur<minv[j]){minv[j]=cur;way[j]=j0;}
if(minv[j]<delta){delta=minv[j];j1=j;}}for(j=0;j<=n;j++){if(used[j]){u[p[j]]+=delta;v[j]-=delta;} else minv[j]-=delta;}j0=j1;} while(p[j0]!=0);
do {ZI j1=way[j0];p[j0]=p[j1];j0=j1;} while(j0);}for(j=1;j<=n;j++) colOfRow[p[j]]=j;for(j=1;j<=n;j++){hu[j]=u[j];hv[j]=v[j];}ZR 1;}ZS void assignDuals(db_ lam){
ZI n=N+1,i,j;db_ *cost=(db_ *)malloc(sizeof(db_)*(n+1)*(n+1));ZS ZI col[SZ+2];const db_ BIG=1e6;if(!cost) ZR;for(i=0;i<=N;i++) for(j=0;j<=N;j++){db_ c;
if(i==N&&j==N) c=BIG;else if(i==N) c=(lo[j]<=1&&pStart[j+1]==pStart[j])?0.0:BIG;else if(j==N) c=(hi[i]>=N&&sStart[i+1]==sStart[i])?0.0:BIG;
else c=getBit(canF[i],j)?-(arcValue(W[i*SZ+j],lam))+(muD*(db_)penF[i*SZ+j]<1e3?muD*(db_)penF[i*SZ+j]:1e3):BIG;cost[(i+1)*(n+1)+j+1]=c;}hungarian(n,cost,col);
haveDual=1;lamD=lam;for(j=1;j<=n;j++){du[j]=hu[j];dv[j]=hv[j];}free(cost);}ZS ZI verify(const ZI *p){ZS ZI ps[SZ],seen[SZ];ZI k,i;ll G,E,C;CLEAR(seen);
for(k=1;k<=N;k++){ZI x=p[k];if(x<0||x>=N||seen[x]) ZR 0;seen[x]=1;ps[x]=k;}for(i=0;i<N;i++) if(ps[i]<lo0[i]||ps[i]>hi0[i]) ZR 0;
for(i=0;i<M;i++) if(ps[eu[i]]>=ps[ev[i]]) ZR 0;fullEval(p,&G,&E,&C);ZR C<=Bud;}
#define BS 8192
#define BHS 32768
ZS ZI bsBeam=2048,bsK0=8,bsStep=4,bsOn=-1,bsKmax=28;ZS db_ bsRes=0.015;ZS db_ bsFrac=0.06,bsOrdThr=0.8,ordShare;ZS ull bKey[2][BS],bPM[SZ+2];
ZS db_ bVal[2][BS];ZS ZI bHt[BHS],bHst[BHS],bStamp,bsCut;ZS u32 *bBk;ZS ZI bsOrd[SZ+2];ZS ZI bsPass(ZI K,db_ tLim){
ZI W=2*K-1,t,s,cur=0,cnt=1,base=0,b,e;ull full=(1ULL<<W)-1;if(!bBk){bBk=(u32 *)malloc(sizeof(u32)*(size_t)(N+1)*BS);if(!bBk) ZR 0;}for(b=1;b<=N;b++){ZI x=ZQ[b];ull m=0;
for(e=pStart[x];e<pStart[x+1];e++){ZI d=b-pos[pAdj[e]];if(d<=W) m|=1ULL<<(W-d);}bPM[b]=m;}bKey[0][0]=(((1ULL<<K)-1)<<6) | 63;bVal[0][0]=0;bsCut=0;for(t=0;t<N;t++){
ZI b0=t-K+1,nx=cur ^ 1,nc=0,nb=-1;db_ thr=-1e300;u32 *bk=bBk+(size_t)(t+1)*BS;if((t & 3)==0&&elapsed()>tLim) break;if(cnt>bsBeam){ZI hist[64],k;db_ vLo=1e300,vHi=-1e300,sc;
for(s=0;s<cnt;s++){if(bVal[cur][s]<vLo) vLo=bVal[cur][s];if(bVal[cur][s]>vHi) vHi=bVal[cur][s];}CLEAR(hist);sc=63.999/(vHi-vLo+1e-300);
for(s=0;s<cnt;s++) hist[(ZI)((bVal[cur][s]-vLo)*sc)]++;for(k=63,s=0;k>0&&s+hist[k]<bsBeam;k--) s+=hist[k];thr=vLo+(db_)k/sc;bsCut=1;}bStamp++;for(s=0;s<cnt;s++){
db_ v=bVal[cur][s],skippedO=0,skippedP=0;ZI previous=N,first=N;ull k0,mask,fr;ZI lb,la,z,rmax;if(v<thr&&s!=base) continue;
k0=bKey[cur][s];mask=k0>>6;lb=(ZI)(k0 & 63);la=lb==63?N:ZQ[b0+lb-1];z=__builtin_ctzll(~mask);rmax=z?z+K-1:0;for(fr=(~mask & full) | (1ULL<<W);fr;fr&=fr-1){
ZI r=__builtin_ctzll(fr),x,i;ull need,nk;db_ nv;u32 h;if(r>rmax) break;b=b0+r;if(b<1) continue;if(b>N) break;x=ZQ[b];nv=v;if(previous!=N){
ull suffixBits=(fr & (fr-1)) | (1ULL<<(W+1));ZI nextPos=b0+__builtin_ctzll(suffixBits),next=nextPos>N?N:ZQ[nextPos];nv+=(db_)LW[la*SZ+x]+LW[x*SZ+first]+LW[previous*SZ+next]
- LW[la*SZ+first]-LW[previous*SZ+x]-LW[x*SZ+next]
- (dOO[x]*skippedP-dPI[x]*skippedO)*invBe;} else first=x;previous=x;skippedO+=dOO[x];skippedP+=dPI[x];if(t+1<lo[x]||t+1>hi[x]) continue;need=bPM[b]>>(W-r);
if((mask & need)!=need) continue;nk=(((mask | (1ULL<<r))>>1)<<6) | (ull)r;h=(u32)((nk*0x9E3779B97F4A7C15ULL)>>40) & (BHS-1);
while(bHst[h]==bStamp&&bKey[nx][bHt[h]]!=nk) h=(h+1) & (BHS-1);if(bHst[h]!=bStamp){if(nc==BS) continue;bHst[h]=bStamp;bHt[h]=i=nc++;
bKey[nx][i]=nk;bVal[nx][i]=nv;bk[i]=(u32)s<<6 | (u32)r;} else {i=bHt[h];if(nv>bVal[nx][i]){bVal[nx][i]=nv;bk[i]=(u32)s<<6 | (u32)r;}}if(s==base&&b==t+1) nb=i;}}if(!nc) ZR 0;
cur=nx;cnt=nc;base=nb;}if(!t) ZR 0;for(ZI trial=0;trial<6&&trial<cnt;trial++){ZI used[SZ]={0},end=t;for(s=0,b=1;b<cnt;b++) if(bVal[cur][b]>bVal[cur][s]) s=b;
if(bVal[cur][s]<=1e-13) ZR 0;bVal[cur][s]=-1e300;for(b=t;b>=1;b--){u32 w=bBk[(size_t)b*BS+s];ZI rank=b-K+(ZI)(w&63);bsOrd[b]=ZQ[rank];used[rank]=1;s=(ZI)(w>>6);}
for(b=1;b<=N;b++) if(!used[b]) bsOrd[++end]=ZQ[b];bsOrd[0]=bsOrd[N+1]=N;ll G,E,C;fullEval(bsOrd,&G,&E,&C);db_ gain=objective(G,E,C)-objective(curG,curE,curCost);
if(gain<=1e-12||C>Bud||!verify(bsOrd)) continue;setState(bsOrd);noteBest();ZR 1;}ZR 0;}ZS void bsPolish(db_ tLim){ZI K=bsK0,gained=0;
while(K<=bsKmax&&elapsed()<tLim){if(bsPass(K,tLim)){gained=1;continue;}if(bsCut&&!gained) break;K+=bsStep;gained=0;}}
#define BN 28
ZS ZI windowStart,jobs,path[BN],choices[BN+1][BN+1],incoming[BN+1][BN+1],loDepth[BN],hiDepth[BN];ZS u32 required[BN];ZS ZI cutPos[BN+1];ZS ZI fragmentLen[BN];
ZS db_ edgeLoss[BN+1][BN+1],limitLoss,baseLoss,sliceEnd;ZS ll inversion[BN][BN],inversionBudget;ZS ZI gainEdge[BN+1][BN+1];ZS db_ fixedQuality,windowLambda;
ZS ZI allFit;ZS u32 overdue[SZ+1];ZS ull memoKey[8192];ZS db_ memoLoss[8192];ZS ll memoInversions[8192];ZS ZI memoGain[8192];
ZS ZI visits,finished;ZS void searchWindow(ZI last,u32 remaining,ZI depth,ZI offset,db_ spent,ll inv,ZI gain){
if(spent>=limitLoss||inv>inversionBudget||finished||(remaining & overdue[offset])) ZR;if((++visits&127)==0&&elapsed()>=sliceEnd){finished=1;ZR;}if(!remaining){
spent+=edgeLoss[last][jobs];if(spent<limitLoss){ZI trial[SZ+2];ll g,e,c;copyOrder(trial,ZQ);ZI dst=windowStart;for(ZI i=0;i<jobs;i++){ZI j=path[i],len=fragmentLen[j];
memcpy(trial+dst,ZQ+cutPos[j],len*sizeof(ZI));dst+=len;}fullEval(trial,&g,&e,&c);db_ f=objective(g,e,c);if(f>bestF&&c<=Bud&&verify(trial)){bestF=f;copyOrder(bestPerm,trial);
limitLoss=baseLoss-(f-curF);}}ZR;}ull key=((ull)remaining<<5)+last+1;ZI h=(ZI)((key*0x9E3779B97F4A7C15ULL)>>51);if(memoKey[h]==key&&(allFit||inv>=memoInversions[h])){
ZI dg=memoGain[h]-gain;db_ maxQ=fixedQuality+memoGain[h];if(dg>0) maxQ+=100000.0*(jobs-depth+1);db_ penalty=(memoLoss[h]-spent)+windowLambda*dg;
if((dg==0&&spent>=memoLoss[h]) ||
(maxQ>0&&penalty+1e-12<=dg/maxQ)) ZR;}memoKey[h]=key;memoLoss[h]=spent;memoInversions[h]=inv;memoGain[h]=gain;u32 dest=remaining|(1u<<jobs);db_ bound=spent;
for(u32 rows=remaining|(1u<<last);rows;rows&=rows-1){ZI u=__builtin_ctz(rows),k=0;while(!(dest&(1u<<choices[u][k]))) k++;bound+=edgeLoss[u][choices[u][k]];
if(bound>=limitLoss) ZR;}db_ colBound=spent;u32 rows=remaining|(1u<<last);for(u32 cols=dest;cols;cols&=cols-1){ZI x=__builtin_ctz(cols),q=0;
while(!(rows&(1u<<incoming[x][q]))) q++;colBound+=edgeLoss[incoming[x][q]][x];if(colBound>=limitLoss) ZR;}for(ZI t=0;t<=jobs;t++){ZI x=choices[last][t];
db_ v=spent+edgeLoss[last][x];if(v>=limitLoss) break;if(!(remaining&(1u<<x))||(remaining&required[x])||offset<loDepth[x]||offset>hiDepth[x]) continue;u32 rest=remaining^(1u<<x);
ll charge=0;for(u32 m=rest;m;m&=m-1) charge+=inversion[x][__builtin_ctz(m)];path[depth]=x;
searchWindow(x,rest,depth+1,offset+fragmentLen[x],v+charge*invB,inv+charge,gain+gainEdge[last][x]);}}ZS void refineFragments(ZI n,db_ end){
db_ cost[(BN+2)*(BN+2)],lam=1.0/((db_)(Qsum+curG)+1e-9);ZI col[BN+2],head[BN+1],tail[BN+1],owner[SZ+2];ll outputs[BN],prices[BN];ZI start=cutPos[0];
windowStart=start;jobs=n;sliceEnd=end;for(ZI i=0;i<n;i++){ZI a=cutPos[i],b=cutPos[i+1];head[i]=ZQ[a];tail[i]=ZQ[b-1];fragmentLen[i]=b-a;
outputs[i]=ZO[b-1]-ZO[a-1];prices[i]=ZP[b-1]-ZP[a-1];loDepth[i]=0;hiDepth[i]=N;required[i]=0;for(ZI p=a;p<b;p++){ZI x=ZQ[p],offset=start+p-a;
if(lo[x]-offset>loDepth[i]) loDepth[i]=lo[x]-offset;if(hi[x]-offset<hiDepth[i]) hiDepth[i]=hi[x]-offset;owner[p]=i;for(ZI e=pStart[x];e<pStart[x+1];e++){ZI q=pos[pAdj[e]];
if(q>=start&&q<a) required[i]|=1u<<owner[q];}}for(ZI j=0;j<i;j++)
if(required[i] & (1u<<j)) required[i]|=required[j];}tail[n]=ZQ[start-1];head[n]=ZQ[cutPos[n]];for(ZI i=0;i<=n;i++){ZI x=tail[i];for(ZI j=0;j<=n;j++){
ZI y=head[j];u32 w=W[x*SZ+y];gainEdge[i][j]=(ZI)(w>>12);db_ c=-arcValue(w,lam);if(i==j||(x!=N&&y!=N&&!getBit(canF[x],y))) c=1e4;cost[(i+1)*(n+2)+j+1]=c;if(i<n&&j<n){
ll d=outputs[i]*prices[j]-outputs[j]*prices[i];inversion[i][j]=d>0&&!(required[j] & (1u<<i))&&hiDepth[i]>=loDepth[j]+fragmentLen[j]?d:0;}}}hungarian(n+1,cost,col);
for(ZI i=0;i<=n;i++) for(ZI j=0;j<=n;j++){db_ d=cost[(i+1)*(n+2)+j+1]-hu[i+1]-hv[j+1];edgeLoss[i][j]=d>0?d:0;ZI t=j;while(t&&edgeLoss[i][choices[i][t-1]]>edgeLoss[i][j]){
choices[i][t]=choices[i][t-1];t--;}choices[i][t]=j;}for(ZI j=0;j<=n;j++) for(ZI i=0;i<=n;i++){ZI t=i;while(t&&edgeLoss[incoming[j][t-1]][j]>edgeLoss[i][j]){
incoming[j][t]=incoming[j][t-1];t--;}incoming[j][t]=i;}limitLoss=edgeLoss[n][0]+edgeLoss[n-1][n];ll startInv=0;for(ZI i=0;i<n;i++){if(i) limitLoss+=edgeLoss[i-1][i];
for(ZI j=i+1;j<n;j++) startInv+=inversion[i][j];}limitLoss+=(db_)startInv*invB;baseLoss=limitLoss;inversionBudget=startInv+(Bud-curCost);
fixedQuality=(db_)(Qsum+curG)+1e-9-gainEdge[n][0]-gainEdge[n-1][n];windowLambda=lam;ll worst=0;for(ZI i=0;i<n;i++){if(i)fixedQuality-=gainEdge[i-1][i];
for(ZI j=0;j<i;j++)worst+=inversion[i][j]+inversion[j][i];}allFit=worst<=inversionBudget;ZI width=cutPos[n]-start;memset(overdue,0,(width+1)*sizeof(*overdue));
for(ZI i=0;i<n;i++)if(hiDepth[i]<width)overdue[hiDepth[i]+1]|=1u<<i;for(ZI i=1;i<=width;i++)overdue[i]|=overdue[i-1];CLEAR(memoKey);visits=finished=0;
searchWindow(n,(1u<<n)-1,0,0,0,0,0);}ZS void refineWindow(ZI start,ZI n,db_ end){for(ZI i=0;i<=n;i++) cutPos[i]=start+i;refineFragments(n,end);}
ZS void groupSearch(db_ end){ZI bag[SZ],next[SZ],votes[SZ];for(ZI it=0;elapsed()<end;it++){ZI n=10+it%9;if(n>N) n=N;ZI span=n+2+rnd32((u32)rng(),35);if(span>N) span=N;
ZI a=1+rnd32((u32)rng(),N-span+1),b=a+span;setState(bestPerm);memset(votes+a,0,span*sizeof(ZI));for(ZI h=0;samples&&h<4;h++){
const unsigned short *route=routes[rnd32((u32)rng(),samples)];for(ZI p=1;p<N;p++) next[route[p-1]]=route[p];next[route[N-1]]=N;
for(ZI p=a+1;p<b;p++) votes[p]+=next[ZQ[p-1]]!=ZQ[p];}cutPos[0]=a;cutPos[n]=b;ZI live=0;for(ZI p=a+1;p<b;p++) bag[live++]=p;for(ZI j=1;j<n;j++){ZI pick=0;
db_ best=-1e90;for(ZI t=0;t<4;t++){ZI idx=rnd32((u32)rng(),live),p=bag[idx];db_ value=(db_)votes[p]/N-ewf[p-1];if(haveDual) value-=sdu[ZQ[p-1]]+sdv[ZQ[p]];
if(value>best){best=value;pick=idx;}}ZI p=bag[pick],k=j;bag[pick]=bag[--live];while(p<cutPos[k-1]){cutPos[k]=cutPos[k-1];k--;}cutPos[k]=p;}db_ stop=elapsed()+0.0003;
refineFragments(n,stop<end?stop:end);}}ZS void printOrder(const ZI *p){ZS char out[SZ*8];ZI k,n=0;
	for (k = 1; k <= N; k++) n += sprintf(out + n, k < N ? "%d " : "%d\n", p[k] + 1);
fwrite(out,1,(size_t)n,stdout);}ZI main(void){ZS ZI start[SZ+2],safe[SZ+2];ZI i,e,haveSafe=0;db_ tl=TIME_LIMIT,scale,tNow;clk0=clock();readInput();
invB=1.0/(db_)Bud;invBe=invB*gMu;for(i=0;i<N;i++){dOO[i]=(db_)OO[i];dPI[i]=(db_)PI[i];}preprocess();hasPrec=sStart[N]>0;for(i=0;i<N;i++) if(lo0[i]>1||hi0[i]<N) hasWin=1;
hasCons=hasPrec | hasWin;{ZI nar=0;for(i=0;i<N;i++) if((db_)(hi0[i]-lo0[i])<0.1*N) nar++;bswOn=nar>=bswGate*N;}for(i=0;i<LOGN;i++) logTab[i]=log(((db_)i+0.5)/(db_)LOGN);
for(i=0;i<1024;i++){ZI d=(ZI)exp(log((db_)(N>2?N-1:1)+0.999)*((db_)i+0.5)/1024.0);distTab[i]=(unsigned short)(d<1?1:(d>N-1&&N>1?N-1:d));}locW=cLocW>0?(ZI)(cLocW*N)+4:0;
if(hasCons&&N>=40){db_ sum=0,sq=0,cross=0;ZI pairs=0,step=(N+47)/48;for(ZI x=0;x<N;x+=step) for(ZI y=x+step;y<N;y+=step){db_ u=W[x*SZ+y]>>12,v=W[y*SZ+x]>>12;
sum+=u+v;sq+=u*u+v*v;cross+=u*v;pairs++;}db_ meanTerm=sum*sum/(2*pairs),spread=sq-meanTerm;if(spread>0&&2*cross-meanTerm>0.55*spread){reciprocal=1;kG=KG;}}if(N<=20){
for(i=0;i<N;i++){exPred[i]=0;for(e=pStart[i];e<pStart[i+1];e++) exPred[i]|=1u<<pAdj[e];}}if(N<=10){exCur[0]=N;exCur[N+1]=N;exDfs(1,N,0,0,0,L0,0);
if(exFound&&verify(exBest)){printOrder(exBest);ZR 0;}}edfOrder(start);start[0]=N;start[N+1]=N;if(N<=20){ZS ZI dpo[SZ+2];
if(dpMinCost(dpo)){dpo[0]=N;dpo[N+1]=N;memcpy(start,dpo,sizeof(dpo));}}for(i=0;i<N;i++) byLo[i]=i;qsort(byLo,(size_t)N,sizeof(ZI),cmpLo);setState(start);costDescent(0.4);{
ZS ZI alt[SZ+2];ll c1=curCost;copyOrder(start,ZQ);smithOrder(alt);alt[0]=N;alt[N+1]=N;setState(alt);costDescent(0.6);if(curCost>=c1) setState(start);}if(curCost>Bud){
db_ slice=cmSlice,tc=tl-0.1;for(i=1;i<(1<<KW);i++){segPc[i]=(unsigned char)(segPc[i>>1]+(i & 1));segLow[i]=(unsigned char)((i & 1)?0:segLow[i>>1]+1);}costMode=1;segDescent(tc);
if(curCost>Bud){costDescent(tc);segDescent(tc);}refreshF();haveBest=0;noteBest();while(curCost>Bud&&elapsed()<tc){db_ t0=elapsed(),t1=t0+slice<tc?t0+slice:tc;scale=calibrate();
anneal(t0,t1,scale*cmT0,scale*cmT1);if(curCost>Bud){setState(bestPerm);costDescent(tc);segDescent(tc);noteBest();}slice*=cmGrow;}costMode=0;copyOrder(start,ZQ);setState(start);}
if(curCost<=Bud){copyOrder(safe,ZQ);haveSafe=1;}if(haveSafe){haveBest=0;noteBest();scale=calibrate();tNow=elapsed();if(bsOn<0){ZI x,y;db_ c=0;
for(x=0;x<N;x++) for(y=x+1;y<N;y++) if(getBit(reach[x],y)||getBit(reach[y],x)||hi[x]<lo[y]||hi[y]<lo[x]) c+=1;ordShare=N>1?c/(0.5*N*(N-1)):0;bsOn=N>=minNB&&ordShare>=bsOrdThr;}
if(tl-tNow<0.5){anneal(tNow,tl,scale*cTB0,scale*cT1);} else if(N<minNB){ZI runs=N<=30?6:2,r;for(r=0;r<runs;r++){db_ a=tNow+(tl-tNow)*r/runs,b=tNow+(tl-tNow)*(r+1)/runs;
if(r>0) setState(bestPerm);anneal(a,b,scale*cT0,scale*cT1);}} else {db_ t0m=scale*cT0,t1m=scale*cT1m;if(useDual&&usePen&&preAP){db_ gs=0;ZI x,y;
for(x=0;x<N;x++){u32 m=0;for(y=0;y<N;y++) if(getBit(canF[x],y)&&(W[x*SZ+y]>>12)>m) m=W[x*SZ+y]>>12;gs+=(db_)m;}buildPen();muD=kapP*gMu;
assignDuals(1.0/((db_)Qsum+gEst*gs+1e-9));if(rcG<0){ZS db_ bo[SZ],bi[SZ];db_ lam=1.0/((db_)Qsum+gEst*gs+1e-9),vLo=1e300,vHi=-1e300,so=0,qo=0,si=0,qi=0,d;
for(x=0;x<N;x++){bo[x]=-1e300;bi[x]=-1e300;}for(x=0;x<N;x++) for(y=0;y<N;y++) if(x!=y){db_ v=arcValue(W[x*SZ+y],lam);if(v<vLo) vLo=v;if(v>vHi) vHi=v;if(v>bo[x]) bo[x]=v;
if(v>bi[y]) bi[y]=v;}for(x=0;x<N;x++){so+=bo[x];qo+=bo[x]*bo[x];si+=bi[x];qi+=bi[x]*bi[x];}qo=qo/N-so*so/N/N;qi=qi/N-si*si/N/N;
d=sqrt(qo>qi?(qo>0?qo:0):(qi>0?qi:0))/(vHi-vLo+1e-300);rcG=d>rcThr;}}tNow=elapsed();if(fracP>0) anneal(tNow,tNow+(tl-tNow)*fracP,scale*cT0,scale*cT1);if(fracP>0){ZI k,calls=0;
for(k=0;k<NBIN;k++) calls+=aN[k];if(calls>=minCalls){db_ lr=log(cT1/cT0);fitAcc();t1m=scale*cT0*exp(lr*progAt(aEnd));if(t1m<scale*cT1) t1m=scale*cT1;
if(t1m>scale*t1Max) t1m=scale*t1Max;t0m=scale*cT0*exp(lr*progAt(aStart));if(t0m<scale*t0Min) t0m=scale*t0Min;if(t0m<2.0*t1m) t0m=2.0*t1m;}}setState(bestPerm);if(useDual&&usePen){
if(!preAP) buildPen();priceLocations(0.8);muD=kapP*gMu;assignDuals(1.0/((db_)(Qsum+gRef)+1e-9));}{db_ ta,tq;setState(safe);ta=elapsed();tq=tl-(tl-ta)*(qFr+(bsOn?bsFrac:0.0));
collect=1;anneal(ta,tq,t0m,t1m);collect=2;setState(bestPerm);if(bsOn){bsPolish(tq+(tl-ta)*bsFrac);setState(bestPerm);anneal(elapsed(),tl-bsRes*tl,t1m,t1m*qRat);setState(bestPerm);
bsPolish(tl);} else
anneal(elapsed(),tl,t1m,t1m*qRat);}}}if(haveSafe&&haveBest&&N>=40){const db_ end=tl+0.08;setState(bestPerm);db_ now=elapsed();
if(now<tl-0.10) anneal(now,tl,scale*0.04,scale*0.004);setState(bestPerm);invBe=invB;combineOrders(end);for(ZI pass=0;elapsed()<end;pass++){ZI n=14+3*(pass%5);setState(bestPerm);
ZI start=1+rnd32((u32)rng(),N-n+1);db_ slice=elapsed()+0.001;refineWindow(start,n,slice<end?slice:end);}}if(haveBest&&haveSafe&&N>10){db_ end=tl+0.112;if(N<=BN){
setState(bestPerm);refineWindow(1,N,end);} else groupSearch(end);}if(haveBest&&verify(bestPerm)) printOrder(bestPerm);else if(haveSafe) printOrder(safe);
else printOrder(haveBest?bestPerm:start);ZR 0;}
