/* CF 2291A. See tools/solution_dev.cpp. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>
#ifdef __SSE2__
#include <emmintrin.h>
#endif
#define f double
#define j static
#define s return
#define a int
#define L continue
#define ag unsigned
#define B float
#define T sizeof
#define S const
#define Y while
#define a4 inline
#define aW memcpy
#define z void
#define W size_t
#define am break
#define P else
typedef long long x;typedef ag long long ad;typedef ag a A;
#define bR(jc) memset((jc),0,T(jc))
#define e9 (16+4)
j a g0;j a j2=8,gH=4;
#define lx 4.76
#define i7 2.68
j a i,c6;j x ef,aV,bu;j a ax[512],aD[512],hs[512];j A H[512*512];j a ab[512],R[512];j a b4[512],b3[512];j a gw[5008],gx[5008];
j a ac[512+1],aU[5008],V[512+1],a2[5008];j ad ck[512][8],f6[512][8];j ad dc[512][8];j a hc[512];j clock_t jD;
#ifdef _WIN64
typedef struct {ag long ab,R;} fd;
extern z *m9(z) __asm__("GetCurrentProcess");
extern a na(z *, fd *, fd *, fd *, fd *) __asm__("GetProcessTimes");
#endif
j f av(z){f v;v=(f)(clock()-jD)/CLOCKS_PER_SEC;
#ifdef _WIN64
{fd p,q,m,y;if(na(m9(),&p,&q,&m,&y)){f w=(((f)m.R+(f)y.R)*4294967296.0+(f)m.ab+(f)y.ab)*1e-7;s w>v-i7?w:v-i7;}}
#endif
s v;}j ad d5=0x9E3779B97F4A7C15ULL;j a4 ad bp(z){d5 ^= d5>>12;d5 ^= d5<<25;d5 ^= d5>>27;s d5*0x2545F4914F6CDD1DULL;}
j a4 a aL(A I,a k){s (a)(((ad)I*(ad)(A)k)>>32);}j a ky(ad c){a w=0;Y(c){c&=c-1;w++;} s w;}
j a4 a aJ(S ad *q,a b){s (a)((q[b>>6]>>(b & 63)) & 1ULL);}j a4 z g5(ad *q,a b){q[b>>6]|=1ULL<<(b & 63);}j char *bb;
j W eG,aR;j z mK(z){W aP=(W)1<<22,k=0;bb=(char *)malloc(aP+1);for(;;){W md=fread(bb+k,1,aP-k,stdin);k+=md;if(k<aP) am;
aP <<= 1;bb=(char *)realloc(bb,aP+1);}bb[k]=0;eG=k;aR=0;}
j a4 z kV(z) { Y (aR < eG && (ag char)bb[aR] <= ' ') aR++; }
j x cl(z){x u=0;kV();
	Y (aR < eG && bb[aR] >= '0' && bb[aR] <= '9') u = u * 10 + (bb[aR++] - '0');
s u;}j a iD(z){a u=0;kV();
	Y (aR < eG && bb[aR] >= '0' && bb[aR] <= '9') u = u * 10 + (bb[aR++] - '0');
u*=1000;
	if (aR < eG && bb[aR] == '.') {
a kg=100;aR++;
	Y (aR < eG && bb[aR] >= '0' && bb[aR] <= '9') {
	u += (bb[aR++] - '0') * kg;
kg/=10;}}s u;}j z mL(z){a b,e;mK();i=(a)cl();ef=cl();aV=cl();bu=0;for(b=0;b<i;b++){bu+=iD();
ax[b]=(a)cl();aD[b]=(a)cl();hs[b]=(a)cl();}for(b=0;b<i;b++) for(e=0;e<i;e++) H[b*512+e]=(A)iD()<<12;
for(b=0;b<i;b++) for(e=0;e<i;e++) H[b*512+e]|=(A)iD();c6=(a)cl();if(c6>5008-8) c6=5008-8;for(b=0;b<c6;b++){gw[b]=(a)cl()-1;gx[b]=(a)cl()-1;}
for(b=0;b<i;b++){b4[b]=(a)cl();b3[b]=(a)cl();}free(bb);}j z mE(z){
j a bN[512+1],d3[5008],ex[512+1],h7[512],fN[512],j0[512],gI[5008],gJ[5008];a b,d,v,kG=0,gY=0,eN=0;for(b=0;b<c6;b++) bN[gw[b]+1]++;for(b=0;b<i;b++) bN[b+1]+=bN[b];
aW(ex,bN,T(bN));for(b=0;b<c6;b++) d3[ex[gw[b]]++]=gx[b];for(b=0;b<c6;b++) h7[gx[b]]++;for(b=0;b<i;b++) if(!h7[b]) fN[gY++]=b;Y(kG<gY){a y=fN[kG++];
j0[y]=1;for(d=bN[y];d<bN[y+1];d++) if(--h7[d3[d]]==0) fN[gY++]=d3[d];}for(b=0;b<i;b++) if(!j0[b]) fN[gY++]=b;aW(hc,fN,T(a)*(W)i);
for(d=i-1;d>=0;d--){a y=hc[d],o;for(o=bN[y];o<bN[y+1];o++){a u=d3[o];for(v=0;v<8;v++) ck[y][v]|=ck[u][v];g5(ck[y],u);}}
for(b=0;b<i;b++){a u;for(u=0;u<i;u++) if(aJ(ck[b],u)) g5(f6[u],b);}for(b=0;b<i;b++){ad iX[8];a o;bR(iX);
for(o=bN[b];o<bN[b+1];o++) for(v=0;v<8;v++) iX[v]|=ck[d3[o]][v];for(o=bN[b];o<bN[b+1];o++) if(!aJ(iX,d3[o])){gI[eN]=b;gJ[eN]=d3[o];eN++;}}bR(ac);bR(V);
for(b=0;b<eN;b++){ac[gI[b]+1]++;V[gJ[b]+1]++;}for(b=0;b<i;b++){ac[b+1]+=ac[b];V[b+1]+=V[b];}aW(ex,ac,T(ac));
for(b=0;b<eN;b++) aU[ex[gI[b]]++]=gJ[b];aW(ex,V,T(V));for(b=0;b<eN;b++) a2[ex[gJ[b]]++]=gI[b];for(b=0;b<i;b++){a eQ=0,X=0;
for(v=0;v<8;v++){eQ+=ky(f6[b][v]);X+=ky(ck[b][v]);}ab[b]=b4[b]>eQ+1?b4[b]:eQ+1;R[b]=b3[b]<i-X?b3[b]:i-X;}for(d=0;d<i;d++){a y=hc[d],o;
for(o=ac[y];o<ac[y+1];o++) if(ab[aU[o]]<ab[y]+1) ab[aU[o]]=ab[y]+1;}for(d=i-1;d>=0;d--){a y=hc[d],o;
for(o=ac[y];o<ac[y+1];o++) if(R[y]>R[aU[o]]-1) R[y]=R[aU[o]]-1;}for(b=0;b<i;b++){a n;for(n=0;n<i;n++){a p,q,cZ=1;if(n==b||aJ(ck[n],b)) L;
for(v=0;v<8&&cZ;v++) if(ck[b][v] & f6[n][v]) cZ=0;if(!cZ) L;p=ab[b]>ab[n]-1?ab[b]:ab[n]-1;q=R[b]<R[n]-1?R[b]:R[n]-1;if(p<=q) g5(dc[b],n);}}}
j a l[512+2];j a C[512+1];j f Q[512+2],O[512+2];j f aF[512+1],ar[512+1];j a an[512+2],ao[512+2];j B J[512*512],dC[512*512];
j B G[512+2];j a gM=-1;j x bm,dP,aI,cS;j f dQ,bj,a0,bO,di;j f bB=1.0;j f io=0.03,kf=200.0;
j a eP,fG;j a bI;j a ay[512+2];j f cd;j a cT;j a dA[512+2];j B ha[512+2];
j f gL[4096];j a df[512+1][e9],dd[512+1][e9],cx[512+1],cw[512+1];j B dg[512+1][e9],de[512+1][e9];
j z dl(S a *g,x *bt,x *bs,x *br){x bA=0,o=0,w=0,bF=ef;a m;for(m=1;m<=i;m++){a c=g[m];w+=(x)aD[c]*bF+(x)hs[c]*ax[c];bF+=ax[c];
if(m>1){A v=H[g[m-1]*512+c];bA+=(x)(v>>12);o+=(x)(v & 4095);}}*bt=bA;*bs=o;*br=w;}j f cA(x bt,x bs,x br){
s log((f)(bu+bt)+1e-9)-(f)br*bj-2e-6*(f)bs;}j a4 f bT(A lm,f au){s (lm>>12)*au-2e-6*(lm&4095);}
j f fK[512],eH[512];j a gl;j z l8(f au){f iT=0,k2=0,ji=0;
for(a c=0;c<i;c++) for(a n=0;n<i;n++) if(c!=n){f u=bT(H[c*512+n],au);fK[c]+=u;eH[n]+=u;iT+=u;k2+=u*u;}f hz=iT/(i*(i-1));
for(a c=0;c<i;c++){f bE=fK[c]/(i-1)-hz;f h6=eH[c]/(i-1)-hz;ji+=bE*bE+h6*h6;fK[c]=0.8*bE;eH[c]=0.8*h6;}
f fR=k2-iT*hz;gl=fR>0&&ji*(i-1)>0.16*fR;}j z hR(z){a c,n,g;if(bI){if(gM!=0){bR(J);bR(dC);gM=0;}
for(g=0;g<=i;g++) G[g]=0;s;}{f bn=1.0/((f)(bu+bm)+1e-9);cS=bm;gM=1;for(c=0;c<i;c++){S A *v=H+c*512;B *a1=J+c*512;if(gl){
f bE=fK[c];for(n=0;n<i;n++)a1[n]=(B)(bT(v[n],bn)-bE-eH[n]);a1[i]=dC[i*512+c]=(B)-bE;J[i*512+c]=dC[c*512+i]=(B)-eH[c];
}P for(n=0;n<i;n++) a1[n]=(B)(bT(v[n],bn));}for(c=0;c<i;c+=16) for(n=0;n<i;n+=16){a nb=c+16<i?c+16:i,nc=n+16<i?n+16:i,y,u;
for(y=c;y<nb;y++) for(u=n;u<nc;u++) dC[u*512+y]=J[y*512+u];}}for(g=0;g<=i;g++) G[g]=J[l[g]*512+l[g+1]];}j a4 a j8(z){f D=(f)(bm-cS);
if(D<0) D=-D;s D>0.01*((f)(bu+cS)+1.0);}j z fP(z){dQ=bI?-(f)aI*bj:cA(bm,dP,aI);
bO=bI?1e300:(f)(aV-aI);}j z kA(z);j z dH(a p,a q);j z aA(S a *d0){a g;l[0]=i;l[i+1]=i;
Q[0]=0;O[0]=0;for(g=1;g<=i;g++){a c=d0[g];l[g]=c;C[c]=g;Q[g]=Q[g-1]+ax[c];O[g]=O[g-1]+aD[c];an[g]=g-b4[c];ao[g]=b3[c]-g;}
dl(l,&bm,&dP,&aI);if(bI||gM!=1||j8()) hR();P for(g=0;g<=i;g++) G[g]=J[l[g]*512+l[g+1]];a0=bj*bB;fP();kA();
dH(1,i);}j z bH(a *ld,S a *mc){aW(ld,mc,(i+2)*T(*ld));}j a4 z cz(z){if(bO<0) s;
if(!cT||dQ>cd){cT=1;cd=dQ;bH(ay,l);}}j a a9,bh,cg;j a bz[512+1],bo[512+1];j z kC(a y){
a o,K=i+1,p=i;for(o=ac[y];o<ac[y+1];o++){a F=aU[o],r=C[F];if(r<K){K=r;p=F;}}bz[y]=p;}j z kB(a v){a o,aj=0,p=i+1;
for(o=V[v];o<V[v+1];o++){a F=a2[o],r=C[F];if(r>aj){aj=r;p=F;}}bo[v]=p;}j z kA(z){a c;C[i]=i+1;C[i+1]=0;
for(c=0;c<i;c++){kC(c);kB(c);}}j a4 z iy(a u){a d=C[u],o;for(o=V[u];o<V[u+1];o++){a y=a2[o];if(d<C[bz[y]]) bz[y]=u;}
for(o=ac[u];o<ac[u+1];o++){a v=aU[o];if(bo[v]==u) kB(v);}}j a4 z iz(a u){a d=C[u],o;
for(o=ac[u];o<ac[u+1];o++){a v=aU[o];if(d>C[bo[v]]) bo[v]=u;}for(o=V[u];o<V[u+1];o++){a y=a2[o];if(bz[y]==u) kC(y);}}
j a lh(a b,a e,a m){a aK=e-b+1,as=m-e,g,o;if(bh){for(g=b;g<=e;g++) if(ao[g]<as) s 0;for(g=e+1;g<=m;g++) if(an[g]<aK) s 0;}
if(!a9) s 1;if(aK<=as){for(g=b;g<=e;g++){a y=l[g],K=C[bz[y]];if(K>m) L;if(K>e) s 0;
for(o=ac[y];o<ac[y+1];o++){a r=C[aU[o]];if(r>e&&r<=m) s 0;}}} P {for(g=e+1;g<=m;g++){a u=l[g],aj=C[bo[u]];if(aj<b) L;if(aj<=e) s 0;
for(o=V[u];o<V[u+1];o++){a r=C[a2[o]];if(r>=b&&r<=e) s 0;}}}s 1;}j z f7(a b,a e,a m){a aK=e-b+1,as=m-e,g;if(aK<=as){
aW(dA,l+b,T(a)*(W)aK);memmove(l+b,l+e+1,T(a)*(W)as);aW(l+b+as,dA,T(a)*(W)aK);} P {
aW(dA,l+e+1,T(a)*(W)as);memmove(l+b+as,l+b,T(a)*(W)aK);aW(l+b,dA,T(a)*(W)as);}for(g=b;g<=m;g++){
a c=l[g];C[c]=g;Q[g]=Q[g-1]+aF[c];O[g]=O[g-1]+ar[c];an[g]=g-b4[c];ao[g]=b3[c]-g;}if(bh) dH(b,m);if(a9){a E=b+as;
if(as<=aK){for(g=b;g<E;g++) iy(l[g]);}P {for(g=E;g<=m;g++) iz(l[g]);}}}j z jI(a b,a e,a m,f M){
a p=l[b-1],q=l[b],w=l[e],D=l[e+1],o=l[m],K=l[m+1];a aK=e-b+1,as=m-e;A cq=H[p*512+q]+H[w*512+D]+H[o*512+K],b9=H[p*512+D]+H[o*512+q]+H[w*512+K];
if(aK>1) aW(ha,G+b,T(B)*(W)(aK-1));if(as>1) memmove(G+b,G+e+1,T(B)*(W)(as-1));
if(aK>1) aW(G+b+as,ha,T(B)*(W)(aK-1));G[b-1]=J[p*512+D];G[b+as-1]=J[o*512+q];G[m]=J[w*512+K];f7(b,e,m);
bm+=(x)(b9>>12)-(x)(cq>>12);dP+=(x)(b9 & 4095)-(x)(cq & 4095);aI+=(x)M;fP();cz();}j a4 a ja(f D){if(D>=0) s 1;
s D>di*gL[bp()>>52];}j a hd(a b,a e,a m){f ls=Q[e]-Q[b-1],lu=O[e]-O[b-1],lt=Q[m]-Q[e],lv=O[m]-O[e];
f M=lt*lu-ls*lv,D;if(M>0){eP++;if(M>bO){fG++;s 0;}}D=(f)J[l[b-1]*512+l[e+1]]+(f)J[l[m]*512+l[b]]+(f)J[l[e]*512+l[m+1]]
- (f)G[b-1]-(f)G[e]-(f)G[m]-M*a0;if(!ja(D)) s 0;if(!lh(b,e,m)) s 0;jI(b,e,m,M);s 1;}
j z g8(a p,a q,f M){a c=l[p],n=l[q],hi=l[p-1],hk=l[p+1],hl=l[q-1],hm=l[q+1],g;A cq=H[hi*512+c]+H[c*512+hk]+H[hl*512+n]+H[n*512+hm];
A b9=H[hi*512+n]+H[n*512+hk]+H[hl*512+c]+H[c*512+hm];f l4=aF[n]-aF[c],l5=ar[n]-ar[c];l[p]=n;l[q]=c;C[n]=p;C[c]=q;if(a9){iy(n);iz(c);}
G[p-1]=J[hi*512+n];G[p]=J[n*512+hk];G[q-1]=J[hl*512+c];G[q]=J[c*512+hm];for(g=p;g<q;g++){Q[g]+=l4;O[g]+=l5;}
an[p]=p-b4[n];ao[p]=b3[n]-p;an[q]=q-b4[c];ao[q]=b3[c]-q;if(bh){dH(p,p);dH(q,q);}
bm+=(x)(b9>>12)-(x)(cq>>12);dP+=(x)(b9 & 4095)-(x)(cq & 4095);aI+=(x)M;bO-=M;}j z jJ(a p,a q,f M){g8(p,q,M);fP();cz();}
j a m4(a p,a q){a c,n,cR;f kO,kP,M,D;if(p>q){a d=p;p=q;q=d;}if(p==q) s 0;if(q==p+1) s hd(p,p,q);c=l[p];n=l[q];cR=q-p;
if(ao[p]<cR||an[q]<cR) s 0;if(a9&&(C[bz[c]]<=q||C[bo[n]]>=p)) s 0;kO=Q[q-1]-Q[p];kP=O[q-1]-O[p];
M=(ar[c]-ar[n])*kO+(aF[n]-aF[c])*kP+aF[n]*ar[c]-aF[c]*ar[n];if(M>0){eP++;if(M>bO){fG++;s 0;}}
D=(f)J[l[p-1]*512+n]+(f)J[n*512+l[p+1]]+(f)J[l[q-1]*512+c]+(f)J[c*512+l[q+1]]
- (f)G[p-1]-(f)G[p]-(f)G[q-1]-(f)G[q]-M*a0;if(!ja(D)) s 0;jJ(p,q,M);s 1;}
#define bS(k)
j a hF[512/16+2],hE[512/16+2];j a m8=48;j f mn=1.5;j z dH(a p,a q){a d,y;for(d=p>>4;d<=q>>4;d++){
a hf=d<<4,iW=hf+15,in=1<<30,im=1<<30;if(hf<1) hf=1;if(iW>i) iW=i;for(y=hf;y<=iW;y++){if(ao[y]<in) in=ao[y];if(an[y]<im) im=an[y];}hF[d]=in;hE[d]=im;}}
j a gP(S a *u,S a *fm,a p,a q){a E=1<<30,d;if(q-p<24){for(d=p;d<=q;d++) if(u[d]<E) E=u[d];bS((q-p+2)>>1);s E;}{a el=(p+15)>>4,fk=(q+1)>>4;
for(d=p;d<(el<<4);d++) if(u[d]<E) E=u[d];for(d=el;d<fk;d++) if(fm[d]<E) E=fm[d];for(d=fk<<4;d<=q;d++) if(u[d]<E) E=u[d];bS(8+((fk-el)>>1));}s E;}
j a dv,dw,e2,ei,dD,et,dL,hv,hJ,fp,iC,gZ,mH;j f id=0;j a mo(a g,a r,a *mi,a *mf){a fa=r-1-g,bc=i,ba=1,d,o;
if(bh){if(an[r]<fa) bc=r-1;if(ao[g]<fa) ba=g+1;}if(a9){if(C[bo[l[r]]]>g) bc=r-1;if(C[bz[l[g]]]<r) ba=g+1;}if(bc<r&&ba>g) s 0;for(d=g+1;d<r;d++){
if(bh){if(r-1+ao[d]<bc) bc=r-1+ao[d];if(g+1-an[d]>ba) ba=g+1-an[d];}if(a9){a y=l[d],K=C[bz[y]],aj=C[bo[y]];if(K<=bc){
if(K<r){K=i+1;for(o=ac[y];o<ac[y+1];o++){a t=C[aU[o]];if(t>=r&&t<K) K=t;}}if(K-1<bc) bc=K-1;}if(aj>=ba){
if(aj>g){aj=0;for(o=V[y];o<V[y+1];o++){a t=C[a2[o]];if(t<=g&&t>aj) aj=t;}}if(aj+1>ba) ba=aj+1;}}if(bc<r&&ba>g){bS(d-g);s 0;}}bS(fa);if(bh){
for(d=r;d<=bc&&an[d]>=fa;d++){}bS(d-r);bc=d-1;for(d=g;d>=ba&&ao[d]>=fa;d--){}bS(g-d);ba=d+1;if(bc<r&&ba>g) s 0;}*mi=bc;*mf=ba;s 1;}
j z kM(z){hv=dw-1+gP(ao,hF,dv+1,dw-1);hJ=dv+1-gP(an,hE,dv+1,dw-1);fp=1;}j a4 a mv(a m){Y(ei<m){a d=ei+1;
if(dD) s 0;bS(1);gZ++;if(bh&&an[d]<e2){dD=1;s 0;}if(a9){a v=l[d],aj=C[bo[v]],o;if(aj>dv){if(aj<dw){dD=1;s 0;}
for(o=V[v];o<V[v+1];o++){a t=C[a2[o]];if(t>dv&&t<dw){dD=1;s 0;}}}}ei=d;}if(bh){if(!fp) kM();if(m>hv) s 0;}s 1;}
j a4 a mx(a b){Y(et>b){a d=et-1;if(dL) s 0;bS(1);gZ++;if(bh&&ao[d]<e2){dL=1;s 0;}if(a9){a u=l[d],K=C[bz[u]],o;
if(K<dw){if(K>dv){dL=1;s 0;}for(o=ac[u];o<ac[u+1];o++){a t=C[aU[o]];if(t>dv&&t<dw){dL=1;s 0;}}}}et=d;}
if(bh){if(!fp) kM();if(b<hJ) s 0;}s 1;}j a da,db,ga,f8,dF,ek,fU,fV;j a ff[512+2],fg[512+2],gc[512+2],gb[512+2];
j a mm(a g,a r){a eK=r,eJ=g-1,o;da=g;db=r;if(bh){if(g-ao[r]>eK) eK=g-ao[r];if(r-1+an[g]<eJ) eJ=r-1+an[g];}if(a9){a n=l[r],c=l[g];
if(C[bz[n]]<=g){a aj=0;for(o=ac[n];o<ac[n+1];o++){a t=C[aU[o]];if(t<=g&&t>aj) aj=t;} if(aj>eK) eK=aj;}
if(C[bo[c]]>=r){a K=i+1;for(o=V[c];o<V[c+1];o++){a t=C[a2[o]];if(t>=r&&t<K) K=t;} if(K-1<eJ) eJ=K-1;}}if(eK>eJ) s 0;
ga=eK;f8=eJ;dF=r-1;ek=g+1;fU=r-1;fV=g+1;ff[r-1]=0;fg[g+1]=1<<30;gc[r-1]=1<<30;gb[g+1]=1<<30;s 1;}j a4 a mw(a e){a o;if(e<ga||e>f8) s 0;
if(a9){if(dF<e&&ek>e+1){if(ff[dF]>e||fg[ek]<=e) s 0;if(e-dF<=ek-e-1){Y(dF<e){a d=++dF,t=ff[d-1],y=l[d];
if(C[bz[y]]<=da) for(o=ac[y];o<ac[y+1];o++){a v=C[aU[o]];if(v<=da&&v>t) t=v;}ff[d]=t;bS(1);if(t>e) s 0;}} P {Y(ek>e+1){
a d=--ek,E=fg[d+1],u=l[d];if(C[bo[u]]>=db) for(o=V[u];o<V[u+1];o++){a v=C[a2[o]];if(v>=db&&v<E) E=v;}fg[d]=E;bS(1);if(E<=e) s 0;}}}
if(dF>=e){if(ff[e]>e) s 0;}P if(fg[e+1]<=e) s 0;}if(bh){if(da-db>=m8) s gP(ao,hF,db,e)>=da-e&&gP(an,hE,e+1,da)>=e-db+1;
if(gc[fU<e?fU:e]<da-e||gb[fV>e+1?fV:e+1]<e-db+1) s 0;Y(fU<e){a d=++fU,E=gc[d-1];if(ao[d]<E) E=ao[d];gc[d]=E;bS(1);if(E<da-e) s 0;}
Y(fV>e+1){a d=--fV,E=gb[d+1];if(an[d]<E) E=an[d];gb[d]=E;bS(1);if(E<e-db+1) s 0;}}s 1;}
#define ca (2*e9+16)
j a bV[ca],by[ca],bW[ca],gk[ca];j f bx[ca],bw[ca],eu[ca];j B cM[ca],cN[ca],cO[ca];j a g7[512+2],k3[512+2],d8;
#define f3(lA,fk){ a cb=(lA),cc=(fk),ea=l[cb],ec=l[cc],cR=cc-cb;\
if((!bh||(ao[cb]>=cR&&an[cc]>=cR))&&(!a9||(C[bz[ea]]>cc&&C[bo[ec]]<cb))){ \
f M=(ar[ea]-ar[ec])*(Q[cc-1]-Q[cb])+(aF[ec]-aF[ea])*(O[cc-1]-O[cb])+aF[ec]*ar[ea]-aF[ea]*ar[ec];\
bV[k]=cb;by[k]=-1;bW[k]=cc;bw[k]=M;\
bx[k]=(f)J[l[cb-1]*512+ec]+(f)J[ec*512+l[cb+1]]+(f)J[l[cc-1]*512+ea]+(f)J[ea*512+l[cc+1]] \
- (f)G[cb-1]-(f)G[cb]-(f)G[cc-1]-(f)G[cc]-M*a0;k++;} }
#define lL 0.1
j a gh;j a gX(a k,a Z,a aa,a p){a ai=Z+p-1,aw=aa+p-1,D=aa-Z,d,o;f hp,hr,ho,hq,fb,fc,M;if(Z<1||aw>i||aa<ai+2||k>=ca) s k;
for(d=0;d<p;d++){a y=l[Z+d],u=l[aa+d];if(ao[Z+d]<D||an[aa+d]<D) s k;if(a9){
if(C[bz[y]]<=aw) for(o=ac[y];o<ac[y+1];o++){a t=C[aU[o]];if(t>ai&&t<=aw) s k;}
if(C[bo[u]]>=Z) for(o=V[u];o<V[u+1];o++){a t=C[a2[o]];if(t>=Z&&t<aa) s k;}}}
hp=Q[ai]-Q[Z-1];hr=O[ai]-O[Z-1];ho=Q[aw]-Q[aa-1];hq=O[aw]-O[aa-1];fb=Q[aa-1]-Q[ai];fc=O[aa-1]-O[ai];
M=(hr-hq)*fb+(ho-hp)*fc+ho*hr-hp*hq;bV[k]=Z;by[k]=-4;bW[k]=aa;gk[k]=p;bw[k]=M;
bx[k]=(f)J[l[Z-1]*512+l[aa]]+(f)J[l[aw]*512+l[ai+1]]+(f)J[l[aa-1]*512+l[Z]]+(f)J[l[ai]*512+l[aw+1]]
- (f)G[Z-1]-(f)G[ai]-(f)G[aa-1]-(f)G[aw]-M*a0;s k+1;}j a gS[512+1],gR[512+1];j a jY=4,jZ=2;j a em=24;
#define f0(k,cX){ bf=(k);dE=cr=0;if(e6!=1){ a dU=(cX);if(dU>(k)) dU=(k);bf=jY<dU ? jY : dU;dE=dU;cr=dU+jZ<(k) ? dU+jZ : (k);} }
#define fZ for(I=0;I<2;I++) for(d=I ? dE : 0;d<(I ? cr : bf);d++)
j a4 a hh(S B *u,a p,a q,a cD){S B *v=u+p;a k=q-p+1,b,m=-1;B gQ=1e30f;
#ifdef __SSE2__
if(k>=8){__m128 E=_mm_loadu_ps(v);for(b=4;b+4<=k;b+=4) E=_mm_min_ps(E,_mm_loadu_ps(v+b));E=_mm_min_ps(E,_mm_loadu_ps(v+k-4));E=_mm_min_ps(E,_mm_shuffle_ps(E,E,0x4E));
E=_mm_min_ps(E,_mm_shuffle_ps(E,E,0x11));a cH=cD?-4:4;for(b=cD?k-4:0;b>=0&&b+4<=k;b+=cH){ag t=(ag)_mm_movemask_ps(_mm_cmpeq_ps(_mm_loadu_ps(v+b),E));
if(t) s p+b+(cD?31-__builtin_clz(t):__builtin_ctz(t));}gQ=_mm_cvtss_f32(E);for(b+=cD?3:0;b>=0&&b<k;b+=cD?-1:1)
if(v[b]==gQ) s p+b;}
#endif
for(a h=0;h<k;h++){b=cD?k-1-h:h;if(v[b]<gQ){gQ=v[b];m=p+b;}}s m;}j a kN(a c,a n,f c5,a e6){a g=C[c],r=C[n],k=0,d,I,bf,dE,cr;
f aq;if(r==g+1) s 0;d8++;if(r>g+1){a q=l[g+1],w=l[r-1],eR=cw[q],al=cx[w];
f fb=Q[r-1]-Q[g],fc=O[r-1]-O[g],is=Q[r-1],ix=O[r-1],iq=Q[g],iw=O[g];S B *eF=dC+q*512,*eT=J+w*512,*lj=de[q],*lk=dg[w];
S a *fB=dd[q],*mk=df[w];if(cg){dv=g;dw=r;e2=r-1-g;gZ=0;iC=mn*(f)e2*(f)e2>id||(++mH & 31)==0;
if(iC){ei=r-1;et=g+1;dD=0;dL=0;fp=0;}P {a bc=i,ba=1;if(!mo(g,r,&bc,&ba)){eR=0;al=0;bc=r-1;ba=g+1;}
ei=bc;et=ba;dD=1;dL=1;fp=1;hv=i+1;hJ=0;}}aq=c5-(f)G[g]-(f)G[r-1];
#define f1(mj,fW,fX){ a dY=(mj);if(g7[dY]!=d8&&(!cg||mv(dY))){ f M=(Q[dY]-is)*fc-fb*(O[dY]-ix);g7[dY]=d8;\
{ B aY=(fW),aZ=(fX);bV[k]=g+1;by[k]=r-1;bW[k]=dY;bw[k]=M;cM[k]=(B)c5;cN[k]=aY;cO[k]=aZ;\
bx[k]=aq+(f)aY+(f)aZ-(f)G[dY]-M*a0;k++;} } }
#define f2(mg,fW,fX){ a dW=(mg);if(k3[dW]!=d8&&(!cg||mx(dW))){ f M=fb*(iw-O[dW-1])-(iq-Q[dW-1])*fc;k3[dW]=d8;\
{ B a7=(fW),aY=(fX);bV[k]=dW;by[k]=g;bW[k]=r-1;bw[k]=M;cM[k]=a7;cN[k]=aY;cO[k]=(B)c5;\
bx[k]=aq+(f)a7+(f)aY-(f)G[dW-1]-M*a0;k++;} } }
for(d=0;d<3&&r+d<=i;d++) f1(r+d,eF[l[r+d]],eT[l[r+d+1]])
for(d=0;d<3&&g-d>=1;d++) f2(g-d,eF[l[g-d-1]],eT[l[g-d]])
if(cg&&dD&&dL&&ei<r&&et>g){eR=0;al=0;}P if(em>0){a cu,at=r+em;if(at>i) at=i;cu=hh(G,r+3,at,0);if(cu>=0) f1(cu,eF[l[cu]],eT[l[cu+1]])
at=g-em;if(at<1) at=1;cu=hh(G,at-1,g-4,1)+1;if(cu>0) f2(cu,eF[l[cu-1]],eT[l[cu]])}f0(eR,gR[q])
fZ {a eX=C[fB[d]];if(eX>=r) f1(eX,lj[d],eT[l[eX+1]])
P if(eX<g) f2(eX+1,lj[d],eT[l[eX+1]])}f0(al,gS[w])
fZ {a eY=C[mk[d]];if(eY>r) f1(eY-1,eF[l[eY-1]],lk[d])
P if(eY<=g) f2(eY,eF[l[eY-1]],lk[d])}if(e6&&r>=g+3){f3(g+1,r) f3(g,r-1)}if(e6&&gh){a D=r-g-1,dK=ao[g+1]>=D&&an[r]>=D,fn=ao[g]>=D&&an[r-1]>=D;
if(dK | fn) for(d=2;d<=4;d++){if(dK) k=gX(k,g+1,r,d);if(fn) k=gX(k,g-d+1,r-d,d);}}if(cg&&iC) id+=((f)gZ*(f)e2-id)*(1.0/64.0);} P {
a p=l[r-1],K=l[g+1],eQ=cx[p],kn=cw[K];S B *fJ=J+p*512,*fx=dC+K*512,*m6=dg[p],*m7=de[K];S a *cW=df[p],*ml=dd[K];
f is=Q[r-1],ix=O[r-1],iq=Q[g],iw=O[g];if(cg&&!mm(g,r)){eQ=0;kn=0;ga=1;f8=0;}aq=c5-(f)G[r-1]-(f)G[g];
#define eg(mh,fX,fW){ a cV=(mh);if(g7[cV]!=d8&&(!cg||mw(cV))){ f M=(iq-Q[cV])*(O[cV]-ix)-(Q[cV]-is)*(iw-O[cV]);g7[cV]=d8;\
{ B a7=(fX),aZ=(fW);bV[k]=r;by[k]=cV;bW[k]=g;bw[k]=M;cM[k]=a7;cN[k]=(B)c5;cO[k]=aZ;\
bx[k]=aq+(f)a7+(f)aZ-(f)G[cV]-M*a0;k++;} } }
if(!cg||ga<=f8){for(d=0;d<3;d++){if(r+d<=g-1) eg(r+d,fJ[l[r+d+1]],fx[l[r+d]])
if(g-1-d>=r) eg(g-1-d,fJ[l[g-d]],fx[l[g-1-d]])}if(em>0&&g-r>7){a ct,at=r+em;if(at>g-4) at=g-4;ct=hh(G,r+3,at,0);
if(ct>=0) eg(ct,fJ[l[ct+1]],fx[l[ct]])
at=g-1-em;if(at<r+3) at=r+3;ct=hh(G,at,g-4,1);if(ct>=0) eg(ct,fJ[l[ct+1]],fx[l[ct]])}f0(eQ,gS[p])
fZ {a e=C[cW[d]]-1;if(e>=r&&e<=g-1) eg(e,m6[d],fx[l[e]])}f0(kn,gR[K])
fZ {a e=C[ml[d]];if(e>=r&&e<=g-1) eg(e,fJ[l[e+1]],m7[d])}}if(e6&&g<i) f3(r,g+1)
if(e6&&r>1) f3(r-1,g)
if(e6&&gh){a D=g+1-r,dK=g<i&&ao[r]>=D&&an[g+1]>=D,fn=r>1&&ao[r-1]>=D&&an[g]>=D;
if(dK | fn) for(d=2;d<=4;d++){if(dK&&r+d-1<g) k=gX(k,r,g+1,d);if(fn&&g-d+1>r) k=gX(k,r-d,g-d+1,d);}}}s k;}j f h3[512+2],h4[512+2],gs[512+2],gt[512+2],fA;
j a b1=0,hg=1;j B cB[512*512];j f j3=1.0,fF=1.0;j a iY=1,mA=1,kz=1;j f jT=0.93;
j a gn(S z *p,S z *q);j z js(z){j a a1[512];f *e8=(f *)malloc(T(f)*i*i);a p,q,w;if(!e8){iY=0;s;}
for(p=0;p<i;p++) a1[p]=p;qsort(a1,(W)i,T(a),gn);for(p=0;p<i;p++) for(w=0;w<i;w++){a y=a1[p],t=a1[w];
f D=(f)ax[y]*(f)aD[t]-(f)ax[t]*(f)aD[y];if(D<0) D=-D;if(mA&&w!=p){a lq=aJ(f6[y],t)||R[t]<ab[y],lr=aJ(ck[y],t)||ab[t]>R[y];
if(w>p?lq:lr) D=0;P if(w>p?lr:lq) D=1e30;}e8[p*i +w]=D;}for(p=0;p<i;p++){S f *hn=e8+p*i;cB[a1[p]*512+a1[p]]=0;for(q=p+1;q<i;q++){S f *i6=e8+q*i;
f aG=0;for(w=p+1;w<q;w++) aG+=hn[w]<i6[w]?hn[w]:i6[w];if(aG>1e30) aG=1e30;cB[a1[p]*512+a1[q]]=(B)(aG*bj);cB[a1[q]*512+a1[p]]=(B)((aG+hn[q])*bj);}}free(e8);}
j B fM[512][24];j z mF(f jk){a k=i<24?i:24;for(a b=1;b<=i;b++){a c=l[b];B *aC=fM[c];f ig=1e50;
for(a d=0;d<k;d++)aC[d]=1e30f;a bd=C[bo[c]]+1,bk=C[bz[c]]-1;if(bd<ab[c])bd=ab[c];if(bk>R[c])bk=R[c];for(a m=1;m<=i;m++){f a1,g;
if(m>=b){a1=Q[m]-Q[b];g=O[m]-O[b];}P {a1=Q[m-1]-Q[b-1];g=O[m-1]-O[b-1];}f b8=(ar[c]*a1-aF[c]*g)*bj;
a ke=m<bd?bd-m:m>bk?m-bk:0;if(ke){f cR=ke/(f)i;b8+=8*cR*cR/i+0.08/i;}a d=(m-1)*k/i;if(b8<aC[d])aC[d]=(B)b8;
if(b8<ig)ig=b8;}for(a d=0;d<k;d++)aC[d]-=(B)ig;}j B cf[2][2][512][24];for(a b5=0;b5<2;b5++)
aW(cf[0][b5],fM,T(fM));for(a cH=1;cH<=2;cH++){for(a b5=0;b5<2;b5++){B (*du)[24]=cf[(cH-1) & 1][b5];
B (*aT)[24]=cf[cH & 1][b5];for(a c=0;c<i;c++){B *aC=aT[c];for(a d=0;d<k;d++) aC[d]=1e25f;a cP=b5?cx[c]:cw[c];
for(a b=0;b<cP;b++){a n=b5?df[c][b]:dd[c][b];a p=b5?c:n,q=b5?n:c;B mq=(B)(-bT(H[p*512+q],fA)-gs[p+1]-gt[q+1]);
for(a d=0;d<k;d++){B b8=mq+du[n][d]*bB;if(b8<aC[d]) aC[d]=b8;}}B aS=aC[0];for(a d=1;d<k;d++) if(aC[d]<aS) aS=aC[d];for(a d=0;d<k;d++)
aC[d]=fM[c][d]+(B)(0.6/bB)*(aC[d]-aS);}}}j f fz[512][24];f g3[24],gO[24],jj[24],lc=0.1/i;for(a d=0;d<k;d++) g3[d]=1;
for(a c=0;c<i;c++){f aS=1e90;for(a d=0;d<k;d++){f u=cf[0][0][c][d]+cf[0][1][c][d]-fM[c][d];fz[c][d]=u;if(u<aS) aS=u;}for(a d=0;d<k;d++)
fz[c][d]=exp(fmax(-45.,(aS-fz[c][d])/lc));}for(a dq=0;dq<48;dq++){memset(gO,0,T(gO));for(a c=0;c<i;c++){f aG=0;
for(a d=0;d<k;d++) aG+=fz[c][d]*g3[d];f eI=1/aG;for(a d=0;d<k;d++) gO[d]+=fz[c][d]*eI;}for(a d=0;d<k;d++){a lQ=((d+1)*i+k-1)/k-(d*i+k-1)/k;
g3[d]=lQ/gO[d];}}for(a d=0;d<k;d++) jj[d]=-lc*0.65*log(g3[d]);for(a dy=0;dy<2;dy++) for(a c=0;c<i;c++){B *aC=cf[0][dy][c];
f aS=1e90;for(a d=0;d<k;d++){aC[d]+=(B)jj[d];if(aC[d]<aS) aS=aC[d];}for(a d=0;d<k;d++) aC[d]-=(B)aS;}j B fC[2][512][24];
f iO=0.055/i;for(a dy=0;dy<2;dy++) for(a c=0;c<i;c++){B *g=fC[dy][c];f aG=0;for(a d=0;d<k;d++){
g[d]=(B)exp(fmax(-45.,-cf[0][dy][c][d]/iO));aG+=g[d];}for(a d=0;d<k;d++) g[d]/=(B)aG;}for(a c=0;c<i;c++) for(a n=c+1;n<i;n++){
B ft=1e30f,fi=1e30f;for(a d=0;d<k;d++){B u=cf[0][0][c][d]+cf[0][1][n][d];if(u<ft) ft=u;u=cf[0][0][n][d]+cf[0][1][c][d];if(u<fi) fi=u;}
f i8=0,el=0;for(a d=0;d<k;d++){i8+=fC[0][c][d]*fC[1][n][d];el+=fC[0][n][d]*fC[1][c][d];}ft=.45*ft - .55*iO*log(k*i8+1e-40);
fi=.45*fi - .55*iO*log(k*el+1e-40);f bD=cB[c*512+n],cD=cB[n*512+c];f aq=bD<cD?bD:cD;if(aq<10){
cB[c*512+n]=(B)(bD+jk*(ft-aq));cB[n*512+c]=(B)(cD+jk*(fi-aq));}}}j a fE=0;
j z h8(a *ih,B *cI,a *aE,a aP,a n,B u){a d;if(*aE==aP&&u<=cI[aP-1]) s;d=*aE<aP?*aE:aP-1;
Y(d>0&&cI[d-1]<u){cI[d]=cI[d-1];ih[d]=ih[d-1];d--;}cI[d]=u;ih[d]=n;if(*aE<aP) (*aE)++;}j f cF[512+2],cG[512+2];j a e3=-1;
j a4 __attribute__((always_inline)) z jr(a c,a gE,a bi){a *h5=bi?dd[c]:df[c],*cX=bi?gR+c:gS+c;
a *cP=bi?cw+c:cx+c;B *i2=bi?de[c]:dg[c];S B *aC=(bi?dC:J)+c*512;if(gE){a k=0;for(a n=0;n<i;n++){
a p=bi?n:c,q=bi?c:n;if(!aJ(dc[p],q))L;B u=aC[n];if(b1&&hg){a m=p*512+q;A v=H[m];
u=(B)(bT(v,fA)-fF*(f)cB[m]+gs[p+1]+gt[q+1]);}h8(h5,i2,&k,j2,n,u);}*cX=k;}*cP=*cX;if(fE<=0||gH<=0)s;
a aS=C[c]-fE,h1=C[c]+fE,k=0;if(aS<1)aS=1;if(h1>i)h1=i;B bQ=-3e38f;for(a r=aS;r<=h1;r++){a n=l[r],p=bi?n:c,q=bi?c:n;
B u=aC[n];if(u<=bQ||n==c||!aJ(dc[p],q))L;a d=0;Y(d<*cX&&h5[d]!=n)d++;if(d<*cX)L;h8(h5+*cX,i2+*cX,&k,gH,n,u);
if(k==gH)bQ=i2[*cX+gH-1];}*cP+=k;}j z lM(a gE){for(a c=0;c<i;c++){jr(c,gE,0);jr(c,gE,1);}}
typedef struct {a b,e,m,r,E;f D,w,bK;B a7,aY,aZ;} hj;j a lR=12;j a jx=1;j f bU[512+1],cs[512+1],i0,ee;
j f mJ=0.085;j z hC(z){a c,d;for(c=0;c<i;c++){for(d=0;d<cx[c];d++) dg[c][d]=J[c*512+df[c][d]];
for(d=0;d<cw[c];d++) de[c][d]=J[dd[c][d]*512+c];bU[c]=-1e300;cs[c]=-1e300;
for(d=0;d<gS[c];d++) if((f)dg[c][d]>bU[c]) bU[c]=(f)dg[c][d];
for(d=0;d<gR[c];d++) if((f)de[c][d]>cs[c]) cs[c]=(f)de[c][d];}bU[i]=0;cs[i]=0;
if(b1){f I=1.0/(((f)(bu+cS)+1e-9)*fA);for(c=0;c<=i;c++){cF[c]=gs[c+1]*I;cG[c]=gt[c+1]*I;if(gl){cF[c]+=fK[c];cG[c]+=eH[c];}}}
i0=-1e300;for(c=0;c<i;c++) if(bU[c]>i0) i0=bU[c];ee=0;
for(c=0;c<i;c++){if(bU[c]>ee) ee=bU[c];if(cs[c]>ee) ee=cs[c];}}j z hy(a b,a e,a m,f M,B a7,B aY,B aZ){
a aK=e-b+1,as=m-e;{a p=l[b-1],q=l[b],w=l[e],D=l[e+1],o=l[m],K=l[m+1];A cq=H[p*512+q]+H[w*512+D]+H[o*512+K],b9=H[p*512+D]+H[o*512+q]+H[w*512+K];
bm+=(x)(b9>>12)-(x)(cq>>12);dP+=(x)(b9 & 4095)-(x)(cq & 4095);aI+=(x)M;}if(aK>1) aW(ha,G+b,T(B)*(W)(aK-1));
if(as>1) memmove(G+b,G+e+1,T(B)*(W)(as-1));if(aK>1) aW(G+b+as,ha,T(B)*(W)(aK-1));G[b-1]=a7;G[b+as-1]=aY;G[m]=aZ;
f7(b,e,m);bO-=M;}j z gg(a Z,a aa,a p,f M){a ai=Z+p-1,aw=aa+p-1,d,g;
A cq=H[l[Z-1]*512+l[Z]]+H[l[ai]*512+l[ai+1]]+H[l[aa-1]*512+l[aa]]+H[l[aw]*512+l[aw+1]],b9;
for(d=0;d<p;d++){a y=l[Z+d];l[Z+d]=l[aa+d];l[aa+d]=y;}for(d=0;d+1<p;d++){B K=G[Z+d];G[Z+d]=G[aa+d];G[aa+d]=K;}
b9=H[l[Z-1]*512+l[Z]]+H[l[ai]*512+l[ai+1]]+H[l[aa-1]*512+l[aa]]+H[l[aw]*512+l[aw+1]];G[Z-1]=J[l[Z-1]*512+l[Z]];G[ai]=J[l[ai]*512+l[ai+1]];
G[aa-1]=J[l[aa-1]*512+l[aa]];G[aw]=J[l[aw]*512+l[aw+1]];for(g=Z;g<=aw;g++){a c=l[g];Q[g]=Q[g-1]+aF[c];O[g]=O[g-1]+ar[c];
if(g<=ai||g>=aa){C[c]=g;an[g]=g-b4[c];ao[g]=b3[c]-g;}}dH(Z,ai);dH(aa,aw);if(a9) for(d=0;d<p;d++){iy(l[Z+d]);iz(l[aa+d]);}
bm+=(x)(b9>>12)-(x)(cq>>12);dP+=(x)(b9 & 4095)-(x)(cq & 4095);aI+=(x)M;bO-=M;}j z jw(z){fP();cz();}
j f dm,dS,dn;j a dT,fu,ez,gB,gC,eA;j hj ak,aH;
j z jz(a b,a e,a m,f M,f aO,B a7,B aY,B aZ){if(b==gB&&m==eA&&e==gC) s;
if(aO>dS&&M<=bO&&(eA<0||aO>1e-10||aO<-1e-10)){dS=aO;dT=1;ak.b=b;ak.e=e;ak.m=m;ak.D=aO-dm;ak.w=M;ak.a7=a7;ak.aY=aY;ak.aZ=aZ;s;}if(fu){
a bM=-1,bX=i,bZ=i;f v=1e300,bK;if(e3>0&&b1){
f fO=(f)a7+cF[l[b-1]]+cG[l[e+1]],e1=(f)aY+cF[l[m]]+cG[l[b]],kH=(f)aZ+cF[l[e]]+cG[l[m+1]];if(b>1){v=fO;bM=b-1;}
if(e1<v){v=e1;bM=b+(m-e)-1;}if(m<i&&kH<v){v=kH;bM=m;}bK=aO-v;} P {if(b>1){v=(f)a7;bM=b-1;bX=l[b-1];bZ=l[e+1];}
if((f)aY<v){v=(f)aY;bM=b+(m-e)-1;bX=l[m];bZ=l[b];}if(m<i&&(f)aZ<v){v=(f)aZ;bM=m;bX=l[e];bZ=l[m+1];}
bK=aO-v+(bU[bX]>cs[bZ]?bU[bX]:cs[bZ]);}if(bK<=dn) s;aH.b=b;aH.e=e;aH.m=m;aH.r=bM;aH.D=aO-dm;aH.w=M;aH.bK=bK;
aH.a7=a7;aH.aY=aY;aH.aZ=aZ;ez=1;dn=bK;}}
j z jA(a Z,a aa,a p,f M,f aO){a ai=Z+p-1,aw=aa+p-1;a ic=p==1?-1:-4;if(gC==ic&&Z==gB&&aa==eA) s;
if(aO>dS&&M<=bO&&(eA<0||aO>1e-10||aO<-1e-10)){dS=aO;dT=1;ak.b=Z;ak.e=ic;ak.m=aa;ak.E=p;ak.D=aO-dm;ak.w=M;s;}if(fu){a bM=-1,bX=i,bZ=i;
f v=1e300,bK,o;o=(f)J[l[Z-1]*512+l[aa]];if(Z>1){v=o;bM=Z-1;bX=l[Z-1];bZ=l[aa];}
o=(f)J[l[aw]*512+l[ai+1]];if(o<v){v=o;bM=ai;bX=l[aw];bZ=l[ai+1];}o=(f)J[l[aa-1]*512+l[Z]];if(o<v){v=o;bM=aa-1;bX=l[aa-1];bZ=l[Z];}
o=(f)J[l[ai]*512+l[aw+1]];if(aw<i&&o<v){v=o;bM=aw;bX=l[ai];bZ=l[aw+1];}bK=aO-v+(bU[bX]>cs[bZ]?bU[bX]:cs[bZ]);if(bK<=dn) s;
aH.b=Z;aH.e=ic;aH.m=aa;aH.E=p;aH.r=bM;aH.D=aO-dm;aH.w=M;aH.bK=bK;ez=1;dn=bK;}}j z jy(a c,a n,f c5){
a k=kN(c,n,c5,1==2||(1==1&&bh)||(1==3&&cg)?2:0),d,g1=e3>0&&b1;for(d=0;d<k;d++){if(by[d]<0) jA(bV[d],bW[d],by[d]==-4?gk[d]:1,bw[d],dm+bx[d]);
P {f aO=dm+bx[d];if(aO<=dS){if(!fu) L;if(!g1){B E=cM[d]<cN[d]?cM[d]:cN[d];if(cO[d]<E) E=cO[d];if(aO-(f)E+ee<=dn) L;}}
jz(bV[d],by[d],bW[d],bw[d],aO,cM[d],cN[d],cO[d]);}}}j a hL(a r,f aQ,a a6,f aN,a gT,a gU,a cY);
j a hK(f aQ,a a6,f aN){if(dT){if(ak.e==-4) gg(ak.b,ak.m,ak.E,ak.w);P if(ak.e<0) g8(ak.b,ak.m,ak.w);
P hy(ak.b,ak.e,ak.m,ak.w,ak.a7,ak.aY,ak.aZ);s 1;}if(ez&&aH.e<0){hj t=aH;if(t.e==-4) gg(t.b,t.m,t.E,t.w);P g8(t.b,t.m,t.w);
if(hL(t.r,aQ+t.D,a6+1,aN,t.b,t.e,t.m)) s 1;if(t.e==-4) gg(t.b,t.m,t.E,-t.w);P g8(t.b,t.m,-t.w);s 0;}if(ez){hj t=aH;
a as=t.m-t.e;B ms=G[t.b-1],mt=G[t.e],mu=G[t.m];hy(t.b,t.e,t.m,t.w,t.a7,t.aY,t.aZ);if(hL(t.r,aQ+t.D,a6+1,aN,t.b,t.b+as-1,t.m)) s 1;
hy(t.b,t.b+as-1,t.m,-t.w,ms,mt,mu);}s 0;}j a l9(a r,f aQ,a a6,f aN,a gT,a gU,a cY){
a w=l[r],K=l[r+1],d,g1=e3>0&&b1;f jS=aQ-(f)G[r]-aN;dm=aQ;dS=aN;dT=0;ez=0;dn=aN;gB=gT;gC=gU;eA=cY;fu=a6<lR-1;
for(d=0;d<cx[w];d++){a n=df[w][d];f fT=(f)dg[w][d];if(n==K||jS+fT+(g1?cG[n]-cG[K]:0.0)<=0) L;jy(w,n,fT);
if(jx&&dT) s hK(aQ,a6,aN);}for(d=0;d<cw[K];d++){a c=dd[K][d];f fT=(f)de[K][d];if(c==w||jS+fT+(g1?cF[c]-cF[w]:0.0)<=0) L;
jy(c,K,fT);if(jx&&dT) am;}s hK(aQ,a6,aN);}
j a kw[32];j f kx[32];j A jQ[512*512],lS;j B jR[512*512];
j a hL(a r,f aQ,a a6,f aN,a gT,a gU,a cY){a c=l[r],n=l[r+1],eE=c*512+n;f gN=aQ-aN;a mN=a6;
for(a e=1;e<mN;e++){if(kw[e]==eE&&kx[e]>=gN) s 0;}{kw[a6]=eE;kx[a6]=gN;}
A aB=(A)(l[r-1]+1)*0x9e3779b1u ^ (A)(l[r+2]+1)*0x85ebca6bu
^ (A)(r>>3)*0xc2b2ae35u;aB|=1;if(a6>0&&jQ[eE]==aB&&jR[eE]>=gN&&(++lS & 7)) s 0;
a kJ=l9(r,aQ,a6,aN,gT,gU,cY);if(!kJ){jQ[eE]=aB;jR[eE]=(B)gN;}s kJ;}
j a lf(a p,a q,f bQ){if(q<=p)s 0;a bd=l[p-1],b0=l[p],U=l[q],bk=l[q+1];
A bD=H[bd*512+b0]+H[U*512+bk],c8=H[bd*512+U]+H[b0*512+bk];x bA=(a)(c8>>12)-(a)(bD>>12),o=(a)(c8&4095)-(a)(bD&4095),hN=0;for(a g=p;g<=q;g++){
a c=l[g],dk=p+q-g;if(dk<ab[c]||dk>R[c]||C[bo[c]]>=p)s 0;if(g>p){a n=l[g-1];bD=H[n*512+c];c8=H[c*512+n];
bA+=(a)(c8>>12)-(a)(bD>>12);o+=(a)(c8&4095)-(a)(bD&4095);hN+=(x)(aF[c]*(O[g-1]-O[p-1])-ar[c]*(Q[g-1]-Q[p-1]));}}
if(hN>bO||log1p(bA/((f)(bu+bm)+1e-9))-2e-6*o-hN*a0<=bQ)s 0;for(a b=p,e=q;b<e;b++,e--){a c=l[b];l[b]=l[e];l[e]=c;}
x du=cS;aA(l);cz();if(cS!=du)hC();s 1;}j a mP(a c,a n,f c5,f aN){a k,d,I;f ae=-1e300;
if(g0){A t=(A)bp();if((t&255)<100){a p=C[c],q=C[n];if(p>q){a d=p;p=q;q=d;}if((t&256)?lf(p+1,q,aN):lf(p,q-1,aN))s 1;}}
k=kN(c,n,c5,1);if(k==0) s 0;for(d=0;d<k;d++) if(bw[d]<=bO&&bx[d]>ae) ae=bx[d];if(ae>-30.0*di){
f j1=1.0/di,iE=ae>0?ae:0,at=iE-30.0*di,k4=exp(-iE*j1),aG=k4,g2;for(d=0;d<k;d++){
if(bx[d]>at&&bw[d]<=bO){eu[d]=exp((bx[d]-iE)*j1);aG+=eu[d];} P eu[d]=0;}g2=(f)(bp()>>11)*(1.0/9007199254740992.0)*aG-k4;if(g2>=0){
for(d=0;d<k;d++){if(eu[d]>0){g2-=eu[d];if(g2<0) am;}}if(d>=k) for(d=k-1;d>=0&&eu[d]<=0;d--){}if(d>=0){if(by[d]==-4){gg(bV[d],bW[d],gk[d],bw[d]);jw();}
P if(by[d]<0) jJ(bV[d],bW[d],bw[d]);P jI(bV[d],by[d],bW[d],bw[d]);s 1;}}}if(ae<-1e299) s 0;dm=0;dS=1e300;dT=0;ez=0;dn=aN;
gB=-1;gC=-1;eA=-1;fu=1;for(d=0;d<k;d++){if(by[d]>=0){
if(!(e3>0&&b1)){B E=cM[d]<cN[d]?cM[d]:cN[d];if(cO[d]<E) E=cO[d];if(bx[d]-(f)E+ee<=dn) L;}
jz(bV[d],by[d],bW[d],bw[d],bx[d],cM[d],cN[d],cO[d]);}P if(1&&gh) jA(bV[d],bW[d],by[d]==-4?gk[d]:1,bw[d],bx[d]);}I=hK(0.0,0,aN);if(I) jw();
s I;}j a mB=180,mz=225,mC=248;j f er=0.5,es=0.008;j f lN=0.03;j a mr=4000;j f lO=0.05;j f hV=0.12;
j a kd=40;j f jt=0.1;j f lP=0.025;j a lT=128,lW=224;j f lX=1.0,lY=0.0003,lV=0.2,lU=2.0;
j ag short hO[1024];j S ag char mT[16]={1,1,1,1,1,1,1,1,2,2,2,2,3,3,4,5};
j a f4[40],hu[40],c7;j f lz=0.3,ly=0.01;j f k8=0.1,k9=0.08;j f mG=0.04,kF=0.2;j f gz[40],ey[40];
j a hT;j z mb(z){j f dJ[40],eq[40],ge[40];a m,k=0;for(m=0;m<40;m++){f v=(f)f4[m]+1e-9;
dJ[k]=v;eq[k]=(f)hu[m];ge[k]=v*((f)m+0.5);k++;Y(k>=2&&eq[k-2]*dJ[k-1]<eq[k-1]*dJ[k-2]){dJ[k-2]+=dJ[k-1];eq[k-2]+=eq[k-1];ge[k-2]+=ge[k-1];k--;}}
for(m=0;m<k;m++){f u=eq[m]/dJ[m];gz[m]=ge[m]/dJ[m]/40;ey[m]=log(u>1e-7?u:1e-7);}hT=k;}j f kE(f p){f cW=log(p);a m;
if(hT==0||ey[0]<=cW) s 0.0;for(m=1;m<hT;m++) if(ey[m]<=cW) s gz[m-1]+(gz[m]-gz[m-1])*(ey[m-1]-cW)/(ey[m-1]-ey[m]);s 1.0;}
j a dB(S a *g);
j ag short b6[512][512],hx[512][512];j a be,jG;j ad kR[512],h0[512],j4[2048];
j a gF[2048],gK[512],jU[512],hw[2048];j a lg[512],gv[512],gu[512],jL[512];
j f ed[2][512],hb[512],jM[512];j a gD,eM;j z mQ(S a *my){a iN=jG++%(512-1);
if(be<512-1)be++;for(a d=0;d<i;d++) b6[iN][d]=(ag short)my[d+1];}j z l1(f m5){if(!be)s;
for(a d=0;d<i;d++) b6[be][d]=(ag short)ay[d+1];a cP=be+1;for(a c=0;c<i;c++){ad t=(ad)(c+1)*0x9e3779b97f4a7c15ULL;
t=(t^(t>>30))*0xbf58476d1ce4e5b9ULL;t=(t^(t>>27))*0x94d049bb133111ebULL;kR[c]=t^(t>>31);}for(a b=0;b<cP;b++){h0[b]=0;hb[b]=ef;ed[0][b]=0;}a dZ=0;
for(a d=0;d<i;d++,dZ^=1){if(!(d&7)&&av()>=m5)s;++gD;a kp=0;for(a b=0;b<cP;b++){ad h=h0[b];ag q=(ag)(h>>41)&(2048-1);
Y(hw[q]==gD&&j4[q]!=h)q=(q+1)&(2048-1);if(hw[q]!=gD){hw[q]=gD;j4[q]=h;gF[q]=-1;jU[kp++]=q;}gK[b]=gF[q];gF[q]=b;}
for(a h=0;h<kp;h++){a b=gF[jU[h]];if(gK[b]<0){a c=b6[b][d],U=d?b6[b][d-1]:i;ed[dZ^1][b]=ed[dZ][b]+J[U*512+c]-hb[b]*ar[c]*a0;
hx[d][b]=(ag short)b;L;}a k=0;++eM;for(a e=b;e>=0;e=gK[e]){a U=d?b6[e][d-1]:i;
if(gu[U]!=eM){gu[U]=eM;lg[k++]=U;gv[U]=e;}P if(ed[dZ][e]>ed[dZ][gv[U]])gv[U]=e;}
++eM;for(a e=b;e>=0;e=gK[e]){a c=b6[e][d];if(gu[c]!=eM){gu[c]=eM;f ae=-1e100;a ku=b;for(a m=0;m<k;m++){
a U=lg[m],g=gv[U];f u=ed[dZ][g]+J[U*512+c];if(u>ae){ae=u;ku=g;}}jM[c]=ae-hb[e]*ar[c]*a0;jL[c]=ku;}
ed[dZ^1][e]=jM[c];hx[d][e]=(ag short)jL[c];}}for(a b=0;b<cP;b++){a c=b6[b][d];hb[b]+=aF[c];h0[b]^=kR[c];}}
ag char jB[512]={0};a af[512+2];af[0]=af[i+1]=i;for(a b=0;b<cP;b++){a U=b6[b][i-1],d2=b;if(jB[U])L;jB[U]=1;
for(a d=i-1;d>=0;d--){af[d+1]=b6[d2][d];d2=hx[d][d2];}x bg,cE,ap;dl(af,&bg,&cE,&ap);f K=cA(bg,cE,ap);
if(ap<=aV&&K>cd&&dB(af)){bH(ay,af);cd=K;}}}j A iG[512][512];j B hG[512][512];
j a4 A mO(a c,a n){a g=C[c],r=C[n];A h=(A)(l[g-1]+1)*0x9e3779b1u ^ (A)(l[g+1]+1)*0x85ebca6bu;
h ^= (A)(l[r-1]+1)*0xc2b2ae35u ^ (A)(l[r+1]+1)*0x27d4eb2fu;h ^= (A)((g-r+512)>>4)*0x165667b1u;s h | 1u;}j a mU(a c,A dG){if(dG&1){
if(!cw[c])s 0;a n=dd[c][aL(dG*2654435761u,cw[c])];s C[n]+1;}if(!cx[c])s 0;a n=df[c][aL(dG*2654435761u,cx[c])];s C[n]-1;}
j f l3(S a *I,a k,x *dh){f dj=0,w=0,ip[5],it[5];for(a b=0;b<k;b++){a g=I[b],c=l[I[b?b-1:k-1]],n=l[g];
if(g<ab[c]||g>R[c])s -1e90;a aj=l[g-1],h=l[g+1];dj+=(f)J[aj*512+c]+J[c*512+h]-G[g-1]-G[g];ip[b]=aF[c]-aF[n];it[b]=ar[c]-ar[n];
w+=it[b]*Q[g-1]+ip[b]*(O[i]-O[g]);}for(a b=0;b<k;b++)for(a e=0;e<k;e++)if(I[b]<I[e])w+=ip[b]*it[e];*dh=(x)w;s w<=bO?dj-w*a0:-1e90;}
j a l2(S a *I,a k){for(a b=0;b<k;b++){a c=l[I[b]],dk=I[(b+1)%k];for(a o=V[c];o<V[c+1];o++){a g=C[a2[o]];
for(a e=0;e<k;e++)if(I[e]==g){g=I[(e+1)%k];am;}if(g>=dk)s 0;}for(a o=ac[c];o<ac[c+1];o++){a g=C[aU[o]];
for(a e=0;e<k;e++)if(I[e]==g){g=I[(e+1)%k];am;}if(g<=dk)s 0;}}s 1;}j a jP(a *I,a k,a j9,a cp,f bQ){a c=l[I[k-1]];
for(a d=0;d<cp;d++){a g=mU(c,(A)bp());if(g<1||g>i||g<ab[c]||g>R[c])L;a e=0;Y(e<k&&abs(g-I[e])>1)e++;if(e<k)L;I[k]=g;if(k>=2){x dh=0;
if(l3(I,k+1,&dh)>bQ&&(!a9||l2(I,k+1))){a af[512+2];bH(af,l);for(e=0;e<=k;e++)af[I[(e+1)%(k+1)]]=l[I[e]];
x bg,cE,ap;dl(af,&bg,&cE,&ap);if(ap<=aV&&cA(bg,cE,ap)-dQ-dh*(a0-bj)>bQ){
x bD=cS;aA(af);cz();if(bD!=cS)hC();s 1;}}}if(k+1<j9&&jP(I,k+1,j9,cp,bQ))s 1;}s 0;}j a dN;
j z c9(f lb,f la,f ht,f lw){f mp=log(lw/ht),kj=0.0,kk=0.0;ad dq=0;a ka=i/2<40?i/2:40;
a m0=bI?0:mB,mZ=bI?lT:mz,m1=bI?lW:mC;f km=0;di=ht;if(i<2) s;bR(f4);bR(hu);c7=0;for(;;){ad fO,e1;
A bf,eh,cr,ej;a he;if((dq & 255)==0){f ds=av(),dt;if(ds>=la) am;dt=(ds-lb)/(la-lb);di=ht*exp(mp*dt);c7=(a)(dt*40);
if(c7>=40) c7=40-1;if(c7<0) c7=0;if(dN&&dt>=km){a kS=(jG & 3)==0;if(dt>=(dN==1?0.25:0.0)&&(dQ>cd-0.020||kS))
mQ(kS?ay:l);km=dt+(dN==1?0.74/(512-1):0.008);}if(bI&&aI<=aV) am;if(!bI&&io>0&&eP>=48){
if(2*fG>eP){bB*=1.0+io;if(bB>kf) bB=kf;}P if(4*fG<eP&&bB>1.0){bB/=1.0+io;if(bB<1.0) bB=1.0;}eP=0;fG=0;a0=bj*bB;}if(!bI){a hW=0;
if(j8()){hR();hW=1;}if(dt>=kj){a bA=dt>=kk;lM(bA);if(bA){kk+=b1&&hg?9.0:0.2;hW=1;}kj+=fE>0?lP:0.2;}
if(hW) hC();}}dq++;fO=bp();e1=bp();bf=(A)fO;eh=(A)(fO>>32);cr=(A)e1;ej=(A)(e1>>32);he=(a)(bf & 255);bf >>= 8;if(he<m0){a c,n,d;f v;
a fL=aL(eh,i);if(a9&&dN&&(bf&1023)<36){a mI[5]={C[fL]};if(jP(mI,1,4,2,0.85*di*gL[ej>>20]))L;}
if(((bf>>2)&255)<(g0?48:150)&&!bI){a g=C[fL]-(a)(!(bf&1));f ll=G[g]+(b1?cF[l[g]]+cG[l[g+1]]:0);A dG=ej;for(a m=1;m<3;m++){
dG=dG*1664525u+1013904223u;a r=aL(dG,i-1)+1;f d6=G[r]+(b1?cF[l[r]]+cG[l[r+1]]:0);
if(d6<ll){ll=d6;fL=(bf&1)?l[r]:l[r+1];}}}if(bf & 1){c=fL;if(!cx[c]) L;d=aL(cr,cx[c]);n=df[c][d];v=(f)dg[c][d];} P {
n=fL;if(!cw[n]) L;d=aL(cr,cw[n]);c=dd[n][d];v=(f)de[n][d];}if(C[n]!=C[c]+1){A aB=mO(c,n);f bQ=di*gL[ej>>20];
if(dN&&iG[c][n]==aB&&(ej & 255)<252 &&
(bQ>=hG[c][n]||(eh & 255)<120)) L;f4[c7]++;a k7=mP(c,n,v,bQ);hu[c7]+=k7;
if(iG[c][n]!=aB||bQ<hG[c][n])
hG[c][n]=(B)bQ;iG[c][n]=k7?0:aB;}} P if(he<mZ){a F=mT[bf & 15],p,o,r;bf >>= 4;if(F>=i) F=1;p=1+aL(eh,i-F+1);o=p+F-1;
{a D=hO[cr>>22];r=(bf & 8)?o+D:p-D;}if(r>o){if(r<=i) hd(p,o,r);}P if(r<p){if(r>=1) hd(r,p-1,o);}} P if(he<m1){a p=1+aL(eh,i),D,q;
D=hO[cr>>22];q=(bf & 16)?p+D:p-D;if(q>=1&&q<=i) m4(p,q);} P {a aK=1+aL(eh,ka),as=1+aL(cr,ka),b=1+aL(ej,i),e=b+aK-1,m=e+as;
if(m<=i) hd(b,e,m);}}}j f ju(z){f aG=0;a aE=0,iV;if(i<2) s 1e-9;for(iV=0;iV<20000&&aE<2000;iV++){ad I=bp();
a b=1+aL((A)I,i-1),D=1+(a)((I>>40) & 3),m=b+D;f M,jH;if(m>i) L;if(!lh(b,b,m)) L;
M=(Q[m]-Q[b])*(O[b]-O[b-1])-(Q[b]-Q[b-1])*(O[m]-O[b]);
jH=(f)J[l[b-1]*512+l[b+1]]+(f)J[l[m]*512+l[b]]+(f)J[l[b]*512+l[m+1]]
- (f)G[b-1]-(f)G[b]-(f)G[m]-M*a0;aG+=fabs(jH);aE++;}if(aE==0||aG<=0) s 1e-9;s aG/aE;}j z l7(a *d0){
j a fq[512],bC[512];a d,c,o;bR(fq);for(c=0;c<i;c++) bC[c]=V[c+1]-V[c];for(d=1;d<=i;d++){a ae=-1;for(c=0;c<i;c++){
if(fq[c]||bC[c]||ab[c]>d) L;if(ae<0||R[c]<R[ae] ||
(R[c]==R[ae]&&(x)ax[c]*aD[ae]<(x)ax[ae]*aD[c])) ae=c;}if(ae<0) for(c=0;c<i;c++) if(!fq[c]&&!bC[c]&&(ae<0||R[c]<R[ae])) ae=c;
if(ae<0) for(c=0;c<i;c++) if(!fq[c]){ae=c;am;}d0[d]=ae;fq[ae]=1;for(o=ac[ae];o<ac[ae+1];o++) bC[aU[o]]--;}}j a gi[512];
j a ma(S char *ci,a fS){j a b2[512+1];a fw=0,iB=0,d;for(d=fS;d<=i;d++){a le,U,b;Y(iB<i&&ab[gi[iB]]<=d){a c=gi[iB++];
if(!ci[c]){a u=R[c];b=++fw;Y(b>1&&b2[b>>1]>u){b2[b]=b2[b>>1];b >>= 1;}b2[b]=u;}}if(fw==0) s 0;le=b2[1];if(le<d) s 0;U=b2[fw--];b=1;for(;;){
a w=b<<1;if(w>fw) am;if(w<fw&&b2[w+1]<b2[w]) w++;if(b2[w]>=U) am;b2[b]=b2[w];b=w;}b2[b]=U;}s 1;}j a lZ(S z *p,S z *q){
a c=*(S a *)p,n=*(S a *)q;s ab[c]!=ab[n]?(ab[c]<ab[n]?-1:1):(c<n?-1:(c>n));}j a gn(S z *p,S z *q){
a c=*(S a *)p,n=*(S a *)q;x aj=(x)ax[c]*aD[n],I=(x)ax[n]*aD[c];s aj!=I?(aj<I?-1:1):(c<n?-1:(c>n));}j z mV(a *d0){j char ci[512];
j a bC[512],hI[512];a d,c,o,b;bR(ci);for(c=0;c<i;c++){bC[c]=V[c+1]-V[c];hI[c]=c;}qsort(hI,(W)i,T(a),gn);
for(d=1;d<=i;d++){a bl=-1,jC=0;for(b=0;b<i&&jC<12;b++){c=hI[b];if(ci[c]||bC[c]||ab[c]>d||R[c]<d) L;jC++;ci[c]=1;
if(ma(ci,d+1)){bl=c;am;}ci[c]=0;}if(bl<0){for(c=0;c<i;c++) if(!ci[c]&&!bC[c]&&ab[c]<=d&&(bl<0||R[c]<R[bl])) bl=c;
if(bl<0) for(c=0;c<i;c++) if(!ci[c]&&!bC[c]&&(bl<0||R[c]<R[bl])) bl=c;if(bl<0) for(c=0;c<i;c++) if(!ci[c]){bl=c;am;}ci[bl]=1;}
d0[d]=bl;for(o=ac[bl];o<ac[bl+1];o++) bC[aU[o]]--;}}j z gp(f iR){a dX=1,iQ=0;Y(dX&&iQ<2000){a c;
dX=0;iQ++;for(c=0;c<i;c++){a p=C[c],g,o,fl=p,at;x aQ=0,ae=0;at=R[c];for(o=ac[c];o<ac[c+1];o++) if(C[aU[o]]-1<at) at=C[aU[o]]-1;
for(g=p+1;g<=at;g++){a n=l[g];if(an[g]<1) am;aQ+=(x)aD[c]*ax[n]-(x)ax[c]*aD[n];if(aQ<ae){ae=aQ;fl=g;}}at=ab[c];
for(o=V[c];o<V[c+1];o++) if(C[a2[o]]+1>at) at=C[a2[o]]+1;aQ=0;for(g=p-1;g>=at;g--){a n=l[g];if(ao[g]<1) am;aQ+=(x)ax[c]*aD[n]-(x)aD[c]*ax[n];
if(aQ<ae){ae=aQ;fl=g;}}if(ae<0){if(fl>p) f7(p,p,fl);P f7(fl,p-1,p);aI+=ae;dX=1;}}
if((iQ & 3)==0&&av()>iR) am;}bH(dA,l);aA(dA);}
j ag char iK[1<<12],g4[1<<12];j a kU=12,mS=3;j a mR(a F,a m){j x aX[1<<12],bq[1<<12];j ag char d1[1<<12];
a ew[12],iv[12],ki[12],a8=(1<<m)-1,N,d,o;x ah=0,i9=0;S x i5=(x)4e18;for(d=0;d<m;d++){a c=l[F+d];ew[d]=c;iv[d]=0;ah+=(x)aD[c]*i9;i9+=ax[c];}
for(d=0;d<m;d++)
for(o=V[ew[d]];o<V[ew[d]+1];o++){a r=C[a2[o]];if(r>=F) iv[d]|=1<<(r-F);}aX[0]=0;bq[0]=0;
for(N=1;N<=a8;N++){bq[N]=bq[N & (N-1)]+ax[ew[g4[N]]];aX[N]=i5;}for(N=0;N<a8;N++){x aq=aX[N],kZ;a g,cm;if(aq>=i5) L;
g=F+iK[N];kZ=bq[N];for(cm=a8 & ~N;cm;cm&=cm-1){a e=g4[cm],c=ew[e],cy;x w;if((iv[e] & ~N)||ab[c]>g||R[c]<g) L;
w=aq+(x)aD[c]*kZ;cy=N | (1<<e);if(w<aX[cy]){aX[cy]=w;d1[cy]=(ag char)e;}}}if(aX[a8]>=ah) s 0;
for(N=a8,d=m-1;d>=0;d--){a e=d1[N];ki[d]=ew[e];N ^= 1<<e;}for(d=0;d<m;d++){a c=ki[d],g=F+d;l[g]=c;C[c]=g;Q[g]=Q[g-1]+ax[c];O[g]=O[g-1]+aD[c];
an[g]=g-b4[c];ao[g]=b3[c]-g;}aI+=aX[a8]-ah;s 1;}j z iJ(f iR){a m=kU<i?kU:i,dX=1,F,kL=0;if(m<3) s;
Y(dX&&kL<200){dX=0;kL++;for(F=1;;F+=mS){if(F>i-m+1) F=i-m+1;dX|=mR(F,m);if(F==i-m+1) am;}if(av()>iR) am;}
bH(dA,l);aA(dA);}j A gy[512];j a fs[512+2],hP[512+2],hQ;j f jN;
j z jO(a m,a U,x bt,x bs,x ap,x bF,A co){a e;if(m>i){f i4=cA(bt,bs,ap);
if(!hQ||i4>jN){hQ=1;jN=i4;aW(hP,fs,T(fs));}s;}for(e=0;e<i;e++){x al;A v;if((co>>e) & 1u) L;if(gy[e] & ~co) L;
if(ab[e]>m||R[e]<m) L;al=ap+(x)aD[e]*bF+(x)hs[e]*ax[e];if(al>aV) L;v=H[U*512+e];fs[m]=e;
jO(m+1,e,bt+(x)(v>>12),bs+(x)(v & 4095),al,bF+ax[e],co | (1u<<e));}}j a l6(a *d0){a a8=1<<i,N,e,m,cZ=0;x *aX=(x *)malloc(T(x)*(W)a8);
a *bq=(a *)malloc(T(a)*(W)a8);ag char *d1=(ag char *)malloc((W)a8),*eW=(ag char *)malloc((W)a8);if(aX&&bq&&d1&&eW){
for(N=0;N<a8;N++) aX[N]=-1;aX[0]=0;bq[0]=0;eW[0]=0;for(N=0;N<a8;N++){x bF;if(N){a aS=0,cm=N & (N-1);Y(!((N>>aS) & 1)) aS++;
bq[N]=bq[cm]+ax[aS];eW[N]=(ag char)(eW[cm]+1);}if(aX[N]<0) L;m=eW[N]+1;bF=ef+bq[N];for(e=0;e<i;e++){x al;a cy;if((N>>e) & 1) L;
if(gy[e] & ~(A)N) L;if(ab[e]>m||R[e]<m) L;al=aX[N]+(x)aD[e]*bF;cy=N | (1<<e);if(aX[cy]<0||al<aX[cy]){aX[cy]=al;d1[cy]=(ag char)e;}}}
if(aX[a8-1]>=0){N=a8-1;for(m=i;m>=1;m--){e=d1[N];d0[m]=e;N ^= 1<<e;}cZ=1;}}free(aX);free(bq);free(d1);free(eW);s cZ;}
j a jV(a k,S f *ap,a *l0){j f y[512+2],u[512+2],eO[512+2];j a g[512+2],i1[512+2];j char co[512+2];a b,e;
for(e=0;e<=k;e++){y[e]=0;u[e]=0;g[e]=0;i1[e]=0;}for(b=1;b<=k;b++){a cU=0;g[0]=b;for(e=0;e<=k;e++){eO[e]=1e300;co[e]=0;}do {a jW=g[cU],ai=0;f dj=1e300;
S f *aC=ap+jW*(k+1);co[cU]=1;for(e=1;e<=k;e++) if(!co[e]){f ah=aC[e]-y[jW]-u[e];if(ah<eO[e]){eO[e]=ah;i1[e]=cU;}
if(eO[e]<dj){dj=eO[e];ai=e;}}for(e=0;e<=k;e++){if(co[e]){y[g[e]]+=dj;u[e]-=dj;} P eO[e]-=dj;}cU=ai;} Y(g[cU]!=0);
do {a ai=i1[cU];g[cU]=g[ai];cU=ai;} Y(cU);}for(e=1;e<=k;e++) l0[g[e]]=e;for(e=1;e<=k;e++){h3[e]=y[e];h4[e]=u[e];}s 1;}j z jd(f bn){
a k=i+1,b,e;f *ap=(f *)malloc(T(f)*(k+1)*(k+1));j a hM[512+2];S f fY=1e6;if(!ap) s;for(b=0;b<=i;b++) for(e=0;e<=i;e++){f w;
if(b==i&&e==i) w=fY;P if(b==i) w=(ab[e]<=1&&V[e+1]==V[e])?0.0:fY;P if(e==i) w=(R[b]>=i&&ac[b+1]==ac[b])?0.0:fY;
P w=aJ(dc[b],e)?-(bT(H[b*512+e],bn))+(fF*(f)cB[b*512+e]<1e3?fF*(f)cB[b*512+e]:1e3):fY;ap[(b+1)*(k+1)+e+1]=w;}jV(k,ap,hM);
b1=1;fA=bn;for(e=1;e<=k;e++){gs[e]=h3[e];gt[e]=h4[e];}free(ap);}j a dB(S a *g){j a cC[512],dx[512];a m,b;x bt,bs,br;bR(dx);
for(m=1;m<=i;m++){a c=g[m];if(c<0||c>=i||dx[c]) s 0;dx[c]=1;cC[c]=m;}for(b=0;b<i;b++) if(cC[b]<b4[b]||cC[b]>b3[b]) s 0;
for(b=0;b<c6;b++) if(cC[gw[b]]>=cC[gx[b]]) s 0;dl(g,&bt,&bs,&br);s br<=aV;}
j a jo=2048,lF=8,lK=4,gf=-1,lG=28;j f lJ=0.015;j f jp=0.06,lH=0.8,kr;j ad f9[2][8192],jg[512+2];
j f bv[2][8192];j a hB[32768],hA[32768],gd,hH;j A *fe;j a dI[512+2];j a lI(a cK,f e7){
a H=2*cK-1,d,F,ah=0,aE=1,aq=0,q,o;ad a8=(1ULL<<H)-1;if(!fe){fe=(A *)malloc(T(A)*(W)(i+1)*8192);if(!fe) s 0;}for(q=1;q<=i;q++){a c=l[q];ad E=0;
for(o=V[c];o<V[c+1];o++){a D=q-C[a2[o]];if(D<=H) E|=1ULL<<(H-D);}jg[q]=E;}f9[0][0]=(((1ULL<<cK)-1)<<6) | 63;bv[0][0]=0;hH=0;for(d=0;d<i;d++){
a dE=d-cK+1,eS=ah ^ 1,al=0,eR=-1;f aN=-1e300;A *fm=fe+(W)(d+1)*8192;if((d & 3)==0&&av()>e7) am;if(aE>jo){a gG[64],m;f c4=1e300,eb=-1e300,b7;
for(F=0;F<aE;F++){if(bv[ah][F]<c4) c4=bv[ah][F];if(bv[ah][F]>eb) eb=bv[ah][F];}bR(gG);b7=63.999/(eb-c4+1e-300);
for(F=0;F<aE;F++) gG[(a)((bv[ah][F]-c4)*b7)]++;for(m=63,F=0;m>0&&F+gG[m]<jo;m--) F+=gG[m];aN=c4+(f)m/b7;hH=1;}gd++;for(F=0;F<aE;F++){
f u=bv[ah][F],kW=0,kX=0;a du=i,b0=i;ad ia,N,dR;a fB,cW,t,kK;if(u<aN&&F!=aq) L;
ia=f9[ah][F];N=ia>>6;fB=(a)(ia & 63);cW=fB==63?i:l[dE+fB-1];t=__builtin_ctzll(~N);kK=t?t+cK-1:0;for(dR=(~N & a8) | (1ULL<<H);dR;dR&=dR-1){
a I=__builtin_ctzll(dR),c,b;ad bC,cY;f fH;A h;if(I>kK) am;q=dE+I;if(q<1) L;if(q>i) am;c=l[q];fH=u;if(du!=i){
ad mX=(dR & (dR-1)) | (1ULL<<(H+1));a kl=dE+__builtin_ctzll(mX),aT=kl>i?i:l[kl];fH+=(f)J[cW*512+c]+J[c*512+b0]+J[du*512+aT]
- J[cW*512+b0]-J[du*512+c]-J[c*512+aT]
- (aF[c]*kX-ar[c]*kW)*a0;} P b0=c;du=c;kW+=aF[c];kX+=ar[c];if(d+1<ab[c]||d+1>R[c]) L;bC=jg[q]>>(H-I);
if((N & bC)!=bC) L;cY=(((N | (1ULL<<I))>>1)<<6) | (ad)I;h=(A)((cY*0x9E3779B97F4A7C15ULL)>>40) & (32768-1);
Y(hA[h]==gd&&f9[eS][hB[h]]!=cY) h=(h+1) & (32768-1);if(hA[h]!=gd){if(al==8192) L;hA[h]=gd;hB[h]=b=al++;
f9[eS][b]=cY;bv[eS][b]=fH;fm[b]=(A)F<<6 | (A)I;} P {b=hB[h];if(fH>bv[eS][b]){bv[eS][b]=fH;fm[b]=(A)F<<6 | (A)I;}}if(F==aq&&q==d+1) eR=b;}}if(!al) s 0;
ah=eS;aE=al;aq=eR;}if(!d) s 0;for(a af=0;af<6&&af<aE;af++){a co[512]={0},az=d;for(F=0,q=1;q<aE;q++) if(bv[ah][q]>bv[ah][F]) F=q;
if(bv[ah][F]<=1e-13) s 0;bv[ah][F]=-1e300;for(q=d;q>=1;q--){A v=fe[(W)q*8192+F];a c1=q-cK+(a)(v&63);dI[q]=l[c1];co[c1]=1;F=(a)(v>>6);}
for(q=1;q<=i;q++) if(!co[q]) dI[++az]=l[q];dI[0]=dI[i+1]=i;x bt,bs,br;dl(dI,&bt,&bs,&br);f bg=cA(bt,bs,br)-cA(bm,dP,aI);
if(bg<=1e-12||br>aV||!dB(dI)) L;aA(dI);cz();s 1;}s 0;}j z jq(f e7){a cK=lF,hY=0;
Y(cK<=lG&&av()<e7){if(lI(cK,e7)){hY=1;L;}if(hH&&!hY) am;cK+=lK;hY=0;}}
j a lo,eL,kv[28],dM[28+1][28+1],bi[28+1][28+1],fD[28],dV[28];j A d4[28];j a a5[28+1];j a gA[28];
j f bY[28+1][28+1],cv,jh,kY;j x fy[28][28],h9;j a fv[28+1][28+1];j f hU,ln;
j a jb;j A eU[512+1];j ad ik[8192];j f il[8192];j x kc[8192];j a ij[8192];
j a li,hS;j z kT(a U,A c2,a a6,a bL,f c3,x eI,a bg){
if(c3>=cv||eI>h9||hS||(c2 & eU[bL])) s;if((++li&127)==0&&av()>=kY){hS=1;s;}if(!c2){
c3+=bY[U][eL];if(c3<cv){a af[512+2];x bA,o,w;bH(af,l);a jK=lo;for(a b=0;b<eL;b++){a e=kv[b],j5=gA[e];
aW(af+jK,l+a5[e],j5*T(a));jK+=j5;}dl(af,&bA,&o,&w);f K=cA(bA,o,w);if(K>cd&&w<=aV&&dB(af)){cd=K;bH(ay,af);
cv=jh-(K-dQ);}}s;}ad aB=((ad)c2<<5)+U+1;a h=(a)((aB*0x9E3779B97F4A7C15ULL)>>51);if(ik[h]==aB&&(jb||eI>=kc[h])){
a gr=ij[h]-bg;f ii=hU+ij[h];if(gr>0) ii+=100000.0*(eL-a6+1);f mD=(il[h]-c3)+ln*gr;
if((gr==0&&c3>=il[h]) ||
(ii>0&&mD+1e-12<=gr/ii)) s;}ik[h]=aB;il[h]=c3;kc[h]=eI;ij[h]=bg;A dk=c2|(1u<<eL);f jn=c3;
for(A e4=c2|(1u<<U);e4;e4&=e4-1){a y=__builtin_ctz(e4),m=0;Y(!(dk&(1u<<dM[y][m]))) m++;jn+=bY[y][dM[y][m]];
if(jn>=cv) s;}f jE=c3;A e4=c2|(1u<<U);for(A go=dk;go;go&=go-1){a c=__builtin_ctz(go),r=0;
Y(!(e4&(1u<<bi[c][r]))) r++;jE+=bY[bi[c][r]][c];if(jE>=cv) s;}for(a d=0;d<=eL;d++){a c=dM[U][d];
f u=c3+bY[U][c];if(u>=cv) am;if(!(c2&(1u<<c))||(c2&d4[c])||bL<fD[c]||bL>dV[c]) L;A cm=c2^(1u<<c);
x dh=0;for(A E=cm;E;E&=E-1) dh+=fy[c][__builtin_ctz(E)];kv[a6]=c;
kT(c,cm,a6+1,bL+gA[c],u+dh*bj,eI+dh,bg+fv[U][c]);}}j z iF(a k,f az){
f ap[(28+2)*(28+2)],bn=1.0/((f)(bu+bm)+1e-9);a hM[28+2],dp[28+1],iS[28+1],ks[512+2];x ch[28],cj[28];a aM=a5[0];
lo=aM;eL=k;kY=az;for(a b=0;b<k;b++){a p=a5[b],q=a5[b+1];dp[b]=l[p];iS[b]=l[q-1];gA[b]=q-p;
ch[b]=Q[q-1]-Q[p-1];cj[b]=O[q-1]-O[p-1];fD[b]=0;dV[b]=i;d4[b]=0;for(a g=p;g<q;g++){a c=l[g],bL=aM+g-p;
if(ab[c]-bL>fD[b]) fD[b]=ab[c]-bL;if(R[c]-bL<dV[b]) dV[b]=R[c]-bL;ks[g]=b;for(a o=V[c];o<V[c+1];o++){a r=C[a2[o]];
if(r>=aM&&r<p) d4[b]|=1u<<ks[r];}}for(a e=0;e<b;e++)
if(d4[b] & (1u<<e)) d4[b]|=d4[e];}iS[k]=l[aM-1];dp[k]=l[a5[k]];for(a b=0;b<=k;b++){a c=iS[b];for(a e=0;e<=k;e++){
a n=dp[e];A v=H[c*512+n];fv[b][e]=(a)(v>>12);f w=-bT(v,bn);if(b==e||(c!=i&&n!=i&&!aJ(dc[c],n))) w=1e4;ap[(b+1)*(k+2)+e+1]=w;if(b<k&&e<k){
x D=ch[b]*cj[e]-ch[e]*cj[b];fy[b][e]=D>0&&!(d4[e] & (1u<<b))&&dV[b]>=fD[e]+gA[e]?D:0;}}}jV(k+1,ap,hM);
for(a b=0;b<=k;b++) for(a e=0;e<=k;e++){f D=ap[(b+1)*(k+2)+e+1]-h3[b+1]-h4[e+1];bY[b][e]=D>0?D:0;a d=e;Y(d&&bY[b][dM[b][d-1]]>bY[b][e]){
dM[b][d]=dM[b][d-1];d--;}dM[b][d]=e;}for(a e=0;e<=k;e++) for(a b=0;b<=k;b++){a d=b;Y(d&&bY[bi[e][d-1]][e]>bY[b][e]){
bi[e][d]=bi[e][d-1];d--;}bi[e][d]=b;}cv=bY[k][0]+bY[k-1][k];x iP=0;for(a b=0;b<k;b++){if(b) cv+=bY[b-1][b];
for(a e=b+1;e<k;e++) iP+=fy[b][e];}cv+=(f)iP*bj;jh=cv;h9=iP+(aV-aI);
hU=(f)(bu+bm)+1e-9-fv[k][0]-fv[k-1][k];ln=bn;x lp=0;for(a b=0;b<k;b++){if(b)hU-=fv[b-1][b];
for(a e=0;e<b;e++)lp+=fy[b][e]+fy[e][b];}jb=lp<=h9;a cp=a5[k]-aM;memset(eU,0,(cp+1)*T(*eU));
for(a b=0;b<k;b++)if(dV[b]<cp)eU[dV[b]+1]|=1u<<b;for(a b=1;b<=cp;b++)eU[b]|=eU[b-1];bR(ik);li=hS=0;
kT(k,(1u<<k)-1,0,0,0,0,0);}j z kI(a aM,a k,f az){for(a b=0;b<=k;b++) a5[b]=aM+b;iF(k,az);}
j z me(f az){a fj[512],aT[512],iZ[512];for(a dq=0;av()<az;dq++){a k=10+dq%9;if(k>i) k=i;a fQ=k+2+aL((A)bp(),35);if(fQ>i) fQ=i;
a p=1+aL((A)bp(),i-fQ+1),q=p+fQ;aA(ay);memset(iZ+p,0,fQ*T(a));for(a h=0;be&&h<4;h++){
S ag short *iH=b6[aL((A)bp(),be)];for(a g=1;g<i;g++) aT[iH[g-1]]=iH[g];aT[iH[i-1]]=i;
for(a g=p+1;g<q;g++) iZ[g]+=aT[l[g-1]]!=l[g];}a5[0]=p;a5[k]=q;a ie=0;for(a g=p+1;g<q;g++) fj[ie++]=g;for(a e=1;e<k;e++){a d2=0;
f ae=-1e90;for(a d=0;d<4;d++){a jX=aL((A)bp(),ie),g=fj[jX];f b8=(f)iZ[g]/i-G[g-1];if(b1) b8-=cF[l[g-1]]+cG[l[g]];
if(b8>ae){ae=b8;d2=jX;}}a g=fj[d2],m=e;fj[d2]=fj[--ie];Y(g<a5[m-1]){a5[m]=a5[m-1];m--;}a5[m]=g;}f k5=av()+0.0003;
iF(k,k5<az?k5:az);}}j z mM(f az){if(!be)s;a c1[512],aT[512],ep[512+2];
a bL=aL((A)bp(),be),mW=be%37?37:1;ad dx[1024]={0};aA(ay);for(a eV=0;eV<be&&av()<az;eV++){
S ag short *bJ=b6[(bL+eV*mW)%be];for(a e=0;e<i;e++){c1[bJ[e]]=e+1;aT[bJ[e]]=e+1<i?bJ[e+1]:i;}a b0=1,hX=0,cQ=0;
ep[0]=1;for(a g=1;g<=i;g++){a c=l[g];if(c1[c]>hX)hX=c1[c];if(g<i&&aT[c]!=l[g+1])ep[++cQ]=g+1;if(hX!=g)L;if(g>b0){
if(ep[cQ]!=g+1)ep[++cQ]=g+1;S a cp=22;a bd=cQ>cp?aL((A)bp(),cQ-cp+1):0;a bk=cQ>cp?bd+cp:cQ;if(bk-bd>=3){a k=0;
if(!bd&&b0>1)a5[k++]=b0-1;for(a e=bd;e<=bk;e++)a5[k++]=ep[e];if(bk==cQ&&g<i)a5[k++]=g+2;ad aB=0xcbf29ce484222325ULL;
for(a e=0;e<k;e++)aB=(aB^(ag)a5[e])*0x100000001b3ULL;ag m=(ag)(aB^(aB>>36))&1023;if(dx[m]!=aB){dx[m]=aB;f ds=av(),lC=cd;
if(ds>=az)s;iF(k-1,fmin(az,ds+.00024));if(cd>lC){aA(ay);memset(dx,0,T(dx));am;}}}}b0=g+1;cQ=0;ep[0]=b0;}}}
j z k0(S a *bJ,S a *aq){a aT[512],iA[512],c1[512],af[512+2];x ch[512+1],cj[512+1],bg,cE,ap;
dl(aq,&bg,&cE,&ap);ch[0]=cj[0]=0;for(a b=1;b<=i;b++){a c=aq[b];c1[c]=b;aT[aq[b-1]]=c;iA[c]=aq[b-1];
ch[b]=ch[b-1]+ax[c];cj[b]=cj[b-1]+aD[c];}aT[aq[i]]=i;for(a b=i;b>0;b--){a j6=b-(b&-b);ch[b]-=ch[j6];cj[b]-=cj[j6];}
for(a b=1;b<i;b++){a c=bJ[b],je=c1[c],dp=aT[i],bd=iA[c],bk=aT[c];if(c!=dp){a U=bJ[b-1];A bD=H[U*512+dp]+H[bd*512+c]+H[c*512+bk];
A c8=H[U*512+c]+H[c*512+dp]+H[bd*512+bk];bg+=(a)(c8>>12)-(a)(bD>>12);cE+=(a)(c8&4095)-(a)(bD&4095);x bE=0,kD=0;
for(a e=je-1;e;e-=e&-e){bE+=ch[e];kD+=cj[e];}ap+=ax[c]*kD-aD[c]*bE;}for(a e=je;e<=i;e+=e&-e){ch[e]-=ax[c];cj[e]-=aD[c];}
aT[bd]=bk;iA[bk]=bd;if(c!=dp&&ap<=aV&&cA(bg,cE,ap)>cd){aW(af,bJ,(b+1)*T(a));a g=b;
for(a n=aT[i];n!=i;n=aT[n]) af[++g]=n;af[i+1]=i;if(dB(af)){cd=cA(bg,cE,ap);bH(ay,af);}}}}j z m3(f az){
if(!be) s;a bJ[512+2],aq[512+2];bJ[0]=bJ[i+1]=i;a bL=aL((A)bp(),be);for(a d=0;d<be&&av()<az;d++){a iN=(bL+d)%be;
for(a e=1;e<=i;e++) bJ[e]=b6[iN][e-1];bH(aq,ay);k0(bJ,aq);k0(aq,bJ);}}j a jm=300;j f lE=0.3,jl;
typedef struct {ad d7[8],h;f cI,bF,iu,ir;a cC,c0,U;} cJ;j z lD(a *p,a k,a m,S f *u){a aj=0,I=k-1;Y(aj<I){
f g=u[p[(aj+I)>>1]];a b=aj,e=I;Y(b<=e){Y(u[p[b]]>g) b++;Y(u[p[e]]<g) e--;if(b<=e){a F=p[b];p[b]=p[e];p[e]=F;b++;e--;}}
if(m<=e) I=e;P if(m>=b) aj=b;P am;}}j a lB(a *bE,f e7){j ad i3[512];j a gj[512],ce[512],k6[512][16],ko[512];
j f en[512];f bn=b1?fA:1.0/((f)(bu+bm)+1e-9),hD=-1e300;a bG=jm,aP=bG*24,eC=1,aE=1,g6=0,d,c,n,cZ=0;Y(eC<2*aP) eC <<= 1;
for(c=0;c<i;c++){ad t=(ad)(c+7)*0x9E3779B97F4A7C15ULL;t ^= t>>29;t*=0xBF58476D1CE4E5B9ULL;i3[c]=t ^ (t>>32);gj[c]=c;ce[c]=c;}qsort(gj,(W)i,T(a),gn);
for(c=1;c<i;c++){a u=ce[c],e=c;Y(e>0&&R[ce[e-1]]>R[u]){ce[e]=ce[e-1];e--;} ce[e]=u;}for(c=0;c<i;c++){B cI[16];a k=0;en[c]=0;
for(n=0;n<i;n++) if(n!=c&&aJ(dc[n],c)){f u=bT(H[n*512+c],bn);if(u>en[c]) en[c]=u;}
for(n=0;n<i;n++) if(aJ(dc[c],n)) h8(k6[c],cI,&k,16,n,(B)bT(H[c*512+n],bn));ko[c]=k;}
cJ *ah=(cJ *)malloc(T(cJ)*(W)bG),*fI=(cJ *)malloc(T(cJ)*(W)bG);f *ev=(f *)malloc(T(f)*(W)aP);
a *dO=(a *)malloc(T(a)*(W)aP*3),*gq=dO+aP,*iL=gq+aP;ad *gm=(ad *)malloc(T(ad)*(W)aP);a *eD=(a *)calloc((W)eC*2,T(a)),*h2=eD+eC;
a *fh=(a *)malloc(T(a)*(W)bG*(W)(i+1)*2),*jf=fh+(W)bG*(W)(i+1);if(!ah||!fI||!ev||!dO||!gm||!eD||!fh) s 0;
memset(ah,0,T(cJ));ah[0].U=i;ah[0].bF=(f)ef;for(c=0;c<i;c++){ah[0].iu+=ar[c];ah[0].ir+=en[c];}for(d=0;d<i;d++){a al=0,g=d+1,ib,F,b;
if((d & 7)==0&&av()>e7) am;g6++;for(F=0;F<aE;F++){cJ *X=&ah[F];a fo[48],dr=0,b7,m;Y(X->c0<i&&aJ(X->d7,ce[X->c0])) X->c0++;
Y(X->cC<i&&aJ(X->d7,gj[X->cC])) X->cC++;if(X->c0<i&&R[ce[X->c0]]<g) L;if(X->c0<i&&R[ce[X->c0]]==g) fo[dr++]=ce[X->c0];P {
if(X->U<i) for(m=0;m<ko[X->U];m++) fo[dr++]=k6[X->U][m];b7=0;
for(m=X->cC;m<i&&b7<24&&dr<44;m++){a t=gj[m];if(aJ(X->d7,t)) L;b7++;if(ab[t]<=g){fo[dr++]=t;if(b7>=3&&dr>=20) am;}}b7=0;
for(m=X->c0;m<i&&b7<8&&dr<48;m++){a t=ce[m];if(aJ(X->d7,t)) L;b7++;if(ab[t]<=g) fo[dr++]=t;if(b7>=2) am;}}for(m=0;m<dr;m++){a t=fo[m],o,kq=1;ad aB;
f bA,d6;A h;if(aJ(X->d7,t)||ab[t]>g||R[t]<g) L;for(o=V[t];o<V[t+1];o++) if(!aJ(X->d7,a2[o])){kq=0;am;}if(!kq) L;
aB=(X->h ^ i3[t])*0x100000001B3ULL+(ad)t;bA=X->cI+(X->U<i?bT(H[X->U*512+t],bn):0.0)-ar[t]*X->bF*bj;
d6=bA-(X->iu-ar[t])*(X->bF+aF[t])*bj+X->ir-en[t];h=(A)(aB>>20) & (A)(eC-1);Y(h2[h]==g6&&gm[eD[h]]!=aB) h=(h+1) & (A)(eC-1);
if(h2[h]==g6){b=eD[h];if(d6>ev[b]){ev[b]=d6;dO[b]=F;gq[b]=t;} L;}if(al>=aP) L;h2[h]=g6;eD[h]=al;gm[al]=aB;ev[al]=d6;dO[al]=F;gq[al]=t;al++;}}
if(!al) am;for(b=0;b<al;b++) iL[b]=b;ib=al<bG?al:bG;if(al>bG) lD(iL,al,bG,ev);for(b=0;b<ib;b++){a w=iL[b],t=gq[w];cJ *X=&fI[b],*gV=&ah[dO[w]];*X=*gV;
g5(X->d7,t);X->h ^= i3[t];X->cI+=(gV->U<i?bT(H[gV->U*512+t],bn):0.0)-ar[t]*gV->bF*bj;X->bF+=aF[t];X->iu-=ar[t];X->ir-=en[t];X->U=t;
fh[(W)(d+1)*bG+b]=dO[w];jf[(W)(d+1)*bG+b]=t;}{cJ *m2=ah;ah=fI;fI=m2;}aE=ib;}if(d==i) for(a F=0;F<aE&&F<64;F++){a af[512+2],q=F,r;x bt,bs,br;f K;
for(r=i;r>=1;r--){af[r]=jf[(W)r*bG+q];q=fh[(W)r*bG+q];}af[0]=af[i+1]=i;dl(af,&bt,&bs,&br);K=cA(bt,bs,br);
if(br<=aV&&K>hD&&dB(af)){hD=K;bH(bE,af);cZ=1;}}jl=hD;free(ah);free(fI);free(ev);free(dO);free(gm);free(eD);free(fh);s cZ;}
j z gW(S a *g){j char bE[512*8];a m,k=0;
	for (m = 1; m <= i; m++) k += sprintf(bE + k, m < i ? "%d " : "%d\n", g[m] + 1);
fwrite(bE,1,(W)k,stdout);}a main(z){j a aM[512+2],kQ[512+2];a b,o,eB=0;f a3=lx,au,cn;jD=clock();mL();
bj=1.0/(f)aV;a0=bj*bB;for(b=0;b<i;b++){aF[b]=(f)ax[b];ar[b]=(f)aD[b];}mE();a9=ac[i]>0;for(b=0;b<i;b++) if(b4[b]>1||b3[b]<i) bh=1;
cg=a9 | bh;{a kh=0;for(b=0;b<i;b++) if((f)(b3[b]-b4[b])<0.1*i) kh++;gh=kh>=lL*i;}for(b=0;b<4096;b++) gL[b]=log(((f)b+0.5)/(f)4096);
for(b=0;b<1024;b++){a D=(a)exp(log((f)(i>2?i-1:1)+0.999)*((f)b+0.5)/1024.0);hO[b]=(ag short)(D<1?1:(D>i-1&&i>1?i-1:D));}fE=jt>0?(a)(jt*i)+4:0;
if(cg&&i>=40){f aG=0,k1=0,jF=0;a kt=0,cH=(i+47)/48;for(a c=0;c<i;c+=cH) for(a n=c+cH;n<i;n+=cH){f y=H[c*512+n]>>12,u=H[n*512+c]>>12;
aG+=y+u;k1+=y*y+u*u;jF+=y*u;kt++;}f kb=aG*aG/(2*kt),fR=k1-kb;if(fR>0&&2*jF-kb>0.55*fR){g0=1;j2=16;}}if(i<=20){
for(b=0;b<i;b++){gy[b]=0;for(o=V[b];o<V[b+1];o++) gy[b]|=1u<<a2[o];}}if(i<=10){fs[0]=i;fs[i+1]=i;jO(1,i,0,0,0,ef,0);
if(hQ&&dB(hP)){gW(hP);s 0;}}l7(aM);aM[0]=i;aM[i+1]=i;if(i<=20){j a fr[512+2];
if(l6(fr)){fr[0]=i;fr[i+1]=i;aW(aM,fr,T(fr));}}for(b=0;b<i;b++) gi[b]=b;qsort(gi,(W)i,T(a),lZ);aA(aM);gp(0.4);{
j a f5[512+2];x dK=aI;bH(aM,l);mV(f5);f5[0]=i;f5[i+1]=i;aA(f5);gp(0.6);if(aI>=dK) aA(aM);}if(aI>aV){
f e5=lV,dz=a3-0.1;for(b=1;b<(1<<12);b++){iK[b]=(ag char)(iK[b>>1]+(b & 1));g4[b]=(ag char)((b & 1)?0:g4[b>>1]+1);}bI=1;iJ(dz);
if(aI>aV){gp(dz);iJ(dz);}fP();cT=0;cz();Y(aI>aV&&av()<dz){f fS=av(),mY=fS+e5<dz?fS+e5:dz;au=ju();
c9(fS,mY,au*lX,au*lY);if(aI>aV){aA(ay);gp(dz);iJ(dz);cz();}e5*=lU;}bI=0;bH(aM,l);aA(aM);}
if(aI<=aV){bH(kQ,l);eB=1;}if(eB){cT=0;cz();au=ju();cn=av();if(gf<0){a c,n;f w=0;
for(c=0;c<i;c++) for(n=c+1;n<i;n++) if(aJ(ck[c],n)||aJ(ck[n],c)||R[c]<ab[n]||R[n]<ab[c]) w+=1;kr=i>1?w/(0.5*i*(i-1)):0;gf=i>=kd&&kr>=lH;}
if(a3-cn<0.5){c9(cn,a3,au*lO,au*es);} P if(i<kd){a iI=i<=30?6:2,I;for(I=0;I<iI;I++){f p=cn+(a3-cn)*I/iI,q=cn+(a3-cn)*(I+1)/iI;
if(I>0) aA(ay);c9(p,q,au*er,au*es);}} P {f d9=au*er,bP=au*lN;if(hg&&iY&&kz){f hZ=0;a c,n;
for(c=0;c<i;c++){A E=0;for(n=0;n<i;n++) if(aJ(dc[c],n)&&(H[c*512+n]>>12)>E) E=H[c*512+n]>>12;hZ+=(f)E;}js();fF=j3*bB;
jd(1.0/((f)bu+jT*hZ+1e-9));if(e3<0){j f cL[512],eo[512];f bn=1.0/((f)bu+jT*hZ+1e-9),c4=1e300,eb=-1e300,bq=0,e0=0,iM=0,eZ=0,D;
for(c=0;c<i;c++){cL[c]=-1e300;eo[c]=-1e300;}for(c=0;c<i;c++) for(n=0;n<i;n++) if(c!=n){f u=bT(H[c*512+n],bn);if(u<c4) c4=u;if(u>eb) eb=u;if(u>cL[c]) cL[c]=u;
if(u>eo[n]) eo[n]=u;}for(c=0;c<i;c++){bq+=cL[c];e0+=cL[c]*cL[c];iM+=eo[c];eZ+=eo[c]*eo[c];}e0=e0/i-bq*bq/i/i;eZ=eZ/i-iM*iM/i/i;
D=sqrt(e0>eZ?(e0>0?e0:0):(eZ>0?eZ:0))/(eb-c4+1e-300);e3=D>mJ;}}if(jm>0){j a cL[512+2];if(lB(cL,av()+lE)&&jl>dQ){aA(cL);cz();}}
cn=av();if(hV>0) c9(cn,cn+(a3-cn)*hV,au*er,au*es);if(hV>0){a m,jv=0;for(m=0;m<40;m++) jv+=f4[m];if(jv>=mr){
f j7=log(es/er);mb();bP=au*er*exp(j7*kE(ly));if(bP<au*es) bP=au*es;if(bP>au*k9) bP=au*k9;d9=au*er*exp(j7*kE(lz));
if(d9<au*k8) d9=au*k8;if(d9<2.0*bP) d9=2.0*bP;}}aA(ay);if(hg&&iY){if(!kz) js();mF(0.8);fF=j3*bB;
jd(1.0/((f)(bu+cS)+1e-9));}{f g9,iU;aA(ay);l8(1.0/(bu+bm+1e-9));if(gl) hR();
g9=av();iU=a3-(a3-g9)*(mG+(gf?jp:0.0));dN=1;if(g0){d9*=1.6;bP*=1.5;}c9(g9,iU,d9,bP);dN=2;aA(ay);if(gf){
jq(iU+(a3-g9)*jp);aA(ay);c9(av(),a3-lJ*a3,bP,bP*kF);aA(ay);jq(a3);} P
c9(av(),a3,bP,bP*kF);}}}if(eB&&cT&&i>=40){S f az=a3+0.08;aA(ay);f ds=av();
if(ds<a3-0.10) c9(ds,a3,au*0.04,au*0.004);aA(ay);a0=bj;l1(az);m3(fmin(az,av()+0.025));for(a eV=0;av()<az;eV++){
a k=14+3*(eV%5);aA(ay);a aM=1+aL((A)bp(),i-k+1);f e5=av()+0.001;kI(aM,k,e5<az?e5:az);}}if(cT&&eB&&i>10){
f az=a3+0.112;if(i<=28){aA(ay);kI(1,i,az);} P me(az);}if(eB&&cT&&be&&i>=40)
mM(a3+.122);if(cT&&dB(ay)) gW(ay);P if(eB) gW(kQ);P gW(cT?ay:aM);s 0;}
