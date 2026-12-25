#include <bits/stdc++.h>
using namespace std;typedef long long ll;
int main(int c,char**v){FILE*f=fopen(v[1],"r");ll n,I,B;fscanf(f,"%lld%lld%lld",&n,&I,&B);vector<double>q(n+1);vector<ll>O(n+1),P(n+1),X(n+1);double Q=0;for(int i=1;i<=n;i++)fscanf(f,"%lf%lld%lld%lld",&q[i],&O[i],&P[i],&X[i]),Q+=q[i];
vector<vector<double>>G(n+1,vector<double>(n+1)),E=G;for(auto*M:{&G,&E})for(int i=1;i<=n;i++)for(int j=1;j<=n;j++)fscanf(f,"%lf",&(*M)[i][j]);int m;fscanf(f,"%d",&m);vector<array<int,2>>e(m);for(auto&x:e)fscanf(f,"%d%d",&x[0],&x[1]);vector<int>L(n+1),H(n+1),pos(n+1),h;for(int i=1;i<=n;i++)fscanf(f,"%d%d",&L[i],&H[i]);
ifstream o(v[2]);int x;while(o>>x)h.push_back(x);if((ll)h.size()!=n){puts("BAD len");return 0;}ll ctx=I;__int128 C=0;double g=0,r=0;for(int i=0;i<n;i++){x=h[i];if(x<1||x>n||pos[x]){puts("BAD perm");return 0;}pos[x]=i+1;C+=(__int128)P[x]*ctx+(__int128)X[x]*O[x];ctx+=O[x];if(i)g+=G[h[i-1]][x],r+=E[h[i-1]][x];if(i+1<L[x]||i+1>H[x]){puts("BAD window");return 0;}}
for(auto&x:e)if(pos[x[0]]>=pos[x[1]]){puts("BAD prec");return 0;}if(C>B){puts("BAD budget");return 0;}printf("%.6f %.4f\n",100*(Q+g)/(Q+100*(n-1))*exp(-.002*r)*exp(-(double)C/B),(double)C/B);}
