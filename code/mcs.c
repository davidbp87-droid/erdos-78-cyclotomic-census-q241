#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <math.h>
#define MAXN 512
#define W 8
int n; uint64_t adj[MAXN][W]; int best; long long nodes;
// BBMC: colour sort candidate array
static int bufP[64][MAXN],bufCol[64][MAXN];
static uint64_t forb[64][MAXN][W];
int colour_sort(int depth,int *cand,int cs,int *P,int *col){
 int csize[MAXN]={0};int ncols=0;
 for(int j=0;j<cs;j++){int u=cand[j],c=0;
  while(c<ncols && (forb[depth][c][u>>6]>>(u&63)&1))c++;
  if(c==ncols){memset(forb[depth][c],0,sizeof(uint64_t)*W);ncols++;}
  for(int w=0;w<W;w++)forb[depth][c][w]|=adj[u][w];
  // store temporarily in bufP[depth] grouped later: use col as class id
  P[j]=u;col[j]=c;csize[c]++;
 }
 // reorder by class
 int tmpP[MAXN],tmpC[MAXN],idx=0;
 for(int c=0;c<ncols;c++)for(int j=0;j<cs;j++)if(col[j]==c){tmpP[idx]=P[j];tmpC[idx]=c+1;idx++;}
 memcpy(P,tmpP,sizeof(int)*cs);memcpy(col,tmpC,sizeof(int)*cs);
 return cs;
}
void expand(int depth,int *P,int *col,int psize){
 for(int i=psize-1;i>=0;i--){
  if(depth+col[i]<=best)return;
  int v=P[i];nodes++;
  int cand[MAXN],cs=0;
  for(int j=0;j<i;j++){int u=P[j];if(adj[v][u>>6]>>(u&63)&1)cand[cs++]=u;}
  if(cs==0){if(depth+1>best)best=depth+1;continue;}
  int ns=colour_sort(depth,cand,cs,bufP[depth],bufCol[depth]);
  expand(depth+1,bufP[depth],bufCol[depth],ns);
 }
}
int omega(int complement){
 static uint64_t orig[MAXN][W];memcpy(orig,adj,sizeof adj);
 if(complement)for(int i=0;i<n;i++)for(int j=0;j<n;j++){if(i==j)adj[i][j>>6]&=~(1ULL<<(j&63));else if(orig[i][j>>6]>>(j&63)&1)adj[i][j>>6]&=~(1ULL<<(j&63));else adj[i][j>>6]|=(1ULL<<(j&63));}
 int cand[MAXN];for(int v=0;v<n;v++)cand[v]=v;
 int P[MAXN],col[MAXN];colour_sort(63,cand,n,P,col);
 best=0;nodes=0;expand(0,P,col,n);
 memcpy(adj,orig,sizeof adj);return best;
}
int main(int argc,char**argv){
 // args: q d mask  (cyclotomic union of classes in mask, q prime)
 int q=atoi(argv[1]);int d=atoi(argv[2]);int mask=atoi(argv[3]);n=q;
 // primitive root
 int phi=q-1;int fac[32],nf=0;int tmp=phi;
 for(int p=2;p*p<=tmp;p++){if(tmp%p==0){fac[nf++]=p;while(tmp%p==0)tmp/=p;}}if(tmp>1)fac[nf++]=tmp;
 int g=2;for(;g<q;g++){int ok=1;for(int i=0;i<nf;i++){long r=1,b=g,e=phi/fac[i];while(e){if(e&1)r=r*b%q;b=b*b%q;e>>=1;}if(r==1){ok=0;break;}}if(ok)break;}
 int logg[10000];long cur=1;for(int i=0;i<phi;i++){logg[cur]=i;cur=cur*g%q;}
 int S[10000]={0};
 for(int x=1;x<q;x++){int cls=logg[x]%d;if(mask>>cls&1)S[x]=1;}
 // check symmetric
 for(int x=1;x<q;x++)if(S[x]!=S[q-x]){printf("not symmetric\n");return 2;}
 memset(adj,0,sizeof adj);
 for(int i=0;i<q;i++)for(int j=0;j<q;j++)if(i!=j){int diff=(j-i+q)%q;if(S[diff])adj[i][j>>6]|=1ULL<<(j&63);}
 int deg=0;for(int x=1;x<q;x++)deg+=S[x];
 int om=omega(0);long long n1=nodes;int al=omega(1);
 printf("q=%d d=%d mask=%d g=%d deg=%d omega=%d alpha=%d nodes=%lld/%lld ratio=%.4f\n",q,d,mask,g,deg,om,al,n1,nodes,(om>al?om:al)/(log(q)/log(2)));
 return 0;
}
