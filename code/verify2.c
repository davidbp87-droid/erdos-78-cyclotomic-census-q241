// Independent exact max-clique check: Tomita MCQ style, adjacency as bitsets,
// greedy colouring bound. Reads q d mask, prints omega alpha.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#define MAXN 256
int n; uint64_t adj[MAXN][4]; int best;
void expand(int depth,int *R,int *col,int sz){
 for(int i=sz-1;i>=0;i--){
  if(depth+col[i]<=best)return;
  int v=R[i];
  int cand[MAXN],cs=0;
  for(int j=0;j<i;j++){int u=R[j];if(adj[v][u>>6]>>(u&63)&1)cand[cs++]=u;}
  // colour cand greedily into classes (independent sets)
  int cls[MAXN],ncol=0;uint64_t forb[MAXN][4];
  for(int j=0;j<cs;j++){int u=cand[j],c=0;
   while(c<ncol&&(forb[c][u>>6]>>(u&63)&1))c++;
   if(c==ncol){memset(forb[c],0,32);ncol++;}
   for(int w=0;w<4;w++)forb[c][w]|=adj[u][w];
   cls[j]=c;}
  int newR[MAXN],newC[MAXN],ns=0;
  for(int c=0;c<ncol;c++)for(int j=0;j<cs;j++)if(cls[j]==c){newR[ns]=cand[j];newC[ns]=c+1;ns++;}
  if(ns==0){if(depth+1>best)best=depth+1;}
  else expand(depth+1,newR,newC,ns);
 }
}
int omega(int complement){
 static uint64_t orig[MAXN][4];memcpy(orig,adj,sizeof adj);
 if(complement)for(int i=0;i<n;i++)for(int j=0;j<n;j++){
   if(i!=j&&!(orig[i][j>>6]>>(j&63)&1))adj[i][j>>6]|=1ULL<<(j&63);
   else adj[i][j>>6]&=~(1ULL<<(j&63));}
 int R[MAXN],col[MAXN];
 // initial greedy colouring of all vertices
 int cls[MAXN],ncol=0;uint64_t forb[MAXN][4];
 for(int u=0;u<n;u++){int c=0;while(c<ncol&&(forb[c][u>>6]>>(u&63)&1))c++;
  if(c==ncol){memset(forb[c],0,32);ncol++;}
  for(int w=0;w<4;w++)forb[c][w]|=adj[u][w];cls[u]=c;}
 int ns=0;for(int c=0;c<ncol;c++)for(int u=0;u<n;u++)if(cls[u]==c){R[ns]=u;col[ns]=c+1;ns++;}
 best=0;expand(0,R,col,ns);
 memcpy(adj,orig,sizeof adj);return best;
}
int main(int argc,char**argv){
 int q=atoi(argv[1]),d=atoi(argv[2]),mask=atoi(argv[3]);n=q;
 int phi=q-1,fac[32],nf=0,tmp=phi;
 for(int p=2;p*p<=tmp;p++){if(tmp%p==0){fac[nf++]=p;while(tmp%p==0)tmp/=p;}}if(tmp>1)fac[nf++]=tmp;
 int g=2;for(;g<q;g++){int ok=1;for(int i=0;i<nf;i++){long r=1,b=g,e=phi/fac[i];while(e){if(e&1)r=r*b%q;b=b*b%q;e>>=1;}if(r==1){ok=0;break;}}if(ok)break;}
 int logg[10000];long cur=1;for(int i=0;i<phi;i++){logg[cur]=i;cur=cur*g%q;}
 int S[10000]={0};
 for(int x=1;x<q;x++)if(mask>>(logg[x]%d)&1)S[x]=1;
 for(int x=1;x<q;x++)if(S[x]!=S[q-x]){printf("not symmetric\n");return 2;}
 memset(adj,0,sizeof adj);
 for(int i=0;i<q;i++)for(int j=0;j<q;j++)if(i!=j&&S[(j-i+q)%q])adj[i][j>>6]|=1ULL<<(j&63);
 printf("%d %d\n",omega(0),omega(1));
 return 0;
}
