/* CF 2291A. See tools/solution_dev.cpp. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>
#ifdef __SSE2__
#include <emmintrin.h>
#endif
#define e double
#define j static
#define r return
#define a int
#define K continue
#define ak unsigned
#define D float
#define S sizeof
#define L const
#define W while
#define bg inline
#define aQ memcpy
#define A void
#define Q size_t
#define ai break
#define V else
typedef long long v;typedef ak long long af;typedef ak a C;
#define b5(kg) memset((kg),0,S(kg))
#define fD (16+4)
j a gy;j a k9=8,ht=4;
#define oT 4.76
#define ka 2.68
j a g,da;j v cL,aI,a2;j a ah[512],am[512],gO[512];j C G[512*512];j a Z[512],R[512];j a br[512],bm[512];j a hh[5008],hi[5008];
j a ab[512+1],aT[5008],Y[512+1],be[5008];j af bz[512][8],gU[512][8];j af dF[512][8];j a gE[512];j clock_t kJ;
#ifdef _WIN64
typedef struct {ak long Z,R;} fG;
extern A *oP(A) __asm__("GetCurrentProcess");
extern a oQ(A *, fG *, fG *, fG *, fG *) __asm__("GetProcessTimes");
#endif
j e ay(A){e y;y=(e)(clock()-kJ)/CLOCKS_PER_SEC;
#ifdef _WIN64
{fG q,o,m,x;if(oQ(oP(),&q,&o,&m,&x)){e w=(((e)m.R+(e)x.R)*4294967296.0+(e)m.Z+(e)x.Z)*1e-7;r w>y-ka?w:y-ka;}}
#endif
r y;}j af ew=0x9E3779B97F4A7C15ULL;j bg af bF(A){ew ^= ew>>12;ew ^= ew<<25;ew ^= ew>>27;r ew*0x2545F4914F6CDD1DULL;}
j bg a aY(C F,a k){r (a)(((af)F*(af)(C)k)>>32);}j a ju(af d){a w=0;W(d){d&=d-1;w++;} r w;}
j bg a aF(L af *o,a b){r (a)((o[b>>6]>>(b & 63)) & 1ULL);}j bg A hX(af *o,a b){o[b>>6]|=1ULL<<(b & 63);}j char *bo;
j Q e6,a5;j A om(A){Q a3=(Q)1<<22,k=0;bo=(char *)malloc(a3+1);for(;;){Q nK=fread(bo+k,1,a3-k,stdin);k+=nK;if(k<a3) ai;
a3 <<= 1;bo=(char *)realloc(bo,a3+1);}bo[k]=0;e6=k;a5=0;}
j bg A mh(A) { W (a5 < e6 && (ak char)bo[a5] <= ' ') a5++; }
j v cC(A){v s=0;mh();
	W (a5 < e6 && bo[a5] >= '0' && bo[a5] <= '9') s = s * 10 + (bo[a5++] - '0');
r s;}j a jB(A){a s=0;mh();
	W (a5 < e6 && bo[a5] >= '0' && bo[a5] <= '9') s = s * 10 + (bo[a5++] - '0');
s*=1000;
	if (a5 < e6 && bo[a5] == '.') {
a hC=100;a5++;
	W (a5 < e6 && bo[a5] >= '0' && bo[a5] <= '9') {
	s += (bo[a5++] - '0') * hC;
hC/=10;}}r s;}j A on(A){a b,f;om();g=(a)cC();cL=cC();aI=cC();a2=0;for(b=0;b<g;b++){a2+=jB();
ah[b]=(a)cC();am[b]=(a)cC();gO[b]=(a)cC();}for(b=0;b<g;b++) for(f=0;f<g;f++) G[b*512+f]=(C)jB()<<12;
for(b=0;b<g;b++) for(f=0;f<g;f++) G[b*512+f]|=(C)jB();da=(a)cC();if(da>5008-8) da=5008-8;for(b=0;b<da;b++){hh[b]=(a)cC()-1;hi[b]=(a)cC()-1;}
for(b=0;b<g;b++){br[b]=(a)cC();bm[b]=(a)cC();}free(bo);}j A oc(A){
j a b1[512+1],et[5008],eX[512+1],i5[512],gx[512],k7[512],hu[5008],hv[5008];a b,c,y,lU=0,hQ=0,fd=0;for(b=0;b<da;b++) b1[hh[b]+1]++;for(b=0;b<g;b++) b1[b+1]+=b1[b];
aQ(eX,b1,S(b1));for(b=0;b<da;b++) et[eX[hh[b]]++]=hi[b];for(b=0;b<da;b++) i5[hi[b]]++;for(b=0;b<g;b++) if(!i5[b]) gx[hQ++]=b;W(lU<hQ){a x=gx[lU++];
k7[x]=1;for(c=b1[x];c<b1[x+1];c++) if(--i5[et[c]]==0) gx[hQ++]=et[c];}for(b=0;b<g;b++) if(!k7[b]) gx[hQ++]=b;aQ(gE,gx,S(a)*(Q)g);
for(c=g-1;c>=0;c--){a x=gE[c],n;for(n=b1[x];n<b1[x+1];n++){a s=et[n];for(y=0;y<8;y++) bz[x][y]|=bz[s][y];hX(bz[x],s);}}
for(b=0;b<g;b++){a s;for(s=0;s<g;s++) if(aF(bz[b],s)) hX(gU[s],b);}for(b=0;b<g;b++){af jY[8];a n;b5(jY);
for(n=b1[b];n<b1[b+1];n++) for(y=0;y<8;y++) jY[y]|=bz[et[n]][y];for(n=b1[b];n<b1[b+1];n++) if(!aF(jY,et[n])){hu[fd]=b;hv[fd]=et[n];fd++;}}b5(ab);b5(Y);
for(b=0;b<fd;b++){ab[hu[b]+1]++;Y[hv[b]+1]++;}for(b=0;b<g;b++){ab[b+1]+=ab[b];Y[b+1]+=Y[b];}aQ(eX,ab,S(ab));
for(b=0;b<fd;b++) aT[eX[hu[b]]++]=hv[b];aQ(eX,Y,S(Y));for(b=0;b<fd;b++) be[eX[hv[b]]++]=hu[b];for(b=0;b<g;b++){a fg=0,aa=0;
for(y=0;y<8;y++){fg+=ju(gU[b][y]);aa+=ju(bz[b][y]);}Z[b]=br[b]>fg+1?br[b]:fg+1;R[b]=bm[b]<g-aa?bm[b]:g-aa;}for(c=0;c<g;c++){a x=gE[c],n;
for(n=ab[x];n<ab[x+1];n++) if(Z[aT[n]]<Z[x]+1) Z[aT[n]]=Z[x]+1;}for(c=g-1;c>=0;c--){a x=gE[c],n;
for(n=ab[x];n<ab[x+1];n++) if(R[x]>R[aT[n]]-1) R[x]=R[aT[n]]-1;}for(b=0;b<g;b++){a p;for(p=0;p<g;p++){a q,o,bX=1;if(p==b||aF(bz[p],b)) K;
for(y=0;y<8&&bX;y++) if(bz[b][y] & gU[p][y]) bX=0;if(!bX) K;q=Z[b]>Z[p]-1?Z[b]:Z[p]-1;o=R[b]<R[p]-1?R[b]:R[p]-1;if(q<=o) hX(dF[b],p);}}}
j a l[512+2];j a E[512+1];j e U[512+2],T[512+2];j e aN[512+1],ax[512+1];j a at[512+2],au[512+2];j D J[512*512],d5[512*512];
j D I[512+2];j a hy=-1;j v bC,ef,aR,dk;j e eg,bw,bc,b2,dL;j e bN=1.0;j e jm=0.03,lm=200.0;
j a ff,gi;j a bT;j a aD[512+2];j e cs;j a dl;j a d4[512+2];j D h3[512+2];
j e hx[4096];j a dI[512+1][fD],dG[512+1][fD],cS[512+1],cR[512+1];j D dJ[512+1][fD],dH[512+1][fD];
j A cw(L a *i,v *aV,v *aU,v *aP){v ar=0,n=0,w=0,aH=cL;a m;for(m=1;m<=g;m++){a d=i[m];w+=(v)am[d]*aH+(v)gO[d]*ah[d];aH+=ah[d];
if(m>1){C y=G[i[m-1]*512+d];ar+=(v)(y>>12);n+=(v)(y & 4095);}}*aV=ar;*aU=n;*aP=w;}j e cV(v aV,v aU,v aP){
r log((e)(a2+aV)+1e-9)-(e)aP*bw-2e-6*(e)aU;}j bg e b8(C mR,e aB){r (mR>>12)*aB-2e-6*(mR&4095);}
j e gn[512],e7[512];j a fW;j A nF(e aB){e jU=0,mo=0,km=0;
for(a d=0;d<g;d++) for(a p=0;p<g;p++) if(d!=p){e s=b8(G[d*512+p],aB);gn[d]+=s;e7[p]+=s;jU+=s;mo+=s*s;}e ir=jU/(g*(g-1));
for(a d=0;d<g;d++){e bP=gn[d]/(g-1)-ir;e i4=e7[d]/(g-1)-ir;km+=bP*bP+i4*i4;gn[d]=0.8*bP;e7[d]=0.8*i4;}
e gB=mo-jU*ir;fW=gB>0&&km*(g-1)>0.16*gB;}j A iN(A){a d,p,i;if(bT){if(hy!=0){b5(J);b5(d5);hy=0;}
for(i=0;i<=g;i++) I[i]=0;r;}{e aW=1.0/((e)(a2+bC)+1e-9);dk=bC;hy=1;for(d=0;d<g;d++){L C *y=G+d*512;D *bd=J+d*512;if(fW){
e bP=gn[d];for(p=0;p<g;p++)bd[p]=(D)(b8(y[p],aW)-bP-e7[p]);bd[g]=d5[g*512+d]=(D)-bP;J[g*512+d]=d5[d*512+g]=(D)-e7[d];
}V for(p=0;p<g;p++) bd[p]=(D)(b8(y[p],aW));}for(d=0;d<g;d+=16) for(p=0;p<g;p+=16){a oR=d+16<g?d+16:g,oS=p+16<g?p+16:g,x,s;
for(x=d;x<oR;x++) for(s=p;s<oS;s++) d5[s*512+x]=J[x*512+s];}}for(i=0;i<=g;i++) I[i]=J[l[i]*512+l[i+1]];}j bg a lf(A){e B=(e)(bC-dk);
if(B<0) B=-B;r B>0.01*((e)(a2+dk)+1.0);}j A gz(A){eg=bT?-(e)aR*bw:cV(bC,ef,aR);
b2=bT?1e300:(e)(aI-aR);}j A lL(A);j A d9(a q,a o);j A aG(L a *bY){a i;l[0]=g;l[g+1]=g;
U[0]=0;T[0]=0;for(i=1;i<=g;i++){a d=bY[i];l[i]=d;E[d]=i;U[i]=U[i-1]+ah[d];T[i]=T[i-1]+am[d];at[i]=i-br[d];au[i]=bm[d]-i;}
cw(l,&bC,&ef,&aR);if(bT||hy!=1||lf()) iN();V for(i=0;i<=g;i++) I[i]=J[l[i]*512+l[i+1]];bc=bw*bN;gz();lL();
d9(1,g);}j A bS(a *mG,L a *nJ){aQ(mG,nJ,(g+2)*S(*mG));}j bg A cU(A){if(b2<0) r;
if(!dl||eg>cs){dl=1;cs=eg;bS(aD,l);}}j a bl,bu,cx;j a bM[512+1],bD[512+1];j A lN(a x){
a n,M=g+1,q=g;for(n=ab[x];n<ab[x+1];n++){a z=aT[n],t=E[z];if(t<M){M=t;q=z;}}bM[x]=q;}j A lM(a y){a n,ag=0,q=g+1;
for(n=Y[y];n<Y[y+1];n++){a z=be[n],t=E[z];if(t>ag){ag=t;q=z;}}bD[y]=q;}j A lL(A){a d;E[g]=g+1;E[g+1]=0;
for(d=0;d<g;d++){lN(d);lM(d);}}j bg A jx(a s){a c=E[s],n;for(n=Y[s];n<Y[s+1];n++){a x=be[n];if(c<E[bM[x]]) bM[x]=s;}
for(n=ab[s];n<ab[s+1];n++){a y=aT[n];if(bD[y]==s) lM(y);}}j bg A jy(a s){a c=E[s],n;
for(n=ab[s];n<ab[s+1];n++){a y=aT[n];if(c>E[bD[y]]) bD[y]=s;}for(n=Y[s];n<Y[s+1];n++){a x=be[n];if(bM[x]==s) lN(x);}}
j a mM(a b,a f,a m){a aX=f-b+1,az=m-f,i,n;if(bu){for(i=b;i<=f;i++) if(au[i]<az) r 0;for(i=f+1;i<=m;i++) if(at[i]<aX) r 0;}
if(!bl) r 1;if(aX<=az){for(i=b;i<=f;i++){a x=l[i],M=E[bM[x]];if(M>m) K;if(M>f) r 0;
for(n=ab[x];n<ab[x+1];n++){a t=E[aT[n]];if(t>f&&t<=m) r 0;}}} V {for(i=f+1;i<=m;i++){a s=l[i],ag=E[bD[s]];if(ag<b) K;if(ag<=f) r 0;
for(n=Y[s];n<Y[s+1];n++){a t=E[be[n]];if(t>=b&&t<=f) r 0;}}}r 1;}j A gV(a b,a f,a m){a aX=f-b+1,az=m-f,i;if(aX<=az){
aQ(d4,l+b,S(a)*(Q)aX);memmove(l+b,l+f+1,S(a)*(Q)az);aQ(l+b+az,d4,S(a)*(Q)aX);} V {
aQ(d4,l+f+1,S(a)*(Q)az);memmove(l+b+az,l+b,S(a)*(Q)aX);aQ(l+b,d4,S(a)*(Q)az);}for(i=b;i<=m;i++){
a d=l[i];E[d]=i;U[i]=U[i-1]+aN[d];T[i]=T[i-1]+ax[d];at[i]=i-br[d];au[i]=bm[d]-i;}if(bu) d9(b,m);if(bl){a H=b+az;
if(az<=aX){for(i=b;i<H;i++) jx(l[i]);}V {for(i=H;i<=m;i++) jy(l[i]);}}}j A kO(a b,a f,a m,e P){
a q=l[b-1],o=l[b],w=l[f],B=l[f+1],n=l[m],M=l[m+1];a aX=f-b+1,az=m-f;C cK=G[q*512+o]+G[w*512+B]+G[n*512+M],co=G[q*512+B]+G[n*512+o]+G[w*512+M];
if(aX>1) aQ(h3,I+b,S(D)*(Q)(aX-1));if(az>1) memmove(I+b,I+f+1,S(D)*(Q)(az-1));
if(aX>1) aQ(I+b+az,h3,S(D)*(Q)(aX-1));I[b-1]=J[q*512+B];I[b+az-1]=J[n*512+o];I[m]=J[w*512+M];gV(b,f,m);
bC+=(v)(co>>12)-(v)(cK>>12);ef+=(v)(co & 4095)-(v)(cK & 4095);aR+=(v)P;gz();cU();}j bg a kd(e B){if(B>=0) r 1;
r B>dL*hx[bF()>>52];}j a h5(a b,a f,a m){e mX=U[f]-U[b-1],m0=T[f]-T[b-1],mY=U[m]-U[f],m1=T[m]-T[f];
e P=mY*m0-mX*m1,B;if(P>0){ff++;if(P>b2){gi++;r 0;}}B=(e)J[l[b-1]*512+l[f+1]]+(e)J[l[m]*512+l[b]]+(e)J[l[f]*512+l[m+1]]
- (e)I[b-1]-(e)I[f]-(e)I[m]-P*bc;if(!kd(B)) r 0;if(!mM(b,f,m)) r 0;kO(b,f,m,P);r 1;}
j A h0(a q,a o,e P){a d=l[q],p=l[o],fB=l[q-1],ib=l[q+1],ic=l[o-1],id=l[o+1],i;C cK=G[fB*512+d]+G[d*512+ib]+G[ic*512+p]+G[p*512+id];
C co=G[fB*512+p]+G[p*512+ib]+G[ic*512+d]+G[d*512+id];e nB=aN[p]-aN[d],nC=ax[p]-ax[d];l[q]=p;l[o]=d;E[p]=q;E[d]=o;if(bl){jx(p);jy(d);}
I[q-1]=J[fB*512+p];I[q]=J[p*512+ib];I[o-1]=J[ic*512+d];I[o]=J[d*512+id];for(i=q;i<o;i++){U[i]+=nB;T[i]+=nC;}
at[q]=q-br[p];au[q]=bm[p]-q;at[o]=o-br[d];au[o]=bm[d]-o;if(bu){d9(q,q);d9(o,o);}
bC+=(v)(co>>12)-(v)(cK>>12);ef+=(v)(co & 4095)-(v)(cK & 4095);aR+=(v)P;b2-=P;}j A kP(a q,a o,e P){h0(q,o,P);gz();cU();}
j a oK(a q,a o){a d,p,dj;e l6,l9,P,B;if(q>o){a c=q;q=o;o=c;}if(q==o) r 0;if(o==q+1) r h5(q,q,o);d=l[q];p=l[o];dj=o-q;
if(au[q]<dj||at[o]<dj) r 0;if(bl&&(E[bM[d]]<=o||E[bD[p]]>=q)) r 0;l6=U[o-1]-U[q];l9=T[o-1]-T[q];
P=(ax[d]-ax[p])*l6+(aN[p]-aN[d])*l9+aN[p]*ax[d]-aN[d]*ax[p];if(P>0){ff++;if(P>b2){gi++;r 0;}}
B=(e)J[l[q-1]*512+p]+(e)J[p*512+l[q+1]]+(e)J[l[o-1]*512+d]+(e)J[d*512+l[o+1]]
- (e)I[q-1]-(e)I[q]-(e)I[o-1]-(e)I[o]-P*bc;if(!kd(B)) r 0;kP(q,o,P);r 1;}
#define b6(k)
j a ix[512/16+2],iw[512/16+2];j a oO=48;j e nU=1.5;j A d9(a q,a o){a c,x;for(c=q>>4;c<=o>>4;c++){
a h7=c<<4,jX=h7+15,bE=1<<30,jl=1<<30;if(h7<1) h7=1;if(jX>g) jX=g;for(x=h7;x<=jX;x++){if(au[x]<bE) bE=au[x];if(at[x]<jl) jl=at[x];}ix[c]=bE;iw[c]=jl;}}
j a hB(L a *s,L a *fR,a q,a o){a H=1<<30,c;if(o-q<24){for(c=q;c<=o;c++) if(s[c]<H) H=s[c];b6((o-q+2)>>1);r H;}{a eK=(q+15)>>4,fP=(o+1)>>4;
for(c=q;c<(eK<<4);c++) if(s[c]<H) H=s[c];for(c=eK;c<fP;c++) if(fR[c]<H) H=fR[c];for(c=fP<<4;c<=o;c++) if(s[c]<H) H=s[c];b6(8+((fP-eK)>>1));}r H;}
j a dZ,d0,fu,eH,d6,eS,ec,in,iB,fV,jA,hR,oj;j e jb=0;j a nV(a i,a t,a *nP,a *nM){a c9=t-1-i,bp=g,bn=1,c,n;
if(bu){if(at[t]<c9) bp=t-1;if(au[i]<c9) bn=i+1;}if(bl){if(E[bD[l[t]]]>i) bp=t-1;if(E[bM[l[i]]]<t) bn=i+1;}if(bp<t&&bn>i) r 0;for(c=i+1;c<t;c++){
if(bu){if(t-1+au[c]<bp) bp=t-1+au[c];if(i+1-at[c]>bn) bn=i+1-at[c];}if(bl){a x=l[c],M=E[bM[x]],ag=E[bD[x]];if(M<=bp){
if(M<t){M=g+1;for(n=ab[x];n<ab[x+1];n++){a u=E[aT[n]];if(u>=t&&u<M) M=u;}}if(M-1<bp) bp=M-1;}if(ag>=bn){
if(ag>i){ag=0;for(n=Y[x];n<Y[x+1];n++){a u=E[be[n]];if(u<=i&&u>ag) ag=u;}}if(ag+1>bn) bn=ag+1;}}if(bp<t&&bn>i){b6(c-i);r 0;}}b6(c9);if(bu){
for(c=t;c<=bp&&at[c]>=c9;c++){}b6(c-t);bp=c-1;for(c=i;c>=bn&&au[c]>=c9;c--){}b6(i-c);bn=c+1;if(bp<t&&bn>i) r 0;}*nP=bp;*nM=bn;r 1;}
j A l0(A){in=d0-1+hB(au,ix,dZ+1,d0-1);iB=dZ+1-hB(at,iw,dZ+1,d0-1);fV=1;}j bg a n2(a m){W(eH<m){a c=eH+1;
if(d6) r 0;b6(1);hR++;if(bu&&at[c]<fu){d6=1;r 0;}if(bl){a y=l[c],ag=E[bD[y]],n;if(ag>dZ){if(ag<d0){d6=1;r 0;}
for(n=Y[y];n<Y[y+1];n++){a u=E[be[n]];if(u>dZ&&u<d0){d6=1;r 0;}}}}eH=c;}if(bu){if(!fV) l0();if(m>in) r 0;}r 1;}
j bg a n4(a b){W(eS>b){a c=eS-1;if(ec) r 0;b6(1);hR++;if(bu&&au[c]<fu){ec=1;r 0;}if(bl){a s=l[c],M=E[bM[s]],n;
if(M<d0){if(M>dZ){ec=1;r 0;}for(n=ab[s];n<ab[s+1];n++){a u=E[aT[n]];if(u>dZ&&u<d0){ec=1;r 0;}}}}eS=c;}
if(bu){if(!fV) l0();if(b<iB) r 0;}r 1;}j a dD,dE,gY,gW,d8,eJ,gG,gH;j a fK[512+2],fL[512+2],g0[512+2],gZ[512+2];
j a nT(a i,a t){a fa=t,e9=i-1,n;dD=i;dE=t;if(bu){if(i-au[t]>fa) fa=i-au[t];if(t-1+at[i]<e9) e9=t-1+at[i];}if(bl){a p=l[t],d=l[i];
if(E[bM[p]]<=i){a ag=0;for(n=ab[p];n<ab[p+1];n++){a u=E[aT[n]];if(u<=i&&u>ag) ag=u;} if(ag>fa) fa=ag;}
if(E[bD[d]]>=t){a M=g+1;for(n=Y[d];n<Y[d+1];n++){a u=E[be[n]];if(u>=t&&u<M) M=u;} if(M-1<e9) e9=M-1;}}if(fa>e9) r 0;
gY=fa;gW=e9;d8=t-1;eJ=i+1;gG=t-1;gH=i+1;fK[t-1]=0;fL[i+1]=1<<30;g0[t-1]=1<<30;gZ[i+1]=1<<30;r 1;}j bg a n3(a f){a n;if(f<gY||f>gW) r 0;
if(bl){if(d8<f&&eJ>f+1){if(fK[d8]>f||fL[eJ]<=f) r 0;if(f-d8<=eJ-f-1){W(d8<f){a c=++d8,u=fK[c-1],x=l[c];
if(E[bM[x]]<=dD) for(n=ab[x];n<ab[x+1];n++){a y=E[aT[n]];if(y<=dD&&y>u) u=y;}fK[c]=u;b6(1);if(u>f) r 0;}} V {W(eJ>f+1){
a c=--eJ,H=fL[c+1],s=l[c];if(E[bD[s]]>=dE) for(n=Y[s];n<Y[s+1];n++){a y=E[be[n]];if(y>=dE&&y<H) H=y;}fL[c]=H;b6(1);if(H<=f) r 0;}}}
if(d8>=f){if(fK[f]>f) r 0;}V if(fL[f+1]<=f) r 0;}if(bu){if(dD-dE>=oO) r hB(au,ix,dE,f)>=dD-f&&hB(at,iw,f+1,dD)>=f-dE+1;
if(g0[gG<f?gG:f]<dD-f||gZ[gH>f+1?gH:f+1]<f-dE+1) r 0;W(gG<f){a c=++gG,H=g0[c-1];if(au[c]<H) H=au[c];g0[c]=H;b6(1);if(H<dD-f) r 0;}
W(gH>f+1){a c=--gH,H=gZ[c+1];if(at[c]<H) H=at[c];gZ[c]=H;b6(1);if(H<f-dE+1) r 0;}}r 1;}
#define cp (2*fD+16)
j a ca[cp],bK[cp],cb[cp],g6[cp];j e bJ[cp],bI[cp],eT[cp];j D de[cp],df[cp],dg[cp];j a hZ[512+2],mq[512+2],ez;
#define gR(m6,fP){ a cq=(m6),cr=(fP),eB=l[cq],eD=l[cr],dj=cr-cq;\
if((!bu||(au[cq]>=dj&&at[cr]>=dj))&&(!bl||(E[bM[eB]]>cr&&E[bD[eD]]<cq))){ \
e P=(ax[eB]-ax[eD])*(U[cr-1]-U[cq])+(aN[eD]-aN[eB])*(T[cr-1]-T[cq])+aN[eD]*ax[eB]-aN[eB]*ax[eD];\
ca[k]=cq;bK[k]=-1;cb[k]=cr;bI[k]=P;\
bJ[k]=(e)J[l[cq-1]*512+eD]+(e)J[eD*512+l[cq+1]]+(e)J[l[cr-1]*512+eB]+(e)J[eB*512+l[cr+1]] \
- (e)I[cq-1]-(e)I[cq]-(e)I[cr-1]-(e)I[cr]-P*bc;k++;} }
#define nh 0.1
j a fS;j a hP(a k,a ac,a ad,a q){a an=ac+q-1,aC=ad+q-1,B=ad-ac,c,n;e ii,ik,ih,ij,fE,fF,P;if(ac<1||aC>g||ad<an+2||k>=cp) r k;
for(c=0;c<q;c++){a x=l[ac+c],s=l[ad+c];if(au[ac+c]<B||at[ad+c]<B) r k;if(bl){
if(E[bM[x]]<=aC) for(n=ab[x];n<ab[x+1];n++){a u=E[aT[n]];if(u>an&&u<=aC) r k;}
if(E[bD[s]]>=ac) for(n=Y[s];n<Y[s+1];n++){a u=E[be[n]];if(u>=ac&&u<ad) r k;}}}
ii=U[an]-U[ac-1];ik=T[an]-T[ac-1];ih=U[aC]-U[ad-1];ij=T[aC]-T[ad-1];fE=U[ad-1]-U[an];fF=T[ad-1]-T[an];
P=(ik-ij)*fE+(ih-ii)*fF+ih*ik-ii*ij;ca[k]=ac;bK[k]=-4;cb[k]=ad;g6[k]=q;bI[k]=P;
bJ[k]=(e)J[l[ac-1]*512+l[ad]]+(e)J[l[aC]*512+l[an+1]]+(e)J[l[ad-1]*512+l[ac]]+(e)J[l[an]*512+l[aC+1]]
- (e)I[ac-1]-(e)I[an]-(e)I[ad-1]-(e)I[aC]-P*bc;r k+1;}j a hF[512+1],hE[512+1];j a k5=4,k6=2;j a eL=24;
#define gN(k,dq){ aL=(k);d7=cM=0;if(fx!=1){ a ej=(dq);if(ej>(k)) ej=(k);aL=k5<ej ? k5 : ej;d7=ej;cM=ej+k6<(k) ? ej+k6 : (k);} }
#define gM for(F=0;F<2;F++) for(c=F ? d7 : 0;c<(F ? cM : aL);c++)
j bg a h9(L D *s,a q,a o,a cZ){L D *y=s+q;a k=o-q+1,b,m=-1;D hD=1e30f;
#ifdef __SSE2__
if(k>=8){__m128 H=_mm_loadu_ps(y);for(b=4;b+4<=k;b+=4) H=_mm_min_ps(H,_mm_loadu_ps(y+b));H=_mm_min_ps(H,_mm_loadu_ps(y+k-4));H=_mm_min_ps(H,_mm_shuffle_ps(H,H,0x4E));
H=_mm_min_ps(H,_mm_shuffle_ps(H,H,0x11));a c4=cZ?-4:4;for(b=cZ?k-4:0;b>=0&&b+4<=k;b+=c4){ak u=(ak)_mm_movemask_ps(_mm_cmpeq_ps(_mm_loadu_ps(y+b),H));
if(u) r q+b+(cZ?31-__builtin_clz(u):__builtin_ctz(u));}hD=_mm_cvtss_f32(H);for(b+=cZ?3:0;b>=0&&b<k;b+=cZ?-1:1)
if(y[b]==hD) r q+b;}
#endif
for(a h=0;h<k;h++){b=cZ?k-1-h:h;if(y[b]<hD){hD=y[b];m=q+b;}}r m;}j a l1(a d,a p,e dz,a fx){a i=E[d],t=E[p],k=0,c,F,aL,d7,cM;
e as;if(t==i+1) r 0;ez++;if(t>i+1){a o=l[i+1],w=l[t-1],ci=cR[o],ap=cS[w];
e fE=U[t-1]-U[i],fF=T[t-1]-T[i],jq=U[t-1],jw=T[t-1],jo=U[i],jv=T[i];L D *e5=d5+o*512,*fk=J+w*512,*mP=dH[o],*gI=dJ[w];
L a *gc=dG[o],*nR=dI[w];if(cx){dZ=i;d0=t;fu=t-1-i;hR=0;jA=nU*(e)fu*(e)fu>jb||(++oj & 31)==0;
if(jA){eH=t-1;eS=i+1;d6=0;ec=0;fV=0;}V {a bp=g,bn=1;if(!nV(i,t,&bp,&bn)){ci=0;ap=0;bp=t-1;bn=i+1;}
eH=bp;eS=bn;d6=1;ec=1;fV=1;in=g+1;iB=0;}}as=dz-(e)I[i]-(e)I[t-1];
#define gP(nQ,gJ,gK){ a en=(nQ);if(hZ[en]!=ez&&(!cx||n2(en))){ e P=(U[en]-jq)*fF-fE*(T[en]-jw);hZ[en]=ez;\
{ D ba=(gJ),bb=(gK);ca[k]=i+1;bK[k]=t-1;cb[k]=en;bI[k]=P;de[k]=(D)dz;df[k]=ba;dg[k]=bb;\
bJ[k]=as+(e)ba+(e)bb-(e)I[en]-P*bc;k++;} } }
#define gQ(nN,gJ,gK){ a el=(nN);if(mq[el]!=ez&&(!cx||n4(el))){ e P=fE*(jv-T[el-1])-(jo-U[el-1])*fF;mq[el]=ez;\
{ D bj=(gJ),ba=(gK);ca[k]=el;bK[k]=i;cb[k]=t-1;bI[k]=P;de[k]=bj;df[k]=ba;dg[k]=(D)dz;\
bJ[k]=as+(e)bj+(e)ba-(e)I[el-1]-P*bc;k++;} } }
for(c=0;c<3&&t+c<=g;c++) gP(t+c,e5[l[t+c]],fk[l[t+c+1]])
for(c=0;c<3&&i-c>=1;c++) gQ(i-c,e5[l[i-c-1]],fk[l[i-c]])
if(cx&&d6&&ec&&eH<t&&eS>i){ci=0;ap=0;}V if(eL>0){a cP,aA=t+eL;if(aA>g) aA=g;cP=h9(I,t+3,aA,0);if(cP>=0) gP(cP,e5[l[cP]],fk[l[cP+1]])
aA=i-eL;if(aA<1) aA=1;cP=h9(I,aA-1,i-4,1)+1;if(cP>0) gQ(cP,e5[l[cP-1]],fk[l[cP]])}gN(ci,hE[o])
gM {a fp=E[gc[c]];if(fp>=t) gP(fp,mP[c],fk[l[fp+1]])
V if(fp<i) gQ(fp+1,mP[c],fk[l[fp+1]])}gN(ap,hF[w])
gM {a fq=E[nR[c]];if(fq>t) gP(fq-1,e5[l[fq-1]],gI[c])
V if(fq<=i) gQ(fq,e5[l[fq-1]],gI[c])}if(fx&&t>=i+3){gR(i+1,t) gR(i,t-1)}if(fx&&fS){a B=t-i-1,dd=au[i+1]>=B&&at[t]>=B,fT=au[i]>=B&&at[t-1]>=B;
if(dd | fT) for(c=2;c<=4;c++){if(dd) k=hP(k,i+1,t,c);if(fT) k=hP(k,i-c+1,t-c,c);}}if(cx&&jA) jb+=((e)hR*(e)fu-jb)*(1.0/64.0);} V {
a q=l[t-1],M=l[i+1],fg=cS[q],lt=cR[M];L D *gm=J+q*512,*f7=d5+M*512,*oM=dJ[q],*oN=dH[M];L a *dp=dI[q],*nS=dG[M];
e jq=U[t-1],jw=T[t-1],jo=U[i],jv=T[i];if(cx&&!nT(i,t)){fg=0;lt=0;gY=1;gW=0;}as=dz-(e)I[t-1]-(e)I[i];
#define eG(nO,gK,gJ){ a dn=(nO);if(hZ[dn]!=ez&&(!cx||n3(dn))){ e P=(jo-U[dn])*(T[dn]-jw)-(U[dn]-jq)*(jv-T[dn]);hZ[dn]=ez;\
{ D bj=(gK),bb=(gJ);ca[k]=t;bK[k]=dn;cb[k]=i;bI[k]=P;de[k]=bj;df[k]=(D)dz;dg[k]=bb;\
bJ[k]=as+(e)bj+(e)bb-(e)I[dn]-P*bc;k++;} } }
if(!cx||gY<=gW){for(c=0;c<3;c++){if(t+c<=i-1) eG(t+c,gm[l[t+c+1]],f7[l[t+c]])
if(i-1-c>=t) eG(i-1-c,gm[l[i-c]],f7[l[i-1-c]])}if(eL>0&&i-t>7){a cO,aA=t+eL;if(aA>i-4) aA=i-4;cO=h9(I,t+3,aA,0);
if(cO>=0) eG(cO,gm[l[cO+1]],f7[l[cO]])
aA=i-1-eL;if(aA<t+3) aA=t+3;cO=h9(I,aA,i-4,1);if(cO>=0) eG(cO,gm[l[cO+1]],f7[l[cO]])}gN(fg,hF[q])
gM {a f=E[dp[c]]-1;if(f>=t&&f<=i-1) eG(f,oM[c],f7[l[f]])}gN(lt,hE[M])
gM {a f=E[nS[c]];if(f>=t&&f<=i-1) eG(f,gm[l[f+1]],oN[c])}}if(fx&&i<g) gR(t,i+1)
if(fx&&t>1) gR(t-1,i)
if(fx&&fS){a B=i+1-t,dd=i<g&&au[t]>=B&&at[i+1]>=B,fT=t>1&&au[t-1]>=B&&at[i]>=B;
if(dd | fT) for(c=2;c<=4;c++){if(dd&&t+c-1<i) k=hP(k,t,i+1,c);if(fT&&i-c+1>t) k=hP(k,t-c,i-c+1,c);}}}r k;}j e i1[512+2],i2[512+2],hd[512+2],he[512+2],gb;
j a cg=0,h8=1;j D cX[512*512];j e la=1.0,gh=1.0;j a jZ=1,n7=1,lK=1;j e kZ=0.93;
j a fX(L A *q,L A *o);j A kw(A){j a bd[512];e *fC=(e *)malloc(S(e)*g*g);a q,o,w;if(!fC){jZ=0;r;}
for(q=0;q<g;q++) bd[q]=q;qsort(bd,(Q)g,S(a),fX);for(q=0;q<g;q++) for(w=0;w<g;w++){a x=bd[q],u=bd[w];
e B=(e)ah[x]*(e)am[u]-(e)ah[u]*(e)am[x];if(B<0) B=-B;if(n7&&w!=q){a mV=aF(gU[x],u)||R[u]<Z[x],mW=aF(bz[x],u)||Z[u]>R[x];
if(w>q?mV:mW) B=0;V if(w>q?mW:mV) B=1e30;}fC[q*g +w]=B;}for(q=0;q<g;q++){L e *ig=fC+q*g;cX[bd[q]*512+bd[q]]=0;for(o=q+1;o<g;o++){L e *j9=fC+o*g;
e aO=0;for(w=q+1;w<o;w++) aO+=ig[w]<j9[w]?ig[w]:j9[w];if(aO>1e30) aO=1e30;cX[bd[q]*512+bd[o]]=(D)(aO*bw);cX[bd[o]*512+bd[q]]=(D)((aO+ig[o])*bw);}}free(fC);}
j D gw[512][24];j A od(e ko){a k=g<24?g:24;for(a b=1;b<=g;b++){a d=l[b];D *aK=gw[d];e jd=1e50;
for(a c=0;c<k;c++)aK[c]=1e30f;a bq=E[bD[d]]+1,bA=E[bM[d]]-1;if(bq<Z[d])bq=Z[d];if(bA>R[d])bA=R[d];for(a m=1;m<=g;m++){e bd,i;
if(m>=b){bd=U[m]-U[b];i=T[m]-T[b];}V {bd=U[m-1]-U[b-1];i=T[m-1]-T[b-1];}e cn=(ax[d]*bd-aN[d]*i)*bw;
a ll=m<bq?bq-m:m>bA?m-bA:0;if(ll){e dj=ll/(e)g;cn+=8*dj*dj/g+0.08/g;}a c=(m-1)*k/g;if(cn<aK[c])aK[c]=(D)cn;
if(cn<jd)jd=cn;}for(a c=0;c<k;c++)aK[c]-=(D)jd;}j D cv[2][2][512][24];for(a cj=0;cj<2;cj++)
aQ(cv[0][cj],gw,S(gw));for(a c4=1;c4<=2;c4++){for(a cj=0;cj<2;cj++){D (*dX)[24]=cv[(c4-1) & 1][cj];
D (*a7)[24]=cv[c4 & 1][cj];for(a d=0;d<g;d++){D *aK=a7[d];for(a c=0;c<k;c++) aK[c]=1e25f;a dh=cj?cS[d]:cR[d];
for(a b=0;b<dh;b++){a p=cj?dI[d][b]:dG[d][b];a q=cj?d:p,o=cj?p:d;D nX=(D)(-b8(G[q*512+o],gb)-hd[q+1]-he[o+1]);
for(a c=0;c<k;c++){D cn=nX+dX[p][c]*bN;if(cn<aK[c]) aK[c]=cn;}}D a6=aK[0];for(a c=1;c<k;c++) if(aK[c]<a6) a6=aK[c];for(a c=0;c<k;c++)
aK[c]=gw[d][c]+(D)(0.6/bN)*(aK[c]-a6);}}}j e ga[512][24];e hV[24],hA[24],kn[24],mE=0.1/g;for(a c=0;c<k;c++) hV[c]=1;
for(a d=0;d<g;d++){e a6=1e90;for(a c=0;c<k;c++){e s=cv[0][0][d][c]+cv[0][1][d][c]-gw[d][c];ga[d][c]=s;if(s<a6) a6=s;}for(a c=0;c<k;c++)
ga[d][c]=exp(fmax(-45.,(a6-ga[d][c])/mE));}for(a dR=0;dR<48;dR++){memset(hA,0,S(hA));for(a d=0;d<g;d++){e aO=0;
for(a c=0;c<k;c++) aO+=ga[d][c]*hV[c];e e8=1/aO;for(a c=0;c<k;c++) hA[c]+=ga[d][c]*e8;}for(a c=0;c<k;c++){a nm=((c+1)*g+k-1)/k-(c*g+k-1)/k;
hV[c]=nm/hA[c];}}for(a c=0;c<k;c++) kn[c]=-mE*0.65*log(hV[c]);for(a d2=0;d2<2;d2++) for(a d=0;d<g;d++){D *aK=cv[0][d2][d];
e a6=1e90;for(a c=0;c<k;c++){aK[c]+=(D)kn[c];if(aK[c]<a6) a6=aK[c];}for(a c=0;c<k;c++) aK[c]-=(D)a6;}j D gd[2][512][24];
e jP=0.055/g;for(a d2=0;d2<2;d2++) for(a d=0;d<g;d++){D *i=gd[d2][d];e aO=0;for(a c=0;c<k;c++){
i[c]=(D)exp(fmax(-45.,-cv[0][d2][d][c]/jP));aO+=i[c];}for(a c=0;c<k;c++) i[c]/=(D)aO;}for(a d=0;d<g;d++) for(a p=d+1;p<g;p++){
D f1=1e30f,fN=1e30f;for(a c=0;c<k;c++){D s=cv[0][0][d][c]+cv[0][1][p][c];if(s<f1) f1=s;s=cv[0][0][p][c]+cv[0][1][d][c];if(s<fN) fN=s;}
e kb=0,eK=0;for(a c=0;c<k;c++){kb+=gd[0][d][c]*gd[1][p][c];eK+=gd[0][p][c]*gd[1][d][c];}f1=.45*f1 - .55*jP*log(k*kb+1e-40);
fN=.45*fN - .55*jP*log(k*eK+1e-40);e bO=cX[d*512+p],cZ=cX[p*512+d];e as=bO<cZ?bO:cZ;if(as<10){
cX[d*512+p]=(D)(bO+ko*(f1-as));cX[p*512+d]=(D)(cZ+ko*(fN-as));}}}j a gf=0;
j A i6(a *je,D *c6,a *aM,a a3,a p,D s){a c;if(*aM==a3&&s<=c6[a3-1]) r;c=*aM<a3?*aM:a3-1;
W(c>0&&c6[c-1]<s){c6[c]=c6[c-1];je[c]=je[c-1];c--;}c6[c]=s;je[c]=p;if(*aM<a3) (*aM)++;}j e c2[512+2],c3[512+2];j a eu=-1;
j bg __attribute__((always_inline)) A kv(a d,a hp,a bv){a *i3=bv?dG[d]:dI[d],*dq=bv?hE+d:hF+d;
a *dh=bv?cR+d:cS+d;D *j3=bv?dH[d]:dJ[d];L D *aK=(bv?d5:J)+d*512;if(hp){a k=0;for(a p=0;p<g;p++){
a q=bv?p:d,o=bv?d:p;if(!aF(dF[q],o))K;D s=aK[p];if(cg&&h8){a m=q*512+o;C y=G[m];
s=(D)(b8(y,gb)-gh*(e)cX[m]+hd[q+1]+he[o+1]);}i6(i3,j3,&k,k9,p,s);}*dq=k;}*dh=*dq;if(gf<=0||ht<=0)r;
a a6=E[d]-gf,iZ=E[d]+gf,k=0;if(a6<1)a6=1;if(iZ>g)iZ=g;D b4=-3e38f;for(a t=a6;t<=iZ;t++){a p=l[t],q=bv?p:d,o=bv?d:p;
D s=aK[p];if(s<=b4||p==d||!aF(dF[q],o))K;a c=0;W(c<*dq&&i3[c]!=p)c++;if(c<*dq)K;i6(i3+*dq,j3+*dq,&k,ht,p,s);
if(k==ht)b4=j3[*dq+ht-1];}*dh+=k;}j A ni(a hp){for(a d=0;d<g;d++){kv(d,hp,0);kv(d,hp,1);}}
typedef struct {a b,f,m,t,H;e B,w,bV;D bj,ba,bb;} ia;j a nn=12;j a kD=1;j e b9[512+1],cN[512+1],qb,eF;
j e ol=0.085;j A iu(A){a d,c;for(d=0;d<g;d++){for(c=0;c<cS[d];c++) dJ[d][c]=J[d*512+dI[d][c]];
for(c=0;c<cR[d];c++) dH[d][c]=J[dG[d][c]*512+d];b9[d]=-1e300;cN[d]=-1e300;
for(c=0;c<hF[d];c++) if((e)dJ[d][c]>b9[d]) b9[d]=(e)dJ[d][c];
for(c=0;c<hE[d];c++) if((e)dH[d][c]>cN[d]) cN[d]=(e)dH[d][c];}b9[g]=0;cN[g]=0;
if(cg){e F=1.0/(((e)(a2+dk)+1e-9)*gb);for(d=0;d<=g;d++){c2[d]=hd[d+1]*F;c3[d]=he[d+1]*F;if(fW){c2[d]+=gn[d];c3[d]+=e7[d];}}}
qb=-1e300;for(d=0;d<g;d++) if(b9[d]>qb) qb=b9[d];eF=0;
for(d=0;d<g;d++){if(b9[d]>eF) eF=b9[d];if(cN[d]>eF) eF=cN[d];}}j A iq(a b,a f,a m,e P,D bj,D ba,D bb){
a aX=f-b+1,az=m-f;{a q=l[b-1],o=l[b],w=l[f],B=l[f+1],n=l[m],M=l[m+1];C cK=G[q*512+o]+G[w*512+B]+G[n*512+M],co=G[q*512+B]+G[n*512+o]+G[w*512+M];
bC+=(v)(co>>12)-(v)(cK>>12);ef+=(v)(co & 4095)-(v)(cK & 4095);aR+=(v)P;}if(aX>1) aQ(h3,I+b,S(D)*(Q)(aX-1));
if(az>1) memmove(I+b,I+f+1,S(D)*(Q)(az-1));if(aX>1) aQ(I+b+az,h3,S(D)*(Q)(aX-1));I[b-1]=bj;I[b+az-1]=ba;I[m]=bb;
gV(b,f,m);b2-=P;}j A g3(a ac,a ad,a q,e P){a an=ac+q-1,aC=ad+q-1,c,i;
C cK=G[l[ac-1]*512+l[ac]]+G[l[an]*512+l[an+1]]+G[l[ad-1]*512+l[ad]]+G[l[aC]*512+l[aC+1]],co;
for(c=0;c<q;c++){a x=l[ac+c];l[ac+c]=l[ad+c];l[ad+c]=x;}for(c=0;c+1<q;c++){D M=I[ac+c];I[ac+c]=I[ad+c];I[ad+c]=M;}
co=G[l[ac-1]*512+l[ac]]+G[l[an]*512+l[an+1]]+G[l[ad-1]*512+l[ad]]+G[l[aC]*512+l[aC+1]];I[ac-1]=J[l[ac-1]*512+l[ac]];I[an]=J[l[an]*512+l[an+1]];
I[ad-1]=J[l[ad-1]*512+l[ad]];I[aC]=J[l[aC]*512+l[aC+1]];for(i=ac;i<=aC;i++){a d=l[i];U[i]=U[i-1]+aN[d];T[i]=T[i-1]+ax[d];
if(i<=an||i>=ad){E[d]=i;at[i]=i-br[d];au[i]=bm[d]-i;}}d9(ac,an);d9(ad,aC);if(bl) for(c=0;c<q;c++){jx(l[ac+c]);jy(l[ad+c]);}
bC+=(v)(co>>12)-(v)(cK>>12);ef+=(v)(co & 4095)-(v)(cK & 4095);aR+=(v)P;b2-=P;}j A kC(A){gz();cU();}
j e dO,eh,dP;j a ei,f3,eZ,hm,hn,e0;j ia ao,aS;
j A kF(a b,a f,a m,e P,e a1,D bj,D ba,D bb){if(b==hm&&m==e0&&f==hn) r;
if(a1>eh&&P<=b2&&(e0<0||a1>1e-10||a1<-1e-10)){eh=a1;ei=1;ao.b=b;ao.f=f;ao.m=m;ao.B=a1-dO;ao.w=P;ao.bj=bj;ao.ba=ba;ao.bb=bb;r;}if(f3){
a b0=-1,a9=g,ce=g;e y=1e300,bV;if(eu>0&&cg){
e dY=(e)bj+c2[l[b-1]]+c3[l[f+1]],dt=(e)ba+c2[l[m]]+c3[l[b]],lV=(e)bb+c2[l[f]]+c3[l[m+1]];if(b>1){y=dY;b0=b-1;}
if(dt<y){y=dt;b0=b+(m-f)-1;}if(m<g&&lV<y){y=lV;b0=m;}bV=a1-y;} V {if(b>1){y=(e)bj;b0=b-1;a9=l[b-1];ce=l[f+1];}
if((e)ba<y){y=(e)ba;b0=b+(m-f)-1;a9=l[m];ce=l[b];}if(m<g&&(e)bb<y){y=(e)bb;b0=m;a9=l[f];ce=l[m+1];}
bV=a1-y+(b9[a9]>cN[ce]?b9[a9]:cN[ce]);}if(bV<=dP) r;aS.b=b;aS.f=f;aS.m=m;aS.t=b0;aS.B=a1-dO;aS.w=P;aS.bV=bV;
aS.bj=bj;aS.ba=ba;aS.bb=bb;eZ=1;dP=bV;}}
j A kG(a ac,a ad,a q,e P,e a1){a an=ac+q-1,aC=ad+q-1;a ja=q==1?-1:-4;if(hn==ja&&ac==hm&&ad==e0) r;
if(a1>eh&&P<=b2&&(e0<0||a1>1e-10||a1<-1e-10)){eh=a1;ei=1;ao.b=ac;ao.f=ja;ao.m=ad;ao.H=q;ao.B=a1-dO;ao.w=P;r;}if(f3){a b0=-1,a9=g,ce=g;
e y=1e300,bV,n;n=(e)J[l[ac-1]*512+l[ad]];if(ac>1){y=n;b0=ac-1;a9=l[ac-1];ce=l[ad];}
n=(e)J[l[aC]*512+l[an+1]];if(n<y){y=n;b0=an;a9=l[aC];ce=l[an+1];}n=(e)J[l[ad-1]*512+l[ac]];if(n<y){y=n;b0=ad-1;a9=l[ad-1];ce=l[ac];}
n=(e)J[l[an]*512+l[aC+1]];if(aC<g&&n<y){y=n;b0=aC;a9=l[an];ce=l[aC+1];}bV=a1-y+(b9[a9]>cN[ce]?b9[a9]:cN[ce]);if(bV<=dP) r;
aS.b=ac;aS.f=ja;aS.m=ad;aS.H=q;aS.t=b0;aS.B=a1-dO;aS.w=P;aS.bV=bV;eZ=1;dP=bV;}}j A kE(a d,a p,e dz){
a k=l1(d,p,dz,1==2||(1==1&&bu)||(1==3&&cx)?2:0),c,hS=eu>0&&cg;for(c=0;c<k;c++){if(bK[c]<0) kG(ca[c],cb[c],bK[c]==-4?g6[c]:1,bI[c],dO+bJ[c]);
V {e a1=dO+bJ[c];if(a1<=eh){if(!f3) K;if(!hS){D H=de[c]<df[c]?de[c]:df[c];if(dg[c]<H) H=dg[c];if(a1-(e)H+eF<=dP) K;}}
kF(ca[c],bK[c],cb[c],bI[c],a1,de[c],df[c],dg[c]);}}}j a iE(a t,e a4,a bi,e a0,a hG,a hH,a dr);
j a iD(e a4,a bi,e a0){if(ei){if(ao.f==-4) g3(ao.b,ao.m,ao.H,ao.w);V if(ao.f<0) h0(ao.b,ao.m,ao.w);
V iq(ao.b,ao.f,ao.m,ao.w,ao.bj,ao.ba,ao.bb);r 1;}if(eZ&&aS.f<0){ia u=aS;if(u.f==-4) g3(u.b,u.m,u.H,u.w);V h0(u.b,u.m,u.w);
if(iE(u.t,a4+u.B,bi+1,a0,u.b,u.f,u.m)) r 1;if(u.f==-4) g3(u.b,u.m,u.H,-u.w);V h0(u.b,u.m,-u.w);r 0;}if(eZ){ia u=aS;
a az=u.m-u.f;D nZ=I[u.b-1],n0=I[u.f],n1=I[u.m];iq(u.b,u.f,u.m,u.w,u.bj,u.ba,u.bb);if(iE(u.t,a4+u.B,bi+1,a0,u.b,u.b+az-1,u.m)) r 1;
iq(u.b,u.b+az-1,u.m,-u.w,nZ,n0,n1);}r 0;}j a nG(a t,e a4,a bi,e a0,a hG,a hH,a dr){
a w=l[t],M=l[t+1],c,hS=eu>0&&cg;e f2=a4-(e)I[t]-a0;dO=a4;eh=a0;ei=0;eZ=0;dP=a0;hm=hG;hn=hH;e0=dr;f3=bi<nn-1;
for(c=0;c<cS[w];c++){a p=dI[w][c];e gF=(e)dJ[w][c];if(p==M||f2+gF+(hS?c3[p]-c3[M]:0.0)<=0) K;kE(w,p,gF);
if(kD&&ei) r iD(a4,bi,a0);}for(c=0;c<cR[M];c++){a d=dG[M][c];e gF=(e)dH[M][c];if(d==w||f2+gF+(hS?c2[d]-c2[w]:0.0)<=0) K;
kE(d,M,gF);if(kD&&ei) ai;}r iD(a4,bi,a0);}
j a lI[32];j e lJ[32];j C kX[512*512],no;j D kY[512*512];
j a iE(a t,e a4,a bi,e a0,a hG,a hH,a dr){a d=l[t],p=l[t+1],e4=d*512+p;e hz=a4-a0;a op=bi;
for(a f=1;f<op;f++){if(lI[f]==e4&&lJ[f]>=hz) r 0;}{lI[bi]=e4;lJ[bi]=hz;}
C aJ=(C)(l[t-1]+1)*0x9e3779b1u ^ (C)(l[t+2]+1)*0x85ebca6bu
^ (C)(t>>3)*0xc2b2ae35u;aJ|=1;if(bi>0&&kX[e4]==aJ&&kY[e4]>=hz&&(++no & 7)) r 0;
a lX=nG(t,a4,bi,a0,hG,hH,dr);if(!lX){kX[e4]=aJ;kY[e4]=(D)hz;}r lX;}
j a mH(a q,a o,e b4){if(o<=q)r 0;a bq=l[q-1],cf=l[q],X=l[o],bA=l[o+1];
C bO=G[bq*512+cf]+G[X*512+bA],dB=G[bq*512+X]+G[cf*512+bA];v ar=(a)(dB>>12)-(a)(bO>>12),n=(a)(dB&4095)-(a)(bO&4095),iJ=0;for(a i=q;i<=o;i++){
a d=l[i],dN=q+o-i;if(dN<Z[d]||dN>R[d]||E[bD[d]]>=q)r 0;if(i>q){a p=l[i-1];bO=G[p*512+d];dB=G[d*512+p];
ar+=(a)(dB>>12)-(a)(bO>>12);n+=(a)(dB&4095)-(a)(bO&4095);iJ+=(v)(aN[d]*(T[i-1]-T[q-1])-ax[d]*(U[i-1]-U[q-1]));}}
if(iJ>b2||log1p(ar/((e)(a2+bC)+1e-9))-2e-6*n-iJ*bc<=b4)r 0;for(a b=q,f=o;b<f;b++,f--){a d=l[b];l[b]=l[f];l[f]=d;}
v dX=dk;aG(l);cU();if(dk!=dX)iu();r 1;}j a os(a d,a p,e dz,e a0){a k,c,F;e ae=-1e300;
if(gy){C u=(C)bF();if((u&255)<100){a q=E[d],o=E[p];if(q>o){a c=q;q=o;o=c;}if((u&256)?mH(q+1,o,a0):mH(q,o-1,a0))r 1;}}
k=l1(d,p,dz,1);if(k==0) r 0;for(c=0;c<k;c++) if(bI[c]<=b2&&bJ[c]>ae) ae=bJ[c];if(ae>-30.0*dL){
e k8=1.0/dL,jC=ae>0?ae:0,aA=jC-30.0*dL,mr=exp(-jC*k8),aO=mr,hT;for(c=0;c<k;c++){
if(bJ[c]>aA&&bI[c]<=b2){eT[c]=exp((bJ[c]-jC)*k8);aO+=eT[c];} V eT[c]=0;}hT=(e)(bF()>>11)*(1.0/9007199254740992.0)*aO-mr;if(hT>=0){
for(c=0;c<k;c++){if(eT[c]>0){hT-=eT[c];if(hT<0) ai;}}if(c>=k) for(c=k-1;c>=0&&eT[c]<=0;c--){}if(c>=0){if(bK[c]==-4){g3(ca[c],cb[c],g6[c],bI[c]);kC();}
V if(bK[c]<0) kP(ca[c],cb[c],bI[c]);V kO(ca[c],bK[c],cb[c],bI[c]);r 1;}}}if(ae<-1e299) r 0;dO=0;eh=1e300;ei=0;eZ=0;dP=a0;
hm=-1;hn=-1;e0=-1;f3=1;for(c=0;c<k;c++){if(bK[c]>=0){
if(!(eu>0&&cg)){D H=de[c]<df[c]?de[c]:df[c];if(dg[c]<H) H=dg[c];if(bJ[c]-(e)H+eF<=dP) K;}
kF(ca[c],bK[c],cb[c],bI[c],bJ[c],de[c],df[c],dg[c]);}V if(1&&fS) kG(ca[c],cb[c],bK[c]==-4?g6[c]:1,bI[c],bJ[c]);}F=iD(0.0,0,a0);if(F) kC();
r F;}j a n9=180,n6=225,oa=248;j e eQ=0.5,eR=0.008;j e nj=0.03;j a nY=4000;j e nk=0.05;j e iS=0.12;
j a lk=40;j e kz=0.1;j e nl=0.025;j a np=128,ns=224;j e nt=1.0,nu=0.0003,nr=0.2,nq=2.0;
j ak short iK[1024];j L ak char ox[16]={1,1,1,1,1,1,1,1,2,2,2,2,3,3,4,5};
j a gS[40],im[40],dA;j e m5=0.3,m4=0.01;j e mz=0.1,mA=0.08;j e oi=0.04,lT=0.2;j e hk[40],eY[40];
j a iQ;j A nI(A){j e eb[40],eO[40],g2[40];a m,k=0;for(m=0;m<40;m++){e y=(e)gS[m]+1e-9;
eb[k]=y;eO[k]=(e)im[m];g2[k]=y*((e)m+0.5);k++;W(k>=2&&eO[k-2]*eb[k-1]<eO[k-1]*eb[k-2]){eb[k-2]+=eb[k-1];eO[k-2]+=eO[k-1];g2[k-2]+=g2[k-1];k--;}}
for(m=0;m<k;m++){e s=eO[m]/eb[m];hk[m]=g2[m]/eb[m]/40;eY[m]=log(s>1e-7?s:1e-7);}iQ=k;}j e lR(e q){e dp=log(q);a m;
if(iQ==0||eY[0]<=dp) r 0.0;for(m=1;m<iQ;m++) if(eY[m]<=dp) r hk[m-1]+(hk[m]-hk[m-1])*(eY[m-1]-dp)/(eY[m-1]-eY[m]);r 1.0;}
j a dy(L a *i);
j ak short cl[512][512],ip[512][512];j a bs,kM;j af mc[512],iY[512],lb[2048];
j a hr[2048],hw[512],k0[512],io[2048];j a mK[512],hg[512],hf[512],kS[512];
j e eE[2][512],h4[512],kT[512];j a ho,fc;j A ou(L a *n5){a jO=kM++%(512-1);
if(bs<512-1)bs++;for(a c=0;c<g;c++) cl[jO][c]=(ak short)n5[c+1];}j A nx(e oL){if(!bs)r;
for(a c=0;c<g;c++) cl[bs][c]=(ak short)aD[c+1];a dh=bs+1;for(a d=0;d<g;d++){af u=(af)(d+1)*0x9e3779b97f4a7c15ULL;
u=(u^(u>>30))*0xbf58476d1ce4e5b9ULL;u=(u^(u>>27))*0x94d049bb133111ebULL;mc[d]=u^(u>>31);}for(a b=0;b<dh;b++){iY[b]=0;h4[b]=cL;eE[0][b]=0;}a eo=0;
for(a c=0;c<g;c++,eo^=1){if(!(c&7)&&ay()>=oL)r;++ho;a lw=0;for(a b=0;b<dh;b++){af h=iY[b];ak o=(ak)(h>>41)&(2048-1);
W(io[o]==ho&&lb[o]!=h)o=(o+1)&(2048-1);if(io[o]!=ho){io[o]=ho;lb[o]=h;hr[o]=-1;k0[lw++]=o;}hw[b]=hr[o];hr[o]=b;}
for(a h=0;h<lw;h++){a b=hr[k0[h]];if(hw[b]<0){a d=cl[b][c],X=c?cl[b][c-1]:g;eE[eo^1][b]=eE[eo][b]+J[X*512+d]-h4[b]*ax[d]*bc;
ip[c][b]=(ak short)b;K;}a k=0;++fc;for(a f=b;f>=0;f=hw[f]){a X=c?cl[f][c-1]:g;
if(hf[X]!=fc){hf[X]=fc;mK[k++]=X;hg[X]=f;}V if(eE[eo][f]>eE[eo][hg[X]])hg[X]=f;}
++fc;for(a f=b;f>=0;f=hw[f]){a d=cl[f][c];if(hf[d]!=fc){hf[d]=fc;e ae=-1e100;a lG=b;for(a m=0;m<k;m++){
a X=mK[m],i=hg[X];e s=eE[eo][i]+J[X*512+d];if(s>ae){ae=s;lG=i;}}kT[d]=ae-h4[f]*ax[d]*bc;kS[d]=lG;}
eE[eo^1][f]=kT[d];ip[c][f]=(ak short)kS[d];}}for(a b=0;b<dh;b++){a d=cl[b][c];h4[b]+=aN[d];iY[b]^=mc[d];}}
ak char kH[512]={0};a aj[512+2];aj[0]=aj[g+1]=g;for(a b=0;b<dh;b++){a X=cl[b][g-1],er=b;if(kH[X])K;kH[X]=1;
for(a c=g-1;c>=0;c--){aj[c+1]=cl[er][c];er=ip[c][er];}v bt,c0,av;cw(aj,&bt,&c0,&av);e M=cV(bt,c0,av);
if(av<=aI&&M>cs&&dy(aj)){bS(aD,aj);cs=M;}}}j C jE[512][512];j D iy[512][512];
j bg C oq(a d,a p){a i=E[d],t=E[p];C h=(C)(l[i-1]+1)*0x9e3779b1u ^ (C)(l[i+1]+1)*0x85ebca6bu;
h ^= (C)(l[t-1]+1)*0xc2b2ae35u ^ (C)(l[t+1]+1)*0x27d4eb2fu;h ^= (C)((i-t+512)>>4)*0x165667b1u;r h | 1u;}j a oy(a d,C ct){if(ct&1){
if(!cR[d])r 0;a p=dG[d][aY(ct*2654435761u,cR[d])];r E[p]+1;}if(!cS[d])r 0;a p=dI[d][aY(ct*2654435761u,cS[d])];r E[p]-1;}
j e nA(L a *F,a k,v *dK){e dM=0,w=0,dV[5],js[5];for(a b=0;b<k;b++){a i=F[b],d=l[F[b?b-1:k-1]],p=l[i];
if(i<Z[d]||i>R[d])r -1e90;a ag=l[i-1],h=l[i+1];dM+=(e)J[ag*512+d]+J[d*512+h]-I[i-1]-I[i];dV[b]=aN[d]-aN[p];js[b]=ax[d]-ax[p];
w+=js[b]*U[i-1]+dV[b]*(T[g]-T[i]);}for(a b=0;b<k;b++)for(a f=0;f<k;f++)if(F[b]<F[f])w+=dV[b]*js[f];*dK=(v)w;r w<=b2?dM-w*bc:-1e90;}
j a nz(L a *F,a k){for(a b=0;b<k;b++){a d=l[F[b]],dN=F[(b+1)%k];for(a n=Y[d];n<Y[d+1];n++){a i=E[be[n]];
for(a f=0;f<k;f++)if(F[f]==i){i=F[(f+1)%k];ai;}if(i>=dN)r 0;}for(a n=ab[d];n<ab[d+1];n++){a i=E[aT[n]];
for(a f=0;f<k;f++)if(F[f]==i){i=F[(f+1)%k];ai;}if(i<=dN)r 0;}}r 1;}j a kW(a *F,a k,a lg,a cJ,e b4){a d=l[F[k-1]];
for(a c=0;c<cJ;c++){a i=oy(d,(C)bF());if(i<1||i>g||i<Z[d]||i>R[d])K;a f=0;W(f<k&&abs(i-F[f])>1)f++;if(f<k)K;F[k]=i;if(k>=2){v dK=0;
if(nA(F,k+1,&dK)>b4&&(!bl||nz(F,k+1))){a aj[512+2];bS(aj,l);for(f=0;f<=k;f++)aj[F[(f+1)%(k+1)]]=l[F[f]];
v bt,c0,av;cw(aj,&bt,&c0,&av);if(av<=aI&&cV(bt,c0,av)-eg-dK*(bc-bw)>b4){
v bO=dk;aG(aj);cU();if(bO!=dk)iu();r 1;}}}if(k+1<lg&&kW(F,k+1,lg,cJ,b4))r 1;}r 0;}j a ee;
j A dC(e mB,e h1,e il,e m3){e nW=log(m3/il),lp=0.0,lq=0.0;af dR=0;a lh=g/2<40?g/2:40;
a oG=bT?0:n9,oF=bT?np:n6,oH=bT?ns:oa;e ls=0;dL=il;if(g<2) r;b5(gS);b5(im);dA=0;for(;;){af dY,dt;
C aL,b7,cM,eI;a h6;if((dR & 255)==0){e dU=ay(),dW;if(dU>=h1) ai;dW=(dU-mB)/(h1-mB);dL=il*exp(nW*dW);dA=(a)(dW*40);
if(dA>=40) dA=40-1;if(dA<0) dA=0;if(ee&&dW>=ls){a md=(kM & 3)==0;if(dW>=(ee==1?0.25:0.0)&&(eg>cs-0.020||md))
ou(md?aD:l);ls=dW+(ee==1?0.74/(512-1):0.008);}if(bT&&aR<=aI) ai;if(!bT&&jm>0&&ff>=48){
if(2*gi>ff){bN*=1.0+jm;if(bN>lm) bN=lm;}V if(4*gi<ff&&bN>1.0){bN/=1.0+jm;if(bN<1.0) bN=1.0;}ff=0;gi=0;bc=bw*bN;}if(!bT){a iT=0;
if(lf()){iN();iT=1;}if(dW>=lp){a ar=dW>=lq;ni(ar);if(ar){lq+=cg&&h8?9.0:0.2;iT=1;}lp+=gf>0?nl:0.2;}
if(iT) iu();}}dR++;dY=bF();dt=bF();aL=(C)dY;b7=(C)(dY>>32);cM=(C)dt;eI=(C)(dt>>32);h6=(a)(aL & 255);aL >>= 8;if(h6<oG){a d,p,c;e y;
a gu=aY(b7,g);if(bl&&ee&&(aL&1023)<36){a ok[5]={E[gu]};if(kW(ok,1,4,2,0.85*dL*hx[eI>>20]))K;}
if(((aL>>2)&255)<(gy?48:150)&&!bT){a i=E[gu]-(a)(!(aL&1));e mQ=I[i]+(cg?c2[l[i]]+c3[l[i+1]]:0);C ct=eI;for(a m=1;m<3;m++){
ct=ct*1664525u+1013904223u;a t=aY(ct,g-1)+1;e ex=I[t]+(cg?c2[l[t]]+c3[l[t+1]]:0);
if(ex<mQ){mQ=ex;gu=(aL&1)?l[t]:l[t+1];}}}if(aL & 1){d=gu;if(!cS[d]) K;c=aY(cM,cS[d]);p=dI[d][c];y=(e)dJ[d][c];} V {
p=gu;if(!cR[p]) K;c=aY(cM,cR[p]);d=dG[p][c];y=(e)dH[p][c];}if(E[p]!=E[d]+1){C aJ=oq(d,p);e b4=dL*hx[eI>>20];
if(ee&&jE[d][p]==aJ&&(eI & 255)<252 &&
(b4>=iy[d][p]||(b7 & 255)<120)) K;gS[dA]++;a mu=os(d,p,y,b4);im[dA]+=mu;
if(jE[d][p]!=aJ||b4<iy[d][p])
iy[d][p]=(D)b4;jE[d][p]=mu?0:aJ;}} V if(h6<oF){a z=ox[aL & 15],q,n,t;aL >>= 4;if(z>=g) z=1;q=1+aY(b7,g-z+1);n=q+z-1;
{a B=iK[cM>>22];t=(aL & 8)?n+B:q-B;}if(t>n){if(t<=g) h5(q,n,t);}V if(t<q){if(t>=1) h5(t,q-1,n);}} V if(h6<oH){a q=1+aY(b7,g),B,o;
B=iK[cM>>22];o=(aL & 16)?q+B:q-B;if(o>=1&&o<=g) oK(q,o);} V {a aX=1+aY(b7,lh),az=1+aY(cM,lh),b=1+aY(eI,g),f=b+aX-1,m=f+az;
if(m<=g) h5(b,f,m);}}}j e kA(A){e aO=0;a aM=0,jW;if(g<2) r 1e-9;for(jW=0;jW<20000&&aM<2000;jW++){af F=bF();
a b=1+aY((C)F,g-1),B=1+(a)((F>>40) & 3),m=b+B;e P,kN;if(m>g) K;if(!mM(b,b,m)) K;
P=(U[m]-U[b])*(T[b]-T[b-1])-(U[b]-U[b-1])*(T[m]-T[b]);
kN=(e)J[l[b-1]*512+l[b+1]]+(e)J[l[m]*512+l[b]]+(e)J[l[b]*512+l[m+1]]
- (e)I[b-1]-(e)I[b]-(e)I[m]-P*bc;aO+=fabs(kN);aM++;}if(aM==0||aO<=0) r 1e-9;r aO/aM;}j A nE(a *bY){
j a fY[512],by[512];a c,d,n;b5(fY);for(d=0;d<g;d++) by[d]=Y[d+1]-Y[d];for(c=1;c<=g;c++){a ae=-1;for(d=0;d<g;d++){
if(fY[d]||by[d]||Z[d]>c) K;if(ae<0||R[d]<R[ae] ||
(R[d]==R[ae]&&(v)ah[d]*am[ae]<(v)ah[ae]*am[d])) ae=d;}if(ae<0) for(d=0;d<g;d++) if(!fY[d]&&!by[d]&&(ae<0||R[d]<R[ae])) ae=d;
if(ae<0) for(d=0;d<g;d++) if(!fY[d]){ae=d;ai;}bY[c]=ae;fY[ae]=1;for(n=ab[ae];n<ab[ae+1];n++) by[aT[n]]--;}}j a g4[512];
j a nH(L char *cA,a gD){j a ch[512+1];a f5=0,jz=0,c;for(c=gD;c<=g;c++){a a8,X,b;W(jz<g&&Z[g4[jz]]<=c){a d=g4[jz++];
if(!cA[d]){a s=R[d];b=++f5;W(b>1&&ch[b>>1]>s){ch[b]=ch[b>>1];b >>= 1;}ch[b]=s;}}if(f5==0) r 0;a8=ch[1];if(a8<c) r 0;X=ch[f5--];b=1;for(;;){
a w=b<<1;if(w>f5) ai;if(w<f5&&ch[w+1]<ch[w]) w++;if(ch[w]>=X) ai;ch[b]=ch[w];b=w;}ch[b]=X;}r 1;}j a nv(L A *q,L A *o){
a d=*(L a *)q,p=*(L a *)o;r Z[d]!=Z[p]?(Z[d]<Z[p]?-1:1):(d<p?-1:(d>p));}j a fX(L A *q,L A *o){
a d=*(L a *)q,p=*(L a *)o;v ag=(v)ah[d]*am[p],F=(v)ah[p]*am[d];r ag!=F?(ag<F?-1:1):(d<p?-1:(d>p));}j A oz(a *bY){j char cA[512];
j a by[512],iA[512];a c,d,n,b;b5(cA);for(d=0;d<g;d++){by[d]=Y[d+1]-Y[d];iA[d]=d;}qsort(iA,(Q)g,S(a),fX);
for(c=1;c<=g;c++){a bB=-1,kI=0;for(b=0;b<g&&kI<12;b++){d=iA[b];if(cA[d]||by[d]||Z[d]>c||R[d]<c) K;kI++;cA[d]=1;
if(nH(cA,c+1)){bB=d;ai;}cA[d]=0;}if(bB<0){for(d=0;d<g;d++) if(!cA[d]&&!by[d]&&Z[d]<=c&&(bB<0||R[d]<R[bB])) bB=d;
if(bB<0) for(d=0;d<g;d++) if(!cA[d]&&!by[d]&&(bB<0||R[d]<R[bB])) bB=d;if(bB<0) for(d=0;d<g;d++) if(!cA[d]){bB=d;ai;}cA[bB]=1;}
bY[c]=bB;for(n=ab[bB];n<ab[bB+1];n++) by[aT[n]]--;}}j A ha(e jS){a em=1,jR=0;W(em&&jR<2000){a d;
em=0;jR++;for(d=0;d<g;d++){a q=E[d],i,n,fQ=q,aA;v a4=0,ae=0;aA=R[d];for(n=ab[d];n<ab[d+1];n++) if(E[aT[n]]-1<aA) aA=E[aT[n]]-1;
for(i=q+1;i<=aA;i++){a p=l[i];if(at[i]<1) ai;a4+=(v)am[d]*ah[p]-(v)ah[d]*am[p];if(a4<ae){ae=a4;fQ=i;}}aA=Z[d];
for(n=Y[d];n<Y[d+1];n++) if(E[be[n]]+1>aA) aA=E[be[n]]+1;a4=0;for(i=q-1;i>=aA;i--){a p=l[i];if(au[i]<1) ai;a4+=(v)ah[d]*am[p]-(v)am[d]*ah[p];
if(a4<ae){ae=a4;fQ=i;}}if(ae<0){if(fQ>q) gV(q,q,fQ);V gV(fQ,q-1,q);aR+=ae;em=1;}}
if((jR & 3)==0&&ay()>jS) ai;}bS(d4,l);aG(d4);}
j ak char jL[1<<12],hW[1<<12];j a mf=12,ow=3;j a ov(a z,a m){j v aw[1<<12],bG[1<<12];j ak char eq[1<<12];
a eW[12],bZ[12],lo[12],bk=(1<<m)-1,O,c,n;v al=0,kc=0;L v j8=(v)4e18;for(c=0;c<m;c++){a d=l[z+c];eW[c]=d;bZ[c]=0;al+=(v)am[d]*kc;kc+=ah[d];}
for(c=0;c<m;c++)
for(n=Y[eW[c]];n<Y[eW[c]+1];n++){a t=E[be[n]];if(t>=z) bZ[c]|=1<<(t-z);}aw[0]=0;bG[0]=0;
for(O=1;O<=bk;O++){bG[O]=bG[O & (O-1)]+ah[eW[hW[O]]];aw[O]=j8;}for(O=0;O<bk;O++){v as=aw[O],ml;a i,cD;if(as>=j8) K;
i=z+jL[O];ml=bG[O];for(cD=bk & ~O;cD;cD&=cD-1){a f=hW[cD],d=eW[f],cT;v w;if((bZ[f] & ~O)||Z[d]>i||R[d]<i) K;
w=as+(v)am[d]*ml;cT=O | (1<<f);if(w<aw[cT]){aw[cT]=w;eq[cT]=(ak char)f;}}}if(aw[bk]>=al) r 0;
for(O=bk,c=m-1;c>=0;c--){a f=eq[O];lo[c]=eW[f];O ^= 1<<f;}for(c=0;c<m;c++){a d=lo[c],i=z+c;l[i]=d;E[d]=i;U[i]=U[i-1]+ah[d];T[i]=T[i-1]+am[d];
at[i]=i-br[d];au[i]=bm[d]-i;}aR+=aw[bk]-al;r 1;}j A jK(e jS){a m=mf<g?mf:g,em=1,z,lZ=0;if(m<3) r;
W(em&&lZ<200){em=0;lZ++;for(z=1;;z+=ow){if(z>g-m+1) z=g-m+1;em|=ov(z,m);if(z==g-m+1) ai;}if(ay()>jS) ai;}
bS(d4,l);aG(d4);}j C hj[512];j a f0[512+2],iL[512+2],iM;j e kU;
j A kV(a m,a X,v aV,v aU,v av,v aH,C cG){a f;if(m>g){e j7=cV(aV,aU,av);
if(!iM||j7>kU){iM=1;kU=j7;aQ(iL,f0,S(f0));}r;}for(f=0;f<g;f++){v ap;C y;if((cG>>f) & 1u) K;if(hj[f] & ~cG) K;
if(Z[f]>m||R[f]<m) K;ap=av+(v)am[f]*aH+(v)gO[f]*ah[f];if(ap>aI) K;y=G[X*512+f];f0[m]=f;
kV(m+1,f,aV+(v)(y>>12),aU+(v)(y & 4095),ap,aH+ah[f],cG | (1u<<f));}}j a nD(a *bY){a bk=1<<g,O,f,m,bX=0;v *aw=(v *)malloc(S(v)*(Q)bk);
a *bG=(a *)malloc(S(a)*(Q)bk);ak char *eq=(ak char *)malloc((Q)bk),*fo=(ak char *)malloc((Q)bk);if(aw&&bG&&eq&&fo){
for(O=0;O<bk;O++) aw[O]=-1;aw[0]=0;bG[0]=0;fo[0]=0;for(O=0;O<bk;O++){v aH;if(O){a a6=0,cD=O & (O-1);W(!((O>>a6) & 1)) a6++;
bG[O]=bG[cD]+ah[a6];fo[O]=(ak char)(fo[cD]+1);}if(aw[O]<0) K;m=fo[O]+1;aH=cL+bG[O];for(f=0;f<g;f++){v ap;a cT;if((O>>f) & 1) K;
if(hj[f] & ~(C)O) K;if(Z[f]>m||R[f]<m) K;ap=aw[O]+(v)am[f]*aH;cT=O | (1<<f);if(aw[cT]<0||ap<aw[cT]){aw[cT]=ap;eq[cT]=(ak char)f;}}}
if(aw[bk-1]>=0){O=bk-1;for(m=g;m>=1;m--){f=eq[O];bY[m]=f;O ^= 1<<f;}bX=1;}}free(aw);free(bG);free(eq);free(fo);r bX;}
j a k2(a k,L e *av,a *nw){j e x[512+2],s[512+2],fe[512+2];j a i[512+2],j2[512+2];j char cG[512+2];a b,f;
for(f=0;f<=k;f++){x[f]=0;s[f]=0;i[f]=0;j2[f]=0;}for(b=1;b<=k;b++){a dm=0;i[0]=b;for(f=0;f<=k;f++){fe[f]=1e300;cG[f]=0;}do {a k3=i[dm],an=0;e dM=1e300;
L e *aK=av+k3*(k+1);cG[dm]=1;for(f=1;f<=k;f++) if(!cG[f]){e al=aK[f]-x[k3]-s[f];if(al<fe[f]){fe[f]=al;j2[f]=dm;}
if(fe[f]<dM){dM=fe[f];an=f;}}for(f=0;f<=k;f++){if(cG[f]){x[i[f]]+=dM;s[f]-=dM;} V fe[f]-=dM;}dm=an;} W(i[dm]!=0);
do {a an=j2[dm];i[dm]=i[an];dm=an;} W(dm);}for(f=1;f<=k;f++) nw[i[f]]=f;for(f=1;f<=k;f++){i1[f]=x[f];i2[f]=s[f];}r 1;}j A kh(e aW){
a k=g+1,b,f;e *av=(e *)malloc(S(e)*(k+1)*(k+1));j a iF[512+2];L e gL=1e6;if(!av) r;for(b=0;b<=g;b++) for(f=0;f<=g;f++){e w;
if(b==g&&f==g) w=gL;V if(b==g) w=(Z[f]<=1&&Y[f+1]==Y[f])?0.0:gL;V if(f==g) w=(R[b]>=g&&ab[b+1]==ab[b])?0.0:gL;
V w=aF(dF[b],f)?-(b8(G[b*512+f],aW))+(gh*(e)cX[b*512+f]<1e3?gh*(e)cX[b*512+f]:1e3):gL;av[(b+1)*(k+1)+f+1]=w;}k2(k,av,iF);
cg=1;gb=aW;for(f=1;f<=k;f++){hd[f]=i1[f];he[f]=i2[f];}free(av);}j a dy(L a *i){j a cY[512],d1[512];a m,b;v aV,aU,aP;b5(d1);
for(m=1;m<=g;m++){a d=i[m];if(d<0||d>=g||d1[d]) r 0;d1[d]=1;cY[d]=m;}for(b=0;b<g;b++) if(cY[b]<br[b]||cY[b]>bm[b]) r 0;
for(b=0;b<da;b++) if(cY[hh[b]]>=cY[hi[b]]) r 0;cw(i,&aV,&aU,&aP);r aP<=aI;}
j a ks=2048,nb=8,ng=4,eP=-1,nc=28;j e nf=0.015;j e kt=0.06,nd=0.8,ly;j af gX[2][8192],kk[512+2];
j e bH[2][8192];j a it[32768],is[32768],g1,iz;j C *fJ;j a ea[512+2];j a ne(a c8,e fz){
a G=2*c8-1,c,z,al=0,aM=1,as=0,o,n;af bk=(1ULL<<G)-1;if(!fJ){fJ=(C *)malloc(S(C)*(Q)(g+1)*8192);if(!fJ) r 0;}for(o=1;o<=g;o++){a d=l[o];af H=0;
for(n=Y[d];n<Y[d+1];n++){a B=o-E[be[n]];if(B<=G) H|=1ULL<<(G-B);}kk[o]=H;}gX[0][0]=(((1ULL<<c8)-1)<<6) | 63;bH[0][0]=0;iz=0;for(c=0;c<g;c++){
a d7=c-c8+1,fj=al ^ 1,ap=0,ci=-1;e a0=-1e300;C *fR=fJ+(Q)(c+1)*8192;if((c & 3)==0&&ay()>fz) ai;if(aM>ks){a hs[64],m;e dx=1e300,eC=-1e300,cm;
for(z=0;z<aM;z++){if(bH[al][z]<dx) dx=bH[al][z];if(bH[al][z]>eC) eC=bH[al][z];}b5(hs);cm=63.999/(eC-dx+1e-300);
for(z=0;z<aM;z++) hs[(a)((bH[al][z]-dx)*cm)]++;for(m=63,z=0;m>0&&z+hs[m]<ks;m--) z+=hs[m];a0=dx+(e)m/cm;iz=1;}g1++;for(z=0;z<aM;z++){
e s=bH[al][z],mi=0,mj=0;a dX=g,cf=g;af i8,O,bL;a gc,dp,u,lY;if(s<a0&&z!=as) K;
i8=gX[al][z];O=i8>>6;gc=(a)(i8 & 63);dp=gc==63?g:l[d7+gc-1];u=__builtin_ctzll(~O);lY=u?u+c8-1:0;for(bL=(~O & bk) | (1ULL<<G);bL;bL&=bL-1){
a F=__builtin_ctzll(bL),d,b;af by,dr;e gj;C h;if(F>lY) ai;o=d7+F;if(o<1) K;if(o>g) ai;d=l[o];gj=s;if(dX!=g){
af oD=(bL & (bL-1)) | (1ULL<<(G+1));a lr=d7+__builtin_ctzll(oD),a7=lr>g?g:l[lr];gj+=(e)J[dp*512+d]+J[d*512+cf]+J[dX*512+a7]
- J[dp*512+cf]-J[dX*512+d]-J[d*512+a7]
- (aN[d]*mj-ax[d]*mi)*bc;} V cf=d;dX=d;mi+=aN[d];mj+=ax[d];if(c+1<Z[d]||c+1>R[d]) K;by=kk[o]>>(G-F);
if((O & by)!=by) K;dr=(((O | (1ULL<<F))>>1)<<6) | (af)F;h=(C)((dr*0x9E3779B97F4A7C15ULL)>>40) & (32768-1);
W(is[h]==g1&&gX[fj][it[h]]!=dr) h=(h+1) & (32768-1);if(is[h]!=g1){if(ap==8192) K;is[h]=g1;it[h]=b=ap++;
gX[fj][b]=dr;bH[fj][b]=gj;fR[b]=(C)z<<6 | (C)F;} V {b=it[h];if(gj>bH[fj][b]){bH[fj][b]=gj;fR[b]=(C)z<<6 | (C)F;}}if(z==as&&o==c+1) ci=b;}}if(!ap) r 0;
al=fj;aM=ap;as=ci;}if(!c) r 0;for(a aj=0;aj<6&&aj<aM;aj++){a cG[512]={0},aE=c;for(z=0,o=1;o<aM;o++) if(bH[al][o]>bH[al][z]) z=o;
if(bH[al][z]<=1e-13) r 0;bH[al][z]=-1e300;for(o=c;o>=1;o--){C y=fJ[(Q)o*8192+z];a du=o-c8+(a)(y&63);ea[o]=l[du];cG[du]=1;z=(a)(y>>6);}
for(o=1;o<=g;o++) if(!cG[o]) ea[++aE]=l[o];ea[0]=ea[g+1]=g;v aV,aU,aP;cw(ea,&aV,&aU,&aP);e bt=cV(aV,aU,aP)-cV(bC,ef,aR);
if(bt<=1e-12||aP>aI||!dy(ea)) K;aG(ea);cU();r 1;}r 0;}j A ku(e fz){a c8=nb,iV=0;
W(c8<=nc&&ay()<fz){if(ne(c8,fz)){iV=1;K;}if(iz&&!iV) ai;c8+=ng;iV=0;}}
j a mT,fb,lH[28],ed[28+1][28+1],bv[28+1][28+1],ge[28],ek[28];j C ev[28];j a bh[28+1];j a hl[28];
j e cd[28+1][28+1],cQ,kl,mk;j v f8[28][28],i7;j a f4[28+1][28+1];j e iR,mS;
j a kf;j C fl[512+1];j af jj[8192];j e jk[8192];j v lj[8192];j a ji[8192];
j a mO,iP;j A me(a X,C dv,a bi,a bW,e dw,v e8,a bt){
if(dw>=cQ||e8>i7||iP||(dv & fl[bW])) r;if((++mO&127)==0&&ay()>=mk){iP=1;r;}if(!dv){
dw+=cd[X][fb];if(dw<cQ){a aj[512+2];v ar,n,w;bS(aj,l);a kQ=mT;for(a b=0;b<fb;b++){a f=lH[b],lc=hl[f];
aQ(aj+kQ,l+bh[f],lc*S(a));kQ+=lc;}cw(aj,&ar,&n,&w);e M=cV(ar,n,w);if(M>cs&&w<=aI&&dy(aj)){cs=M;bS(aD,aj);
cQ=kl-(M-eg);}}r;}af aJ=((af)dv<<5)+X+1;a h=(a)((aJ*0x9E3779B97F4A7C15ULL)>>51);if(jj[h]==aJ&&(kf||e8>=lj[h])){
a hc=ji[h]-bt;e jh=iR+ji[h];if(hc>0) jh+=100000.0*(fb-bi+1);e ob=(jk[h]-dw)+mS*hc;
if((hc==0&&dw>=jk[h]) ||
(jh>0&&ob+1e-12<=hc/jh)) r;}jj[h]=aJ;jk[h]=dw;lj[h]=e8;ji[h]=bt;C dN=dv|(1u<<fb);e kr=dw;
for(C fv=dv|(1u<<X);fv;fv&=fv-1){a x=__builtin_ctz(fv),m=0;W(!(dN&(1u<<ed[x][m]))) m++;kr+=cd[x][ed[x][m]];
if(kr>=cQ) r;}e kK=dw;C fv=dv|(1u<<X);for(C g9=dN;g9;g9&=g9-1){a d=__builtin_ctz(g9),t=0;
W(!(fv&(1u<<bv[d][t]))) t++;kK+=cd[bv[d][t]][d];if(kK>=cQ) r;}for(a c=0;c<=fb;c++){a d=ed[X][c];
e s=dw+cd[X][d];if(s>=cQ) ai;if(!(dv&(1u<<d))||(dv&ev[d])||bW<ge[d]||bW>ek[d]) K;C cD=dv^(1u<<d);
v dK=0;for(C H=cD;H;H&=H-1) dK+=f8[d][__builtin_ctz(H)];lH[bi]=d;
me(d,cD,bi+1,bW+hl[d],s+dK*bw,e8+dK,bt+f4[X][d]);}}j A jD(a k,e aE){
e av[(28+2)*(28+2)],aW=1.0/((e)(a2+bC)+1e-9);a iF[28+2],dQ[28+1],jT[28+1],lA[512+2];v cz[28],cB[28];a aZ=bh[0];
mT=aZ;fb=k;mk=aE;for(a b=0;b<k;b++){a q=bh[b],o=bh[b+1];dQ[b]=l[q];jT[b]=l[o-1];hl[b]=o-q;
cz[b]=U[o-1]-U[q-1];cB[b]=T[o-1]-T[q-1];ge[b]=0;ek[b]=g;ev[b]=0;for(a i=q;i<o;i++){a d=l[i],bW=aZ+i-q;
if(Z[d]-bW>ge[b]) ge[b]=Z[d]-bW;if(R[d]-bW<ek[b]) ek[b]=R[d]-bW;lA[i]=b;for(a n=Y[d];n<Y[d+1];n++){a t=E[be[n]];
if(t>=aZ&&t<q) ev[b]|=1u<<lA[t];}}for(a f=0;f<b;f++)
if(ev[b] & (1u<<f)) ev[b]|=ev[f];}jT[k]=l[aZ-1];dQ[k]=l[bh[k]];for(a b=0;b<=k;b++){a d=jT[b];for(a f=0;f<=k;f++){
a p=dQ[f];C y=G[d*512+p];f4[b][f]=(a)(y>>12);e w=-b8(y,aW);if(b==f||(d!=g&&p!=g&&!aF(dF[d],p))) w=1e4;av[(b+1)*(k+2)+f+1]=w;if(b<k&&f<k){
v B=cz[b]*cB[f]-cz[f]*cB[b];f8[b][f]=B>0&&!(ev[f] & (1u<<b))&&ek[b]>=ge[f]+hl[f]?B:0;}}}k2(k+1,av,iF);
for(a b=0;b<=k;b++) for(a f=0;f<=k;f++){e B=av[(b+1)*(k+2)+f+1]-i1[b+1]-i2[f+1];cd[b][f]=B>0?B:0;a c=f;W(c&&cd[b][ed[b][c-1]]>cd[b][f]){
ed[b][c]=ed[b][c-1];c--;}ed[b][c]=f;}for(a f=0;f<=k;f++) for(a b=0;b<=k;b++){a c=b;W(c&&cd[bv[f][c-1]][f]>cd[b][f]){
bv[f][c]=bv[f][c-1];c--;}bv[f][c]=b;}cQ=cd[k][0]+cd[k-1][k];v jQ=0;for(a b=0;b<k;b++){if(b) cQ+=cd[b-1][b];
for(a f=b+1;f<k;f++) jQ+=f8[b][f];}cQ+=(e)jQ*bw;kl=cQ;i7=jQ+(aI-aR);
iR=(e)(a2+bC)+1e-9-f4[k][0]-f4[k-1][k];mS=aW;v mU=0;for(a b=0;b<k;b++){if(b)iR-=f4[b-1][b];
for(a f=0;f<b;f++)mU+=f8[b][f]+f8[f][b];}kf=mU<=i7;a cJ=bh[k]-aZ;memset(fl,0,(cJ+1)*S(*fl));
for(a b=0;b<k;b++)if(ek[b]<cJ)fl[ek[b]+1]|=1u<<b;for(a b=1;b<=cJ;b++)fl[b]|=fl[b-1];b5(jj);mO=iP=0;
me(k,(1u<<k)-1,0,0,0,0,0);}j A lW(a aZ,a k,e aE){for(a b=0;b<=k;b++) bh[b]=aZ+b;jD(k,aE);}
j A nL(e aE){a fO[512],a7[512],qa[512];for(a dR=0;ay()<aE;dR++){a k=10+dR%9;if(k>g) k=g;a gA=k+2+aY((C)bF(),35);if(gA>g) gA=g;
a q=1+aY((C)bF(),g-gA+1),o=q+gA;aG(aD);memset(qa+q,0,gA*S(a));for(a h=0;bs&&h<4;h++){
L ak short *jF=cl[aY((C)bF(),bs)];for(a i=1;i<g;i++) a7[jF[i-1]]=jF[i];a7[jF[g-1]]=g;
for(a i=q+1;i<o;i++) qa[i]+=a7[l[i-1]]!=l[i];}bh[0]=q;bh[k]=o;a jc=0;for(a i=q+1;i<o;i++) fO[jc++]=i;for(a f=1;f<k;f++){a er=0;
e ae=-1e90;for(a c=0;c<4;c++){a k4=aY((C)bF(),jc),i=fO[k4];e cn=(e)qa[i]/g-I[i-1];if(cg) cn-=c2[l[i-1]]+c3[l[i]];
if(cn>ae){ae=cn;er=k4;}}a i=fO[er],m=f;fO[er]=fO[--jc];W(i<bh[m-1]){bh[m]=bh[m-1];m--;}bh[m]=i;}e ms=ay()+0.0003;
jD(k,ms<aE?ms:aE);}}j A oo(e aE){if(!bs)r;a du[512],a7[512],eN[512+2];
a bW=aY((C)bF(),bs),oC=bs%37?37:1;af d1[1024]={0};aG(aD);for(a fm=0;fm<bs&&ay()<aE;fm++){
L ak short *bU=cl[(bW+fm*oC)%bs];for(a f=0;f<g;f++){du[bU[f]]=f+1;a7[bU[f]]=f+1<g?bU[f+1]:g;}a cf=1,iU=0,di=0;
eN[0]=1;for(a i=1;i<=g;i++){a d=l[i];if(du[d]>iU)iU=du[d];if(i<g&&a7[d]!=l[i+1])eN[++di]=i+1;if(iU!=i)K;if(i>cf){
if(eN[di]!=i+1)eN[++di]=i+1;L a cJ=22;a bq=di>cJ?aY((C)bF(),di-cJ+1):0;a bA=di>cJ?bq+cJ:di;if(bA-bq>=3){a k=0;
if(!bq&&cf>1)bh[k++]=cf-1;for(a f=bq;f<=bA;f++)bh[k++]=eN[f];if(bA==di&&i<g)bh[k++]=i+2;af aJ=0xcbf29ce484222325ULL;
for(a f=0;f<k;f++)aJ=(aJ^(ak)bh[f])*0x100000001b3ULL;ak m=(ak)(aJ^(aJ>>36))&1023;if(d1[m]!=aJ){d1[m]=aJ;e dU=ay(),m8=cs;
if(dU>=aE)r;jD(k-1,fmin(aE,dU+.00024));if(cs>m8){aG(aD);memset(d1,0,S(d1));ai;}}}}cf=i+1;di=0;eN[0]=cf;}}}
j A mm(L a *bU,L a *as){a a7[512],es[512],du[512],aj[512+2];v cz[512+1],cB[512+1],bt,c0,av;
cw(as,&bt,&c0,&av);cz[0]=cB[0]=0;for(a b=1;b<=g;b++){a d=as[b];du[d]=b;a7[as[b-1]]=d;es[d]=as[b-1];
cz[b]=cz[b-1]+ah[d];cB[b]=cB[b-1]+am[d];}a7[as[g]]=g;for(a b=g;b>0;b--){a ld=b-(b&-b);cz[b]-=cz[ld];cB[b]-=cB[ld];}
for(a b=1;b<g;b++){a d=bU[b],ki=du[d],dQ=a7[g],bq=es[d],bA=a7[d];if(d!=dQ){a X=bU[b-1];C bO=G[X*512+dQ]+G[bq*512+d]+G[d*512+bA];
C dB=G[X*512+d]+G[d*512+dQ]+G[bq*512+bA];bt+=(a)(dB>>12)-(a)(bO>>12);c0+=(a)(dB&4095)-(a)(bO&4095);v bP=0,lO=0;
for(a f=ki-1;f;f-=f&-f){bP+=cz[f];lO+=cB[f];}av+=ah[d]*lO-am[d]*bP;}for(a f=ki;f<=g;f+=f&-f){cz[f]-=ah[d];cB[f]-=am[d];}
a7[bq]=bA;es[bA]=bq;if(d!=dQ&&av<=aI&&cV(bt,c0,av)>cs){aQ(aj,bU,(b+1)*S(a));a i=b;
for(a p=a7[g];p!=g;p=a7[p]) aj[++i]=p;aj[g+1]=g;if(dy(aj)){cs=cV(bt,c0,av);bS(aD,aj);}}}}j A oJ(e aE){
if(!bs) r;a bU[512+2],as[512+2];bU[0]=bU[g+1]=g;a bW=aY((C)bF(),bs);for(a c=0;c<bs&&ay()<aE;c++){a jO=(bW+c)%bs;
for(a f=1;f<=g;f++) bU[f]=cl[jO][f-1];bS(as,aD);mm(bU,as);mm(as,bU);}}j a kq=300;j e na=0.3,kp;
typedef struct {af ey[8],h;e c6,aH,jt,jp;a cY,ds,X;} c7;j A m9(a *q,a k,a m,L e *s){a ag=0,F=k-1;W(ag<F){
e i=s[q[(ag+F)>>1]];a b=ag,f=F;W(b<=f){W(s[q[b]]>i) b++;W(s[q[f]]<i) f--;if(b<=f){a z=q[b];q[b]=q[f];q[f]=z;b++;f--;}}
if(m<=f) F=f;V if(m>=b) ag=b;V ai;}}j a m7(a *bP,e fz){j af j4[512];j a g5[512],cu[512],mt[512][16],lv[512];
j e eM[512];e aW=cg?gb:1.0/((e)(a2+bC)+1e-9),iv=-1e300;a bQ=kq,a3=bQ*24,e2=1,aM=1,hY=0,c,d,p,bX=0;W(e2<2*a3) e2 <<= 1;
for(d=0;d<g;d++){af u=(af)(d+7)*0x9E3779B97F4A7C15ULL;u ^= u>>29;u*=0xBF58476D1CE4E5B9ULL;j4[d]=u ^ (u>>32);g5[d]=d;cu[d]=d;}qsort(g5,(Q)g,S(a),fX);
for(d=1;d<g;d++){a s=cu[d],f=d;W(f>0&&R[cu[f-1]]>R[s]){cu[f]=cu[f-1];f--;} cu[f]=s;}for(d=0;d<g;d++){D c6[16];a k=0;eM[d]=0;
for(p=0;p<g;p++) if(p!=d&&aF(dF[p],d)){e s=b8(G[p*512+d],aW);if(s>eM[d]) eM[d]=s;}
for(p=0;p<g;p++) if(aF(dF[d],p)) i6(mt[d],c6,&k,16,p,(D)b8(G[d*512+p],aW));lv[d]=k;}
c7 *al=(c7 *)malloc(S(c7)*(Q)bQ),*gk=(c7 *)malloc(S(c7)*(Q)bQ);e *eU=(e *)malloc(S(e)*(Q)a3);
a *cc=(a *)malloc(S(a)*(Q)a3*3),*hb=cc+a3,*jM=hb+a3;af *g7=(af *)malloc(S(af)*(Q)a3);a *e3=(a *)calloc((Q)e2*2,S(a)),*i0=e3+e2;
a *fM=(a *)malloc(S(a)*(Q)bQ*(Q)(g+1)*2),*kj=fM+(Q)bQ*(Q)(g+1);if(!al||!gk||!eU||!cc||!g7||!e3||!fM) r 0;
memset(al,0,S(c7));al[0].X=g;al[0].aH=(e)cL;for(d=0;d<g;d++){al[0].jt+=ax[d];al[0].jp+=eM[d];}for(c=0;c<g;c++){a ap=0,i=c+1,i9,z,b;
if((c & 7)==0&&ay()>fz) ai;hY++;for(z=0;z<aM;z++){c7 *aa=&al[z];a fU[48],dT=0,cm,m;W(aa->ds<g&&aF(aa->ey,cu[aa->ds])) aa->ds++;
W(aa->cY<g&&aF(aa->ey,g5[aa->cY])) aa->cY++;if(aa->ds<g&&R[cu[aa->ds]]<i) K;if(aa->ds<g&&R[cu[aa->ds]]==i) fU[dT++]=cu[aa->ds];V {
if(aa->X<g) for(m=0;m<lv[aa->X];m++) fU[dT++]=mt[aa->X][m];cm=0;
for(m=aa->cY;m<g&&cm<24&&dT<44;m++){a u=g5[m];if(aF(aa->ey,u)) K;cm++;if(Z[u]<=i){fU[dT++]=u;if(cm>=3&&dT>=20) ai;}}cm=0;
for(m=aa->ds;m<g&&cm<8&&dT<48;m++){a u=cu[m];if(aF(aa->ey,u)) K;cm++;if(Z[u]<=i) fU[dT++]=u;if(cm>=2) ai;}}for(m=0;m<dT;m++){a u=fU[m],n,lx=1;af aJ;
e ar,ex;C h;if(aF(aa->ey,u)||Z[u]>i||R[u]<i) K;for(n=Y[u];n<Y[u+1];n++) if(!aF(aa->ey,be[n])){lx=0;ai;}if(!lx) K;
aJ=(aa->h ^ j4[u])*0x100000001B3ULL+(af)u;ar=aa->c6+(aa->X<g?b8(G[aa->X*512+u],aW):0.0)-ax[u]*aa->aH*bw;
ex=ar-(aa->jt-ax[u])*(aa->aH+aN[u])*bw+aa->jp-eM[u];h=(C)(aJ>>20) & (C)(e2-1);W(i0[h]==hY&&g7[e3[h]]!=aJ) h=(h+1) & (C)(e2-1);
if(i0[h]==hY){b=e3[h];if(ex>eU[b]){eU[b]=ex;cc[b]=z;hb[b]=u;} K;}if(ap>=a3) K;i0[h]=hY;e3[h]=ap;g7[ap]=aJ;eU[ap]=ex;cc[ap]=z;hb[ap]=u;ap++;}}
if(!ap) ai;for(b=0;b<ap;b++) jM[b]=b;i9=ap<bQ?ap:bQ;if(ap>bQ) m9(jM,ap,bQ,eU);for(b=0;b<i9;b++){a w=jM[b],u=hb[w];c7 *aa=&gk[b],*hM=&al[cc[w]];*aa=*hM;
hX(aa->ey,u);aa->h ^= j4[u];aa->c6+=(hM->X<g?b8(G[hM->X*512+u],aW):0.0)-ax[u]*hM->aH*bw;aa->aH+=aN[u];aa->jt-=ax[u];aa->jp-=eM[u];aa->X=u;
fM[(Q)(c+1)*bQ+b]=cc[w];kj[(Q)(c+1)*bQ+b]=u;}{c7 *oI=al;al=gk;gk=oI;}aM=i9;}if(c==g) for(a z=0;z<aM&&z<64;z++){a aj[512+2],o=z,t;v aV,aU,aP;e M;
for(t=g;t>=1;t--){aj[t]=kj[(Q)t*bQ+o];o=fM[(Q)t*bQ+o];}aj[0]=aj[g+1]=g;cw(aj,&aV,&aU,&aP);M=cV(aV,aU,aP);
if(aP<=aI&&M>iv&&dy(aj)){iv=M;bS(bP,aj);bX=1;}}kp=iv;free(al);free(gk);free(eU);free(cc);free(g7);free(e3);free(fM);r bX;}
j A lP(L a *i){j char bP[512*8];a m,k=0;
	for (m = 1; m <= g; m++) k += sprintf(bP + k, m < g ? "%d " : "%d\n", i[m] + 1);
fwrite(bP,1,(Q)k,stdout);}
#define m2 1.2
#define mZ 4.3
j a N[52];j v lC;j a hK,lB;j char *volatile n8;j a lE[512+2];
j L ak char hL[]={39,2,31,4,32,4,33,4,34,4,35,3,36,3,37,1,255};j a fr(e d,e hC,a a8){a s=(a)(d*hC+0.5);r s<0?0:s>a8?a8:s;}
j a aq(e d,a a8){r fr(d,(e)a8,a8);}j a jr(v s){a n=0;W((s>>(n+1))>0) n++;r 2*n+(2*s>=(3LL<<n));}
j a go(e ny,e mL,e mN,a a8){r mL>0&&mN>0?aq((ny/sqrt(mL*mN)+1.0)*0.5,a8):a8/2;}
j a gq(L e *s,L a *c1,L char *c5,a a8){e k=0,d3=0,gC=0,mw=0,my=0,mx=0;a b;for(b=0;b<g;b++) if(!c5||c5[b]){
e d=s[b],p=(e)c1[b];k+=1;d3+=d;gC+=p;mw+=d*d;my+=p*p;mx+=d*p;}if(k<2) r a8/2;d3/=k;gC/=k;r go(mx/k-d3*gC,mw/k-d3*d3,my/k-gC*gC,a8);}
j a gp(L a *h,a a8,e by){e w=0;a s;for(s=0;s<a8;s++){w+=(e)h[s];if(w>=by) ai;}r s;}
j e lD(e d){r log(d)*1.4426950408889634;}j A oh(L a *ae){j a bY[512],aw[512],c1[512],hq[100001],iX[1001];
j e jH[512],iH[512],jG[512],iG[512],gI[512];j char k1[512];v lu=0,ke=0;a b,f,c,n,y,fi=0,c9=0,hJ=0,gl=0,hO=0,mg=1;
v cc=0,mv=0,mI=0,eV=0,iI=0,a9=0,aH,aV,aU,aP;v jJ=0,hU=0,l7=0,ma=0,l8=0;v l4=0,l5=0,d3=0,dY=0,dt=0,l2=0,mp=0,fy=0,l3=0,a8=0;
e dS=g>1?g-1:1,bx=(e)g*dS,o=(e)aI,lz=0,cy,cI,bE,cH,B,aL=0,b7=0,fH=0,fI=0;N[0]=g-1;N[1]=da/5;N[39]=(g-1+6) & 3;
for(b=0;b<g;b++) for(y=0;y<8;y++) cc+=ju(bz[b][y]);N[2]=aq(sqrt((e)cc/(0.5*bx)),63);for(c=0;c<g;c++){a x=gE[c];if(!aw[x]) aw[x]=1;if(aw[x]>c9) c9=aw[x];
for(n=ab[x];n<ab[x+1];n++) if(aw[aT[n]]<aw[x]+1) aw[aT[n]]=aw[x]+1;}N[7]=aq(sqrt((e)(c9-1)/dS),60);for(b=0;b<g;b++){
if(br[b]>1||bm[b]<g){fi++;mv+=bm[b]-br[b]+1;k1[b]=1;if(br[b]==bm[b]) lu++;}gI[b]=(e)(br[b]+bm[b]);mI+=R[b]-Z[b]+1;}N[3]=aq((e)fi/(e)g,31);
N[4]=fi?fr(lD((e)mv/(e)fi),7.0,63):0;N[5]=fr(lD((e)mI/(e)g),7.0,63);N[50]=fi?aq((e)lu/(e)fi,7):0;for(b=0;b<g;b++) for(f=b+1;f<g;f++)
if(aF(bz[b],f)||aF(bz[f],b)||R[b]<Z[f]||R[f]<Z[b]) lz+=1;N[6]=aq(lz/(0.5*bx),63);for(b=0;b<g;b++) bY[b]=b;qsort(bY,(Q)g,S(a),fX);
for(b=0;b<g;b++) c1[bY[b]]=b;N[49]=gq(gI,c1,k1,15);for(b=0;b<g;b++) for(f=0;f<g;f++) if(aF(bz[b],f)&&c1[b]<c1[f]) ke++;
N[51]=cc?aq((e)ke/(e)cc,60):30;aH=cL;for(b=0;b<g;b++){a d=bY[b];eV+=(v)am[d]*aH;aH+=ah[d];}aH=cL;
for(b=g-1;b>=0;b--){a d=bY[b];iI+=(v)am[d]*aH;aH+=ah[d];}for(b=0;b<g;b++){a9+=(v)gO[b]*ah[b];
jJ+=ah[b];hU+=am[b];l7+=(v)ah[b]*ah[b];ma+=(v)am[b]*am[b];l8+=(v)ah[b]*am[b];if(ah[b]>gl) gl=ah[b];if(am[b]>hO) hO=am[b];if(!ah[b]) hJ++;}eV+=a9;iI+=a9;a9+=cL*hU;
B=(e)(iI-eV);N[8]=B>0?fr(sqrt(o>(e)eV?(o-(e)eV)/B:0.0),110.0,126):127;N[9]=fr((e)lC/o,50.0,63);N[11]=aq((e)a9/o,31);
N[12]=aq((e)eV/o,60);N[24]=jr((v)gl+1);N[25]=gl?aq((e)jJ/((e)g*(e)gl),7):0;N[26]=jr((v)hO);
N[27]=aq((e)hU/((e)g*(e)hO),7);N[28]=jr(cL)>>1;N[29]=!hJ?0:20*hJ<g?1:4*hJ<g?2:3;{e jf=(e)jJ/g,jg=(e)hU/g;
N[30]=go((e)l8/g-jf*jg,(e)l7/g-jf*jf,(e)ma/g-jg*jg,60);}for(b=0;b<g;b++){v qc=0;for(f=0;f<g;f++) if(b!=f){
v z=G[b*512+f]>>12,F=G[b*512+f] & 4095,oA=G[f*512+b]>>12,ot=G[f*512+b] & 4095;l4+=z;l5+=z*z;d3+=z*oA;dY+=F;dt+=F*F;l2+=F*ot;mp+=z*F;if(!z) fy++;if(!F) l3++;if(z%1000) mg=0;
if(z>qc) qc=z;jH[b]+=(e)z;iH[f]+=(e)z;jG[b]+=(e)F;iG[f]+=(e)F;hq[z]++;iX[F]++;}a8+=qc;}cy=(e)l4/bx;cI=(e)l5/bx-cy*cy;
bE=(e)dY/bx;cH=(e)dt/bx-bE*bE;if(cI<0) cI=0;if(cH<0) cH=0;for(b=0;b<g;b++){B=jH[b]/dS;aL+=B*B;B=iH[b]/dS;b7+=B*B;B=jG[b]/dS;fH+=B*B;B=iG[b]/dS;fI+=B*B;}
aL=aL/g-cy*cy;b7=b7/g-cy*cy;fH=fH/g-bE*bE;fI=fI/g-bE*bE;N[13]=aq(cy/100000.0,63);N[14]=aq(sqrt(cI)/50000.0,31);N[15]=go((e)d3/bx-cy*cy,cI,cI,15);
N[16]=aq(sqrt(cH)/500.0,15);N[17]=go((e)mp/bx-cy*bE,cI,cH,15);N[18]=aq(bE/1000.0,60);N[22]=go((e)l2/bx-bE*bE,cH,cH,15);
N[31]=cI>0&&aL>0?aq(sqrt(aL/cI),15):0;N[32]=cI>0&&b7>0?aq(sqrt(b7/cI),15):0;N[33]=cH>0&&fH>0?aq(sqrt(fH/cH),15):0;N[34]=cH>0&&fI>0?aq(sqrt(fI/cH),15):0;
N[35]=aq(sqrt((e)fy/bx),7);N[36]=aq(sqrt((e)l3/bx),7);N[37]=mg;N[38]=aq((e)a8/(100000.0*(e)g),60);N[23]=aq((e)a2/(100000.0*(e)g),60);
N[40]=aq((e)gp(hq,100000,0.5*bx)/100000.0,31);N[41]=aq((e)gp(hq,100000,0.9*bx)/100000.0,63);N[42]=aq((e)gp(hq,100000,0.99*bx)/100000.0,63);
N[43]=aq((e)gp(iX,1000,0.1*bx)/1000.0,63);N[44]=aq((e)gp(iX,1000,0.01*bx)/1000.0,60);N[45]=gq(jH,c1,0,15);N[46]=gq(iH,c1,0,15);
N[47]=gq(jG,c1,0,15);N[48]=gq(iG,c1,0,15);N[19]=gy | (eu>0)<<1 | fS<<2 | lB<<3 | (hK>0)<<4 | (hK>1)<<5 | fW<<6;
cw(ae,&aV,&aU,&aP);N[10]=fr(sqrt((e)aP<o?1.0-(e)aP/o:0.0),31.0,31);N[20]=aq((e)aV/(100000.0*dS),63);N[21]=aq((e)aU/(1000.0*dS),63);}
#define db (512 / (5+1)+1)
j a cW[512+2];j a ck[db],hN[db][32];j v gt[db][32],gs[db][32],gr[db][32];j e fn[db][32];
j a lQ(a z,L a *bZ,v *ar,v *n,v *w){a c,x,es=cW[z-1];v aH=0;C y;*ar=0;*n=0;*w=0;for(c=0;c<5;c++){a q=cW[z+bZ[c]];
if(z+c<br[q]||z+c>bm[q]) r 0;for(x=0;x<c;x++) if(aF(bz[q],cW[z+bZ[x]])) r 0;y=G[es*512+q];*ar+=(v)(y>>12);*n+=(v)(y & 4095);*w+=(v)am[q]*aH;aH+=ah[q];
es=q;}y=G[es*512+cW[z+5]];*ar+=(v)(y>>12);*n+=(v)(y & 4095);r 1;}j A oe(a o,a z,e f6,e aW){a bZ[5],g8,c,k=0,b;v f2,kR,ky,ar,n,w;
for(c=0;c<5;c++) bZ[c]=c;lQ(z,bZ,&f2,&kR,&ky);for(g8=0;g8<3125;g8++){a H=0,s=g8,gv=0;e ag;for(c=0;c<5;c++){bZ[c]=s%5;s/=5;H|=1<<bZ[c];gv|=bZ[c]<<(3*c);}
if(H!=31||!lQ(z,bZ,&ar,&n,&w)) K;ar-=f2;n-=kR;w-=ky;ag=(e)w*f6+2e-6*(e)n-(e)ar*aW;if(k==32&&ag>=fn[o][32-1]) K;b=k<32?k++:32-1;
W(b>0&&fn[o][b-1]>ag){fn[o][b]=fn[o][b-1];hN[o][b]=hN[o][b-1];gt[o][b]=gt[o][b-1];gs[o][b]=gs[o][b-1];gr[o][b]=gr[o][b-1];b--;}
fn[o][b]=ag;hN[o][b]=gv;gt[o][b]=ar;gs[o][b]=n;gr[o][b]=w;}ck[o]=k;}j a of(L a *as,C fA,e h1){j a t[512+2],c5[db],dV[db];
j e mD[32768],mF[32768];j v cF[32768];j char mC[db];a ci=0,fh=0,ep=0,hI=1,o,f,c,x,oB=0;v ie,j6,j5,iC=0;C O=(1u<<25)-1;
e f6=1.0/(e)aI,mJ=(e)(a2+100000LL*(g-1)),aW,ct=0;aQ(cW,as,(Q)(g+2)*S(a));cW[0]=g;cW[g+1]=g;cw(cW,&ie,&j6,&j5);
aW=1.0/((e)(a2+ie)+1e-9);W(1+(5+1)*ci+5-1<=g){oe(ci,1+(5+1)*ci,f6,aW);ci++;}W(ct<37.0){a bR=-1;e kx=0,s;
for(o=0;o<ci;o++) if(!mC[o]&&ck[o]>1){s=0;for(c=0;c<ck[o];c++) s+=fn[o][c];s/=ck[o];if(bR<0||s<kx){bR=o;kx=s;}}if(bR<0) ai;mC[bR]=1;c5[fh++]=bR;
ct+=log((e)ck[bR])*1.4426950408889634;}if(ct<26.0) r 0;W(ep<fh&&hI*ck[c5[ep]]<=32768) hI*=ck[c5[ep++]];for(f=0;f<hI;f++){a s=f;v ar=0,n=0,w=0;
for(c=0;c<ep;c++){o=c5[c];x=s%ck[o];s/=ck[o];ar+=gt[o][x];n+=gs[o][x];w+=gr[o][x];}mD[f]=(e)ar;cF[f]=w;mF[f]=exp(-(e)w*f6-2e-6*(e)n);if(w<iC) iC=w;}
for(;;){v ar=ie,n=j6,w=j5;if((oB++ & 3)==0&&ay()>h1) ai;for(c=ep;c<fh;c++){o=c5[c];x=dV[c];ar+=gt[o][x];n+=gs[o][x];w+=gr[o][x];}if(w+iC<=aI){
e fB=(e)(a2+ar),dd=100.0/mJ*exp(-(e)w*f6-2e-6*(e)n)*1e10;for(f=0;f<hI;f++){e s=dd*(fB+mD[f])*mF[f],bL;v f9=(v)s;if(((C)f9 & O)!=fA) K;
bL=s-(e)f9;if(bL>0.08&&bL<0.42&&w+cF[f]<=aI){v aV,aU,aP;e lS;a F=f;aQ(t,cW,(Q)(g+2)*S(a));for(c=0;c<fh;c++){a z,gv;o=c5[c];z=1+(5+1)*o;
if(c<ep){x=F%ck[o];F/=ck[o];} V x=dV[c];gv=hN[o][x];for(x=0;x<5;x++) t[z+x]=cW[z+(gv>>(3*x) & 7)];}if(!dy(t)) K;cw(t,&aV,&aU,&aP);
lS=100.0*((e)(a2+aV)/mJ)*exp(-(e)aP/(e)aI)*exp(-0.002*((e)aU/1000.0));s=lS*1e10;f9=(v)s;bL=s-(e)f9;if(((C)f9 & O)==fA&&bL>0.07&&bL<0.43){
aQ(lE,t,(Q)(g+2)*S(a));r 1;}}}}for(c=ep;c<fh;c++){if(++dV[c]<ck[c5[c]]) ai;dV[c]=0;}if(c==fh) ai;}r 0;}j A og(L a *iO){
C fA=0;a c,gg,bX;Q fy;char *i;oh(iO);for(c=0;hL[c]<255;c+=2) fA=fA<<hL[c+1] | ((C)N[hL[c]] & ((1u<<hL[c+1])-1));bX=of(iO,fA,mZ);
gg=N[38];if(gg>60) gg=60;if(!bX) gg=63;fy=(Q)(3*(gg+4))<<20;i=(char *)malloc(fy);if(i){memset(i,1,fy);n8=i;}lP(bX?lE:iO);}a main(A){
j a aZ[512+2],mb[512+2];a b,n,e1=0;e bf=m2,aB,cE;kJ=clock();on();bw=1.0/(e)aI;bc=bw*bN;
for(b=0;b<g;b++){aN[b]=(e)ah[b];ax[b]=(e)am[b];}oc();bl=ab[g]>0;for(b=0;b<g;b++) if(br[b]>1||bm[b]<g) bu=1;cx=bl | bu;
{a ln=0;for(b=0;b<g;b++) if((e)(bm[b]-br[b])<0.1*g) ln++;fS=ln>=nh*g;}for(b=0;b<4096;b++) hx[b]=log(((e)b+0.5)/(e)4096);for(b=0;b<1024;b++){
a B=(a)exp(log((e)(g>2?g-1:1)+0.999)*((e)b+0.5)/1024.0);iK[b]=(ak short)(B<1?1:(B>g-1&&g>1?g-1:B));}gf=kz>0?(a)(kz*g)+4:0;if(cx&&g>=40){
e aO=0,mn=0,kL=0;a lF=0,c4=(g+47)/48;for(a d=0;d<g;d+=c4) for(a p=d+c4;p<g;p+=c4){e x=G[d*512+p]>>12,s=G[p*512+d]>>12;
aO+=x+s;mn+=x*x+s*s;kL+=x*s;lF++;}e li=aO*aO/(2*lF),gB=mn-li;if(gB>0&&2*kL-li>0.55*gB){gy=1;k9=16;}}if(g<=20){
for(b=0;b<g;b++){hj[b]=0;for(n=Y[b];n<Y[b+1];n++) hj[b]|=1u<<be[n];}}if(g<=10){f0[0]=g;f0[g+1]=g;kV(1,g,0,0,0,cL,0);
if(iM&&dy(iL)){lP(iL);r 0;}}nE(aZ);aZ[0]=g;aZ[g+1]=g;if(g<=20){j a fZ[512+2];
if(nD(fZ)){fZ[0]=g;fZ[g+1]=g;aQ(aZ,fZ,S(fZ));}}for(b=0;b<g;b++) g4[b]=b;qsort(g4,(Q)g,S(a),nv);aG(aZ);ha(0.4);{
j a gT[512+2];v dd=aR;bS(aZ,l);oz(gT);gT[0]=g;gT[g+1]=g;aG(gT);ha(0.6);if(aR>=dd) aG(aZ);}lC=aR;
if(aR>aI){e fw=nr,cF=bf-0.1;for(b=1;b<(1<<12);b++){jL[b]=(ak char)(jL[b>>1]+(b & 1));hW[b]=(ak char)((b & 1)?0:hW[b>>1]+1);}bT=1;
jK(cF);if(aR>aI){ha(cF);jK(cF);}gz();dl=0;cU();W(aR>aI&&ay()<cF){e gD=ay(),oE=gD+fw<cF?gD+fw:cF;
aB=kA();dC(gD,oE,aB*nt,aB*nu);if(aR>aI){aG(aD);ha(cF);jK(cF);cU();}fw*=nq;}bT=0;bS(aZ,l);
aG(aZ);}if(aR<=aI){bS(mb,l);e1=1;}if(e1){dl=0;cU();aB=kA();cE=ay();if(eP<0){a d,p;e w=0;
for(d=0;d<g;d++) for(p=d+1;p<g;p++) if(aF(bz[d],p)||aF(bz[p],d)||R[d]<Z[p]||R[p]<Z[d]) w+=1;ly=g>1?w/(0.5*g*(g-1)):0;eP=g>=lk&&ly>=nd;
lB=eP;eP=0;}if(bf-cE<0.5){dC(cE,bf,aB*nk,aB*eR);} V if(g<lk){a jI=g<=30?6:2,F;for(F=0;F<jI;F++){
e q=cE+(bf-cE)*F/jI,o=cE+(bf-cE)*(F+1)/jI;if(F>0) aG(aD);dC(q,o,aB*eQ,aB*eR);}} V {e eA=aB*eQ,b3=aB*nj;
if(h8&&jZ&&lK){e iW=0;a d,p;for(d=0;d<g;d++){C H=0;for(p=0;p<g;p++) if(aF(dF[d],p)&&(G[d*512+p]>>12)>H) H=G[d*512+p]>>12;iW+=(e)H;}
kw();gh=la*bN;kh(1.0/((e)a2+kZ*iW+1e-9));if(eu<0){j e dc[512],bR[512];
e aW=1.0/((e)a2+kZ*iW+1e-9),dx=1e300,eC=-1e300,bG=0,ft=0,jN=0,fs=0,B;for(d=0;d<g;d++){dc[d]=-1e300;bR[d]=-1e300;}for(d=0;d<g;d++) for(p=0;p<g;p++) if(d!=p){
e s=b8(G[d*512+p],aW);if(s<dx) dx=s;if(s>eC) eC=s;if(s>dc[d]) dc[d]=s;if(s>bR[p]) bR[p]=s;}for(d=0;d<g;d++){bG+=dc[d];ft+=dc[d]*dc[d];jN+=bR[d];fs+=bR[d]*bR[d];}
ft=ft/g-bG*bG/g/g;fs=fs/g-jN*jN/g/g;B=sqrt(ft>fs?(ft>0?ft:0):(fs>0?fs:0))/(eC-dx+1e-300);eu=B>ol;}}if(kq>0){j a dc[512+2];
if(m7(dc,ay()+na)){hK=1;if(kp>eg){hK=2;aG(dc);cU();}}}cE=ay();if(iS>0) dC(cE,cE+(bf-cE)*iS,aB*eQ,aB*eR);
if(iS>0){a m,kB=0;for(m=0;m<40;m++) kB+=gS[m];if(kB>=nY){e le=log(eR/eQ);nI();b3=aB*eQ*exp(le*lR(m4));if(b3<aB*eR) b3=aB*eR;
if(b3>aB*mA) b3=aB*mA;eA=aB*eQ*exp(le*lR(m5));if(eA<aB*mz) eA=aB*mz;if(eA<2.0*b3) eA=2.0*b3;}}aG(aD);if(h8&&jZ){
if(!lK) kw();od(0.8);gh=la*bN;kh(1.0/((e)(a2+dk)+1e-9));}{e h2,jV;aG(aD);nF(1.0/(a2+bC+1e-9));
if(fW) iN();h2=ay();jV=bf-(bf-h2)*(oi+(eP?kt:0.0));ee=1;if(gy){eA*=1.6;b3*=1.5;}dC(h2,jV,eA,b3);ee=2;aG(aD);
if(eP){ku(jV+(bf-h2)*kt);aG(aD);dC(ay(),bf-nf*bf,b3,b3*lT);aG(aD);ku(bf);} V
dC(ay(),bf,b3,b3*lT);}}}if(e1&&dl&&g>=40){L e aE=bf+0.08;aG(aD);e dU=ay();
if(dU<bf-0.10) dC(dU,bf,aB*0.04,aB*0.004);aG(aD);bc=bw;nx(aE);oJ(fmin(aE,ay()+0.025));for(a fm=0;ay()<aE;fm++){
a k=14+3*(fm%5);aG(aD);a aZ=1+aY((C)bF(),g-k+1);e fw=ay()+0.001;lW(aZ,k,fw<aE?fw:aE);}}if(dl&&e1&&g>10){
e aE=bf+0.112;if(g<=28){aG(aD);lW(1,g,aE);} V nL(aE);}if(e1&&dl&&bs&&g>=40)
oo(bf+.122);og(dl&&dy(aD)?aD:e1?mb:dl?aD:aZ);r 0;}
