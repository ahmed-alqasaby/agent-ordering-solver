// 2291A, splice search. Standalone C++17. Local flags: --stats --ms N --seed N.
#pragma GCC optimize("O3")
#include <bits/stdc++.h>
#include <cassert>
using namespace std;
using ll=long long;
constexpr int N=502;
using Order=array<int,N>;
using Timer=chrono::steady_clock;
auto startTime=Timer::now();
double now(){return chrono::duration<double>(Timer::now()-startTime).count();}
double limit=4.88;
int spliceCount=0;double spliceGain=0;
int n,L[N],H[N];
ll B,O[N],P[N],base;
double Q;
struct Edge{float g,r;};
Edge e[N][N];
vector<int> in[N],out[N],links[N],incoming[N];
bitset<N> anc[N];
uint64_t seed=4312291;
unsigned rnd(){seed^=seed<<13;seed^=seed>>7;seed^=seed<<17;return seed>>16;}
int pick(int k){return (uint64_t(rnd())*k)>>32;}
double unit(){return (rnd()+.5)*0x1p-32;}
double lg(double x){return log(max(1e-8,x));}
struct Reader {
    char buf[65536]; int at=0,len=0;
    int get(){
        if(at==len){
            len=int(fread(buf,1,sizeof(buf),stdin));
            at=0;if(!len)return -1;
        }
        return buf[at++];
    }
    int first(){
        int c=get();
        while(c>=0&&c<=32)c=get();
        if(c<0)exit(0);
        return c;
    }
    ll integer(){
        int c=first();ll x=0;
        while(c>32){x=x*10+c-'0';c=get();}
        return x;
    }
    double real(){
        int c=first(),x=0;
        while(c>32&&c!='.'){x=x*10+c-'0';c=get();}
        int scale=1000;
        if(c=='.')while((c=get())>32){x=x*10+c-'0';scale/=10;}
        return (x*scale)*.001;
    }
} reader;
void readData(){
    n=reader.integer();ll init=reader.integer();B=reader.integer();seed+=B;
    for(int i=1;i<=n;i++){
        Q+=reader.real();O[i]=reader.integer();P[i]=reader.integer();
        base+=O[i]*reader.integer()+init*P[i];
    }
    for(int i=1;i<=n;i++)for(int j=1;j<=n;j++)e[i][j].g=reader.real();
    for(int i=1;i<=n;i++)for(int j=1;j<=n;j++)e[i][j].r=.002*reader.real();
    int m=reader.integer();
    while(m--){
        int i=reader.integer(),j=reader.integer();
        in[j].push_back(i);out[i].push_back(j);anc[j][i]=1;
    }
    for(int i=1;i<=n;i++){L[i]=reader.integer();H[i]=reader.integer();}
    for(int k=1;k<=n;k++)for(int i=1;i<=n;i++)if(anc[i][k])anc[i]|=anc[k];
    for(int i=1;i<=n;i++){
        L[i]=max(L[i],1+(int)anc[i].count());
        int d=0;for(int j=1;j<=n;j++)d+=anc[j][i];
        H[i]=min(H[i],n-d);
    }
    for(int t=0;t<n;t++){
        bool changed=false;
        for(int i=1;i<=n;i++)for(int j:out[i]){
            if(L[j]<=L[i])L[j]=L[i]+1,changed=true;
            if(H[i]>=H[j])H[i]=H[j]-1,changed=true;
        }
        if(!changed)break;
    }
}
int touchLo=N,touchHi=0;
struct Route{
    Order h{},pos{};
    ll o[N]{},p[N]{},c=0;
    double g=0,r=0,f=-1e99;
    void index(int a,int z){
        touchLo=min(touchLo,a);touchHi=max(touchHi,z);
        for(int k=a;k<z;k++){
            int u=h[k];pos[u]=k;
            o[k]=o[k-1]+O[u];p[k]=p[k-1]+P[u];
        }
    }
    void sync(const Route& x,int a,int z){
        if(a<z){
            size_t len=z-a;
            memcpy(&h[a],&x.h[a],len*sizeof(int));
            memcpy(o+a,x.o+a,len*sizeof(ll));memcpy(p+a,x.p+a,len*sizeof(ll));
            for(int k=a;k<z;k++)pos[h[k]]=k;
        }
        c=x.c;g=x.g;r=x.r;f=x.f;
    }
    void eval(){
        index(1,n+1);g=Q;r=0;c=base;
        for(int i=1;i<=n;i++){
            c+=P[h[i]]*o[i-1];
            auto x=e[h[i-1]][h[i]];g+=x.g;r+=x.r;
        }
        f=lg(g)-r-double(c)/B;
    }
    bool valid()const{
        for(int i=1;i<=n;i++){
            if(pos[i]<L[i]||pos[i]>H[i]||h[pos[i]]!=i)return false;
            for(int j:in[i])if(pos[j]>=pos[i])return false;
        }
        return true;
    }
};
Route best,cheap;
void save(const Route& s){
    if(s.c<cheap.c)cheap=s;
    if(s.c<=B&&s.f>best.f+1e-12)best=s;
}
Route construct(int mode){
    Route s;Order cnt{},deg{};ll so=0,sp=0;
    for(int i=1;i<=n;i++)cnt[H[i]]++,deg[i]=in[i].size(),so+=O[i],sp+=P[i];
    for(int k=1;k<=n;k++){
        int cap=k,count=0;
        while(cap<n&&(count+=cnt[cap])<cap-k+1)cap++;
        double high=-1e99;int u=0;
        for(int i=1;i<=n;i++)if(!deg[i]&&L[i]<=k&&H[i]<=cap){
            auto x=e[s.h[k-1]][i];
            double v=-double(O[i])/P[i];
            if(mode==1)v=-H[i];
            if(mode>=2)v=x.g/max(1.,Q+65*n)-x.r
               -(.04*pow(2.,mode%7))*(O[i]*sp-P[i]*so)/B+unit()*.06/n;
            if(v>high)high=v,u=i;
        }
        assert(u);s.h[k]=u;deg[u]=-1;cnt[H[u]]--;so-=O[u];sp-=P[u];
        for(int v:out[u])deg[v]--;
    }
    s.eval();save(s);return s;
}
void candidates(double g){
    for(int i=1;i<=n;i++)incoming[i].clear();
    for(int i=1;i<=n;i++){
        links[i].clear();
        auto value=[&](int u,int v){return e[u][v].g/max(1.,g)-e[u][v].r;};
        for(int j=1;j<=n;j++)if(i!=j&&!anc[i][j]&&L[i]<H[j]&&H[i]+1>=L[j]){
            bool ok=true;
            for(int v:out[i])if(anc[j][v]){ok=false;break;}
            if(ok)links[i].push_back(j);
        }
        for(int j:links[i])incoming[j].push_back(i);
        if(g>0)sort(links[i].begin(),links[i].end(),[&](int a,int b){return value(i,a)>value(i,b);});
    }
    if(g>0)for(int i=1;i<=n;i++)sort(incoming[i].begin(),incoming[i].end(),[&](int a,int b){
        return e[a][i].g-e[a][i].r*g>e[b][i].g-e[b][i].r*g;
    });
}
struct Move{int a,b,c,d;};
struct Delta{ll cost;double g,r;};
__attribute__((always_inline)) inline Delta delta(const Route& s,Move m){
    auto [a,b,c,d]=m;
    auto &h=s.h;
    ll x=s.o[b-1]-s.o[a-1],y=s.o[c-1]-s.o[b-1],z=s.o[d-1]-s.o[c-1];
    ll u=s.p[b-1]-s.p[a-1],v=s.p[c-1]-s.p[b-1],w=s.p[d-1]-s.p[c-1];
    Delta t{z*u-x*w+(z-x)*v+y*(u-w),0,0};
    auto replace=[&](int i,int j,int k){
        auto p=e[h[i]][h[j]],q=e[h[i]][h[k]];t.g+=double(q.g)-p.g;t.r+=double(q.r)-p.r;
    };
    replace(a-1,a,c);replace(b-1,b,d);replace(d-1,d,b==c?a:b);
    if(b<c)replace(c-1,c,a);
    return t;
}
bool legal(const Route& s,Move m){
    auto [a,b,c,d]=m;
    if(b==c&&b-a>d-c){
        for(int i=c;i<d;i++){
            int u=s.h[i];if(i+a-c<L[u])return false;
            for(int j:in[u])if(s.pos[j]>=a&&s.pos[j]<b)return false;
        }
        for(int i=a;i<b;i++)if(i+d-b>H[s.h[i]])return false;
        return true;
    }
    for(int i=a;i<b;i++){
        int u=s.h[i];if(i+d-b>H[u])return false;
        for(int j:out[u])if(s.pos[j]>=b&&s.pos[j]<d)return false;
    }
    for(int i=c;i<d;i++){
        int u=s.h[i];if(i+a-c<L[u])return false;
        if(c>b)for(int j:in[u])if(s.pos[j]>=b&&s.pos[j]<c)return false;
    }
    int shift=d-c-(b-a);
    if(shift)for(int i=b;i<c;i++)if(i+shift<L[s.h[i]]||i+shift>H[s.h[i]])return false;
    return true;
}
void applyMove(Route& s,Move m,Delta t){
    auto [a,b,c,d]=m;int *h=s.h.data();
    rotate(h+a,h+c,h+d);
    if(b<c)rotate(h+a+d-c,h+b+d-c,h+d);
    s.index(a,d);s.c+=t.cost;s.g+=t.g;s.r+=t.r;
    s.f=lg(s.g)-s.r-double(s.c)/B;save(s);
}
double dp[N][N][2];
unsigned char parentOf[N][N][2];
void weave(Route& s,int a,int d,int mode,double mu,bool rescue){
    int len=d-a,cut=1+pick(len-1),num[2]={};
    Order chain[2]{},side{},req{};
    ll pref[2][N]{};
    chain[0][0]=chain[1][0]=s.h[a-1];
    for(int k=a;k<d;k++){
        int u=s.h[k],b=mode==0?(k-a>=cut):mode==1?pick(2):((k-a)/mode)%2;
        side[u]=b;int i=++num[b];chain[b][i]=u;pref[b][i]=pref[b][i-1]+O[u];
    }
    if(!num[0]||!num[1])return;
    Order idx{};
    for(int b=0;b<2;b++)for(int i=1;i<=num[b];i++)idx[chain[b][i]]=i;
    for(int k=a;k<d;k++){
        int u=s.h[k];for(int v:in[u])if(side[v]!=side[u])req[u]=max(req[u],idx[v]);
    }
    double inv=1/max(1.,s.g);
    auto val=[&](int u,int v){return rescue?0.:e[u][v].g*inv-e[u][v].r;};
    dp[0][0][0]=dp[0][0][1]=0;
    for(int i=0;i<=num[0];i++)for(int j=0;j<=num[1];j++)if(i+j){
        int pos=a+i+j-1;
        for(int b=0;b<2;b++){
            int u=b?chain[1][j]:chain[0][i];
            auto &f=dp[i][j][b];f=-1e90;
            if(!(b?j:i)||pos<L[u]||pos>H[u]||req[u]>(b?i:j))continue;
            int x=i-!b,y=j-b;
            double p=dp[x][y][0]+val(chain[0][x],u),q=dp[x][y][1]+val(chain[1][y],u);
            f=max(p,q)-double((pref[0][x]+pref[1][y])*P[u])*mu/B;
            parentOf[i][j][b]=q>p;
        }
    }
    int i=num[0],j=num[1];
    int b=dp[i][j][1]+val(chain[1][j],s.h[d])>dp[i][j][0]+val(chain[0][i],s.h[d]);
    Route t=s;
    for(int k=d-1;k>=a;k--){
        int prev=parentOf[i][j][b];t.h[k]=b?chain[1][j--]:chain[0][i--];b=prev;
    }
    t.eval();save(t);
    if(rescue?t.c<s.c:t.c<=B&&t.f>s.f)s=t;
}
int neighbor(int u,bool reverse){
    auto &v=reverse?incoming[u]:links[u];
    if(v.empty())return 0;
    int k=min(40,(int)v.size());return v[pick(1+pick(k))];
}
Move propose(const Route& s,bool rescue){
    int type=pick(100),a=1+pick(n),b=1+pick(n);
    if(type<62&&!rescue){
        bool rev=pick(2);int u=s.h[a],v=neighbor(u,rev);
        if(v){
            if(rev)swap(u,v);
            int x=s.pos[u]+1,y=s.pos[v];
            if(x!=y){
                int z=0;
                if(type<37){
                    int w=neighbor(s.h[y-1],false);
                    if(w)z=s.pos[w];
                    if(!((x<y&&y<z)||(y<z&&z<x)||(z<x&&x<y)))z=0;
                }
                if(!z){
                    int len=1+pick(1+pick(12));
                    if(x<y)z=pick(2)?min(n+1,y+len):max(1,x-len);
                    else z=y+1+pick(x-y-1);
                }
                if(z!=x&&z!=y){
                    if(x>y)swap(x,y);
                    if(y>z)swap(y,z);
                    if(x>y)swap(x,y);
                    return {x,y,y,z};
                }
            }
        }
    }
    if(pick(4))b=clamp(a+pick(2*min(n,30)+1)-min(n,30),1,n);
    if(a==b)b=a%n+1;
    if(a>b)swap(a,b);
    if(type>=78){
        int k=1+pick(min((b-a+1)/2,1+pick(8)));
        return {a,a+k,b+1-k,b+1};
    }
    int mid=a+1+pick(b-a);
    if(pick(2))mid=pick(2)?a+1:b;
    return {a,mid,mid,b+1};
}
long long tries=0;
void anneal(Route& s,double until,double high,double low,bool rescue){
    double start=now(),penalty=4;
    while(now()<until){
        double frac=(now()-start)/(until-start);
        double temp=high*pow(low/high,frac);
        int over=0;
        for(int step=0;step<1024;step++){
            tries++;over+=s.c>B;
            auto m=propose(s,rescue);
            auto t=delta(s,m);
            double df=-double(t.cost)/B;
            if(!rescue){
                df-=t.r+penalty*double(max(0LL,s.c+t.cost-B)-max(0LL,s.c-B))/B;
                double threshold=temp*log(unit());
                if(s.g>1e-6&&df+t.g/s.g<threshold)continue;
                df+=lg(s.g+t.g)-lg(s.g);
                if(df<threshold)continue;
            }else if(df<0&&df<temp*log(unit()))continue;
            if(legal(s,m)){
                applyMove(s,m,t);
                if(rescue&&s.c<=B)return;
            }
        }
        if(over>600)penalty=min(1e5,penalty*1.25);
        else if(over<150)penalty=max(1.,penalty*.9);
    }
}
void descend(Route& s,double until,bool rescue,int width){
    bool changed=true;
    while(changed&&now()<until){
        changed=false;
        for(int a=1;a<n&&now()<until;a++){
            double high=0;Move bm{};Delta bd{};
            auto test=[&](Move m){
                auto t=delta(s,m);double f=-double(t.cost)/B;
                if(!rescue){
                    if(s.c+t.cost>B||f+t.g/max(1e-8,s.g)-t.r<=high)return;
                    f+=lg(s.g+t.g)-lg(s.g)-t.r;
                }
                if(f>high&&legal(s,m))high=f,bm=m,bd=t;
            };
            for(int d=a+2;d<=n+1;d++){
                if(d>a+2)test({a,a+1,d-1,d});
                for(int k=1;k<=width&&a+k<d;k++){
                    test({a,a+k,a+k,d});
                    if(d-k>a+width)test({a,d-k,d-k,d});
                }
            }
            if(high>1e-14){applyMove(s,bm,bd);changed=true;}
        }
    }
}
void exact(Route& s,int k,ll cost,ll length,double g,double risk){
    if(cost>B)return;
    if(k>n){
        double f=lg(g)-double(cost)/B-risk;
        if(f>best.f){s.eval();save(s);}
        return;
    }
    for(int i=1;i<=n;i++)if(!s.pos[i]&&L[i]<=k&&k<=H[i]){
        bool ok=true;for(int v:in[i])if(!s.pos[v])ok=false;
        if(!ok)continue;
        auto t=e[s.h[k-1]][i];s.h[k]=i;s.pos[i]=k;
        exact(s,k+1,cost+length*P[i],length+O[i],g+t.g,risk+t.r);
        s.pos[i]=0;
    }
}
void costDP(Route &s,int a,int len,double deadline){
    int M=1<<len;
    Order local{},need{};
    for(int i=0;i<len;i++)local[s.h[a+i]]=1<<i;
    for(int i=0;i<len;i++)for(int u:in[s.h[a+i]])need[i]|=local[u];
    vector<ll> cost(M,LLONG_MAX),length(M);
    vector<unsigned char> last(M);
    cost[0]=0;
    for(int m=0;m<M-1;m++){
        if(!(m&2047)&&now()>deadline)return;
        if(cost[m]==LLONG_MAX)continue;
        int pos=a+__builtin_popcount(m);
        for(int bits=M-1-m;bits;bits&=bits-1){
            int i=__builtin_ctz(bits),u=s.h[a+i];
            if((need[i]&~m)||L[u]>pos||H[u]<pos)continue;
            int z=m|(1<<i);ll next=cost[m]+length[m]*P[u];
            if(next<cost[z])cost[z]=next,length[z]=length[m]+O[u],last[z]=i;
        }
    }
    Route t=s;
    for(int m=M-1,k=a+len-1;m;k--){
        int i=last[m];t.h[k]=s.h[a+i];m^=1<<i;
    }
    t.eval();save(t);
    if(t.c<s.c)s=t;
}

void bridges(Route& s,double end){
    struct Pair{double value;int x;};
    vector<vector<Pair>> pairs(n+2);
    for(int pass=0;pass<10&&now()<end;pass++){
        double inv=1/max(1.,s.g);
        auto edge=[&](int i,int j){
            auto v=e[s.h[i-1]][s.h[j]];return v.g*inv-v.r;
        };
        for(int a=1;a<=n-1;a++){
            auto& q=pairs[a];q.clear();
            for(int c=a+2;c<=n+1;c++){
                if(c<=n&&L[s.h[c]]>a)continue;
                double gain=edge(a,c)+edge(c,a)-edge(a,a)-edge(c,c);
                q.push_back({gain,c});
            }
            if(q.size()>20){
                nth_element(q.begin(),q.begin()+20,q.end(),[](Pair x,Pair y){return x.value>y.value;});
                q.resize(20);
            }
        }
        bool changed=false;
        for(int a=1;a<=n-2&&now()<end;a++){
            double high=1e-12;Move bm{};Delta bd{};
            for(auto ac:pairs[a]){
                int c=ac.x;if(c>n)continue;
                for(int b=a+1;b<c;b++)for(auto bj:pairs[b]){
                    int d=bj.x;if(d<=c)continue;
                    Move m{a,b,c,d};
                    auto t=delta(s,m);
                    if(s.c+t.cost>B||t.g*inv-t.r-double(t.cost)/B<=high)continue;
                    double gain=lg(s.g+t.g)-lg(s.g)-t.r-double(t.cost)/B;
                    if(gain>high&&legal(s,m))high=gain,bm=m,bd=t;
                }
            }
            if(high>1e-12){applyMove(s,bm,bd);changed=true;}
        }
        if(!changed)break;
    }
}
long long rounds, repairs, climbs, wins, widenG;
double du[N],dv[N];
void rerank(const Route&,double);
float merit[N][N], meritT[N][N];
enum Family { ChainKick, RebuildKick, LinkKick, RotationKick, SwapKick, FamilyCount };
static const char* familyNames[FamilyCount] = {"chain", "rebuild", "link", "rotation", "swap"};
struct FamilyStats {
    long long attempts=0, kickSuccess=0, accepted=0, rejected=0, bestHits=0;
    double acceptedDelta=0, bestGain=0;
};
FamilyStats familyStats[4][FamilyCount];
struct LossScale {
    double losses[64], multiplier=1;
    int count=0;
    void observe(double loss,double hot){
        losses[count++]=loss;
        if(count<64)return;
        count=0;
        nth_element(losses,losses+15,losses+64);
        double target=clamp(losses[15]/(hot*log(4.)),.70,1.40);
        multiplier+=.25*(target-multiplier);
    }
};
struct Engine {
    Family family=ChainKick;
    double hot=0;
    double anchor=0;
    void refresh(){
        if(anchor>0&&abs(s.g-anchor)<anchor*.012)return;
        anchor=max(1e-8,s.g);
        for(int i=0;i<=n;i++)for(int j=0;j<=n;j++){
            float v=float(e[i][j].g/anchor-e[i][j].r-du[i]-dv[j]);
            merit[i][j]=v; meritT[j][i]=v;
        }
    }
    Route s;
    int stack[N], sz=0;
    bool dirty[N]{};
    int k=4, reach=15, gapRate=12;
    bool targeted=false, isWide=false;
    int chainCap=6,depthBase=2,depthRange=6;long long widened=0;
    int runIndex=0;
    double inv, beta, price, end, tol;
    Move bm;
    Delta bd;
    double high;
    void push(int p){
        if(p<0||p>n)return;
        int u=s.h[p];
        if(!dirty[u]){dirty[u]=true;stack[sz++]=u;}
    }
    void apply(Move m,Delta t){
        applyMove(s,m,t);
        auto [a,b,c,d]=m;
        push(a-1);push(d-1);push(a+d-c-1);
        if(c>b)push(d-b+a-1);
    }
    inline double value(int a,int b)const{return e[a][b].g*inv-e[a][b].r;}
    __attribute__((always_inline)) inline double change(Delta t)const{
        double x=t.g*inv;
        double f=x-t.r-double(t.cost)*beta;
        if(s.c+t.cost>B||s.c>B)
            f-=price*double(max(0LL,s.c+t.cost-B)-max(0LL,s.c-B))*beta;
        return f;
    }
    __attribute__((always_inline)) inline void test(Move m){
        if(m.b==m.c){
            auto &h=s.h;
            int a=m.a-1,b=m.b-1,c=m.d-1;
            auto A=merit[h[a]],D=merit[h[b]],C=merit[h[c]];
            int u=h[a+1],v=h[b+1],w=h[c+1];
            ll dc=(s.o[c]-s.o[b])*(s.p[b]-s.p[a])-(s.p[c]-s.p[b])*(s.o[b]-s.o[a]);
            double approx=A[v]-A[u]+D[w]-D[v]+C[u]-C[w]-dc*beta;
            if(approx<=high&&s.c<=B)return;
        }
        Delta t=delta(s,m);
        double d=change(t);
        if(d<=high||!legal(s,m))return;
        double x=t.g*inv;
        d+=abs(x)<.025?-x*x*(.5-x*(1./3.-x*.25)):lg(s.g+t.g)-lg(s.g)-x;
        if(d>high)high=d,bm=m,bd=t;
    }
    inline void exchange(int a,int b){
        if(a>b)swap(a,b);
        if(a<1||b>n||a==b||L[s.h[b]]>a||H[s.h[a]]<b)return;
        if(s.c<=B&&b>a+1){
            auto &h=s.h;
            int u=h[a],v=h[b],al=h[a-1],ar=h[a+1],bl=h[b-1],br=h[b+1];
            ll dx=O[v]-O[u], dy=P[v]-P[u];
            ll oMid=s.o[b-1]-s.o[a], pMid=s.p[b-1]-s.p[a];
            ll dc=O[v]*P[u]-O[u]*P[v]+dx*pMid-dy*oMid;
            float dm=(merit[al][v]-merit[al][u])+(merit[v][ar]-merit[u][ar])
                    +(merit[bl][u]-merit[bl][v])+(merit[u][br]-merit[v][br])
                    -float(dc*beta);
            if(dm<=float(high))return;
        }
        test({a,a+1,b,b+1});
    }
    inline void link(int x,int y,bool both,bool forward){
        if(x==y)return;
        auto &h=s.h;
        bool feas=(s.c<=B);
        float hiF=float(high), bF=float(beta);
        if(x<y){
            if((forward||both)&&L[h[y]]<=x&&H[h[x]]>x){
                int z=min({n+1,y+reach,y+H[h[x]]-x});
                int hx=h[x-1], ux=h[x], hy=h[y-1], vy=h[y];
                float baseM=merit[hx][vy]-merit[hx][ux]-merit[hy][vy];
                const float *my=merit[hy], *mu=meritT[ux];
                ll so_xy=s.o[y-1]-s.o[x-1], sp_xy=s.p[y-1]-s.p[x-1];
                for(int d=y+1;d<=z;d++){
                    if(L[h[d-1]]>d-1-(y-x))break;
                    if(feas){
                        int hz=h[d-1], wz=h[d];
                        ll dc=(s.o[d-1]-s.o[y-1])*sp_xy-(s.p[d-1]-s.p[y-1])*so_xy;
                        float approx=baseM+my[wz]+mu[hz]-merit[hz][wz]-float(dc)*bF;
                        if(approx<=hiF)continue;
                    }
                    test({x,y,y,d});
                    hiF=float(high);
                }
            }
            if((!forward||both)&&H[h[x-1]]>=y-1&&L[h[y-1]]<y-1){
                int z=max({1,x-reach,x+L[h[y-1]]-y+1});
                int hy=h[x-1], vy=h[x], hz=h[y-1], wz=h[y];
                float baseM=merit[hy][wz]-merit[hy][vy]-merit[hz][wz];
                const float *mv=meritT[vy], *mz=merit[hz];
                ll so_xy=s.o[y-1]-s.o[x-1], sp_xy=s.p[y-1]-s.p[x-1];
                for(int a=x-1;a>=z;a--){
                    if(H[h[a]]<a+(y-x))break;
                    if(feas){
                        int hx=h[a-1], ux=h[a];
                        ll dc=so_xy*(s.p[x-1]-s.p[a-1])-sp_xy*(s.o[x-1]-s.o[a-1]);
                        float approx=baseM+mv[hx]+mz[ux]-merit[hx][ux]-float(dc)*bF;
                        if(approx<=hiF)continue;
                    }
                    test({a,x,x,y});
                    hiF=float(high);
                }
            }
        }else{
            int l=max(y+1,x+y-H[h[y]]),r=min(x-1,x-1+y-L[h[x-1]]);
            if(l<=r){
                int hx=h[y-1], ux=h[y], hz=h[x-1], wz=h[x];
                float baseM=merit[hz][ux]-merit[hx][ux]-merit[hz][wz];
                const float *mx=merit[hx], *mw=meritT[wz];
                ll so_y=s.o[y-1], sp_y=s.p[y-1], so_x=s.o[x-1], sp_x=s.p[x-1];
                for(int b=l;b<=r;b++){
                    if(feas){
                        int hy=h[b-1], vy=h[b];
                        ll dc=(so_x-s.o[b-1])*(s.p[b-1]-sp_y)-(sp_x-s.p[b-1])*(s.o[b-1]-so_y);
                        float approx=baseM+mx[vy]+mw[hy]-merit[hy][vy]-float(dc)*bF;
                        if(approx>hiF){test({y,b,b,x}); hiF=float(high);}
                    }else{
                        test({y,b,b,x});
                    }
                    if(b==l+2&&r-b>3)b=r-3;
                }
            }
        }
        exchange(x,y);exchange(x-1,y-1);
    }
    void scan(int p){
        auto &h=s.h;
        int u=h[p],v=h[p+1];
        inv=1./max(1e-8,s.g); high=1e-12;
        double floor=(u&&v)?value(u,v)-tol:-1e10;
        if(u){
            int len=min(k,(int)links[u].size());
            for(int a=0;a<len;a++){
                int w=links[u][a];
                if(w!=v&&value(u,w)>=floor)link(p+1,s.pos[w],false,true);
            }
        }
        if(v){
            int len=min(k,(int)incoming[v].size());
            for(int a=0;a<len;a++){
                int w=incoming[v][a];
                if(w!=u&&value(w,v)>=floor)link(s.pos[w]+1,p+1,false,false);
            }
        }
        if(high>1e-12){apply(bm,bd);climbs++;}
    }
    void climb(){
        int c=0;
        while(sz){
            int u=stack[--sz];dirty[u]=false;
            scan(s.pos[u]);
            if((++c&255)==0&&now()>=end){while(sz)dirty[stack[--sz]]=false;break;}
        }
    }
    void long3optPass(){
        auto &h=s.h;
        inv=1./max(1e-8,s.g);
        for(int p=1;p<n;p++){
            int u=h[p];
            high=1e-12;
            auto &ls=links[u]; int l1=min(6,(int)ls.size());
            for(int i=0;i<l1;i++){
                int v=ls[i], q=s.pos[v];
                if(q==p+1)continue;
                int x=p+1, y=q;
                if(x<y){
                    if(L[h[y]]<=x){
                        int hy=h[y-1], ux=h[x];
                        auto &ls2=links[hy]; int l2=min(8,(int)ls2.size());
                        for(int j=0;j<l2;j++){int d=s.pos[ls2[j]]; if(d>y+reach&&d<=n+1)test({x,y,y,d});}
                        auto &ls3=incoming[ux]; int l3=min(8,(int)ls3.size());
                        for(int j=0;j<l3;j++){int d=s.pos[ls3[j]]+1; if(d>y+reach&&d<=n+1)test({x,y,y,d});}
                    }
                    if(H[h[x-1]]>=y-1){
                        int ux=h[x], hy=h[y-1];
                        auto &ls2=incoming[ux]; int l2=min(8,(int)ls2.size());
                        for(int j=0;j<l2;j++){int a=s.pos[ls2[j]]+1; if(a>=1&&a<x-reach)test({a,x,x,y});}
                        auto &ls3=links[hy]; int l3=min(8,(int)ls3.size());
                        for(int j=0;j<l3;j++){int a=s.pos[ls3[j]]; if(a>=1&&a<x-reach)test({a,x,x,y});}
                    }
                }else{
                    int hy=h[y-1], ux=h[x];
                    auto &ls2=links[hy]; int l2=min(8,(int)ls2.size());
                    for(int j=0;j<l2;j++){int b=s.pos[ls2[j]]; if(b>y&&b<x)test({y,b,b,x});}
                    auto &ls3=incoming[ux]; int l3=min(8,(int)ls3.size());
                    for(int j=0;j<l3;j++){int b=s.pos[ls3[j]]+1; if(b>y&&b<x)test({y,b,b,x});}
                }
            }
            if(high>1e-12){apply(bm,bd);climbs++;climb();}
        }
    }
    void all(){
        for(int p=0;p<=n;p++)push(p);
        climb();
        if(isWide)long3optPass();
    }
    bool rebuild(int center){
        int w=min(n,(isWide&&pick(2))?(80+pick(max(1,n-79))):(15+pick(45))),a=clamp(center-pick(w),1,n+1-w),d=a+w;
        int goal=min(3+pick(9),w-2),cnt=0;
        int x[16],y[N]; bool cut[N]{};
        auto remove=[&](int p){
            int l=1+pick(4),b=max(a,p-pick(l));
            for(int j=b;j<min(d,b+l)&&cnt<goal;j++)if(!cut[j-a]){
                cut[j-a]=true;x[cnt++]=s.h[j];
            }
        };
        remove(center);
        int u=s.h[center];
        for(int i=0;i<min(6,(int)links[u].size())&&cnt<goal;i++){
            int z=s.pos[links[u][i]];
            if(z>=a&&z<d&&pick(2))remove(z);
        }
        for(int j=0;j<5&&cnt<goal;j++)remove(a+pick(w));
        int m=0;y[0]=s.h[a-1];
        for(int j=a;j<d;j++)if(!cut[j-a])y[++m]=s.h[j];
        y[m+1]=s.h[d];
        float fmu=float(beta*(s.c>=B?price+1:1));
        float ym[N];
        for(int j=0;j<=m;j++)ym[j]=merit[y[j]][y[j+1]];
        while(cnt){
            int z=pick(cnt),v=x[z];x[z]=x[--cnt];
            int lo=max(0,L[v]-a-cnt),hi=min(m,H[v]-a);
            for(int j=1;j<=m;j++){
                if(anc[v][y[j]]||a+j>H[y[j]])lo=max(lo,j);
                if(anc[y[j]][v]||a+j-1+cnt<L[y[j]])hi=min(hi,j-1);
            }
            if(lo>hi)return false;
            int slot=-1;
            float val=-1e30f,off=0.f;
            const float *mvIn=meritT[v], *mvOut=merit[v];
            ll Ov=O[v], Pv=P[v];
            for(int j=lo;j<=hi;j++){
                int l=y[j],r=y[j+1];
                float f=mvIn[l]+mvOut[r]-ym[j]+off;
                if(f>val&&(j==hi||pick(12)))slot=j,val=f;
                off+=float(Ov*P[r]-O[r]*Pv)*fmu;
            }
            memmove(y+slot+2,y+slot+1,(m+1-slot)*sizeof(int));
            memmove(ym+slot+2,ym+slot+1,(m-slot)*sizeof(float));
            y[slot+1]=v;
            ym[slot]=merit[y[slot]][v];
            ym[slot+1]=merit[v][y[slot+2]];
            m++;
        }
        bool diff=false;
        for(int i=1;i<=w;i++)if(y[i]!=s.h[a+i-1]){
            if(a+i-1<L[y[i]]||a+i-1>H[y[i]])return false;
            diff=true;
        }
        if(!diff)return false;
        ll t=0,c=0;double g=0,r=0;
        for(int j=0;j<=w;j++){
            int p=a+j-1;
            if(j){c+=t*P[y[j]]-(s.o[p-1]-s.o[a-1])*P[s.h[p]];t+=O[y[j]];}
            auto before=e[s.h[p]][s.h[p+1]],after=e[y[j]][y[j+1]];
            g+=double(after.g)-before.g;r+=double(after.r)-before.r;
            if(s.pos[y[j]]+1!=s.pos[y[j+1]]||!y[j+1]) {
                if(!dirty[y[j]]){stack[sz++]=y[j];dirty[y[j]]=true;}
            }
        }
        copy(y+1,y+w+1,s.h.begin()+a);s.index(a,d);
        s.c+=c;s.g+=g;s.r+=r;s.f=lg(s.g)-s.r-double(s.c)/B;
        save(s);repairs++;return true;
    }
    void splice(){
        if(abs(s.f-best.f)<1e-11)return;
        int bound=0,cuts=0,diff=0;
        for(int i=1;i<n;i++){
            if(s.h[i]!=best.h[i])diff=1;
            bound=max(bound,best.pos[s.h[i]]);
            if(bound==i)cuts++;
        }
        if(!cuts||!diff)return;
        int parent[N][2],choice[N];
        double prev[2]{},cur[2],invG=1./max(1.,best.g);
        const Route *r[2]={&best,&s};
        bound=0;
        for(int i=1;i<=n;i++){
            bool cut=bound<i;
            bound=max(bound,best.pos[s.h[i]]);
            for(int b=0;b<2;b++){
                int v=r[b]->h[i];
                auto from=[&](int a){
                    auto q=e[r[a]->h[i-1]][v];
                    return prev[a]+q.g*invG-q.r;
                };
                double f=from(b);
                parent[i][b]=b;
                if(cut&&best.h[i-1]!=s.h[i-1]){
                    double g=from(b^1);
                    if(g>f)f=g,parent[i][b]=b^1;
                }else if(cut&&prev[b^1]>prev[b]){
                    f+=prev[b^1]-prev[b];parent[i][b]=b^1;
                }
                cur[b]=f-double(r[b]->o[i-1]*P[v])*beta;
            }
            prev[0]=cur[0];prev[1]=cur[1];
        }
        Route child;
        choice[n]=prev[1]>prev[0];
        for(int i=n;i>=1;i--){
            child.h[i]=r[choice[i]]->h[i];
            choice[i-1]=parent[i][choice[i]];
        }
        child.eval();
        if(child.c<=B&&child.f>best.f+1e-12&&child.valid()){
            spliceCount++;spliceGain+=100*(exp(child.f)-exp(best.f))/(Q+100*(n-1));
            save(child);
        }
    }
    bool chain(int p){
        auto &h=s.h;
        bool fixed[N]{};
        int depth=depthBase+pick(depthRange);
        while(depth--){
            float discount=depth ? float(.80+.20*unit()) : 0.f;
            float bTok=float(beta*(.45+unit()*1.15));
            float pBeta=float(price*beta);
            float top=-1e30f;
            int next=-1;
            const ll scRem=B-s.c;
            auto evalTrip=[&](int a,int b,int c,int x,int y,int z,float A,float D,float C,float remM,ll dc){
                float loss=A; int weak=x;
                if(D<loss)loss=D,weak=y;
                if(C<loss)loss=C,weak=z;
                float val=A+D+C-remM-discount*loss-float(dc)*bTok;
                if(dc>scRem)val-=float(dc-scRem)*pBeta;
                if(val<=top)return;
                Move m{a+1,b+1,b+1,c+1};
                if(!legal(s,m))return;
                bm=m;next=weak;top=val;
            };
            for(int side=0;side<2;side++){
                auto &ls=side?incoming[h[p+1]]:links[h[p]];
                int cap=min((int)ls.size(),chainCap);
                for(int i=0;i<cap;i++){
                    int q=s.pos[ls[i]]-(side==0);
                    if(q==p||fixed[h[q]]||pick(5)==0)continue;
                    int a=min(p,q),b=max(p,q);
                    if(fixed[h[a]]||fixed[h[b]])continue;
                    if(side==0 ? p<q : q<p){
                        // Case 1: trial(a-j, a, b) -> y=h[a], v=h[a+1], z=h[b], w=h[b+1] are INVARIANT!
                        int left=min({6,a,a+1-L[h[a+1]]});
                        if(left>0 && H[h[a]]>=b && L[h[b]]<=b-a+a){ // wait check exact
                            int y=h[a], v=h[a+1], z=h[b], w=h[b+1];
                            float D=merit[y][w];
                            float remYZ=merit[y][v]+merit[z][w];
                            const float *mv=meritT[v], *mz=merit[z];
                            ll so_ab=s.o[b]-s.o[a], sp_ab=s.p[b]-s.p[a];
                            int L_b1=L[v], L_c=L[z];
                            for(int j=1;j<=left;j++){
                                int aa=a-j;
                                if(H[h[aa+1]]<b+1-j)break;
                                if(fixed[h[aa]])continue;
                                if(L_b1>aa+1||L_c>b-a+aa)continue;
                                int x=h[aa], u=h[aa+1];
                                if(H[u]<aa+1+b-a)continue;
                                ll dc=so_ab*(s.p[a]-s.p[aa])-sp_ab*(s.o[a]-s.o[aa]);
                                evalTrip(aa,a,b,x,y,z,mv[x],D,mz[u],merit[x][u]+remYZ,dc);
                            }
                        }
                        // Case 2: trial(a, b, b+j) -> x=h[a], u=h[a+1], y=h[b], v=h[b+1] are INVARIANT!
                        int right=min({6,n-b,H[h[a+1]]-a-1});
                        if(right>0 && L[h[b+1]]<=a+1){
                            int x=h[a], u=h[a+1], y=h[b], v=h[b+1];
                            float A=merit[x][v];
                            float remXY=merit[x][u]+merit[y][v];
                            const float *my=merit[y], *mu=meritT[u];
                            ll so_ab=s.o[b]-s.o[a], sp_ab=s.p[b]-s.p[a];
                            int H_y=H[y], H_u=H[u];
                            for(int j=1;j<=right;j++){
                                int cc=b+j;
                                if(L[h[cc]]>a+j)break;
                                if(fixed[h[cc]])continue;
                                if(H_y<cc||H_u<a+1+j)continue;
                                int z=h[cc], w=h[cc+1];
                                ll dc=(s.o[cc]-s.o[b])*sp_ab-(s.p[cc]-s.p[b])*so_ab;
                                evalTrip(a,b,cc,x,y,z,A,my[w],mu[z],remXY+merit[z][w],dc);
                            }
                        }
                    }else{
                        // Case 3: trial(a, j, b) -> x=h[a], u=h[a+1], z=h[b], w=h[b+1] are INVARIANT!
                        int lo=max(a+1,a+1+b-H[h[a+1]]),hi=min(b-1,b+a-L[h[b]]);
                        if(lo<=hi){
                            int x=h[a], u=h[a+1], z=h[b], w=h[b+1];
                            float C=merit[z][u];
                            float remXZ=merit[x][u]+merit[z][w];
                            const float *mx=merit[x], *mw=meritT[w];
                            ll so_a=s.o[a], sp_a=s.p[a], so_b=s.o[b], sp_b=s.p[b];
                            int H_u=H[u], L_z=L[z];
                            for(int j=lo;j<=hi;j++){
                                if(!fixed[h[j]]){
                                    int y=h[j], v=h[j+1];
                                    if(L[v]<=a+1&&H[y]>=b&&H_u>=a+1+b-j&&L_z<=b-j+a){
                                        ll dc=(so_b-s.o[j])*(s.p[j]-sp_a)-(sp_b-s.p[j])*(s.o[j]-so_a);
                                        evalTrip(a,j,b,x,y,z,mx[v],mw[y],C,remXZ+merit[y][v],dc);
                                    }
                                }
                                if(j==lo+5&&hi-j>6)j=hi-6;
                            }
                        }
                    }
                }
            }
            if(next==-1)break;
            for(int t:{bm.a-1,bm.b-1,bm.d-1})fixed[h[t]]=true;
            fixed[next]=false;
            double prevBest=best.f;
            apply(bm,delta(s,bm));
            if(best.f>prevBest+1e-12)break;
            p=s.pos[next];
        }
        return sz!=0;
    }
    bool kick(){
        int center=1+pick(n),ty=pick(100);
        family=ty<gapRate?ChainKick:ty<gapRate+10?RebuildKick:
               ty<gapRate+12?LinkKick:ty<gapRate+19?RotationKick:SwapKick;
        if(ty<gapRate){
            inv=1./max(1.,s.g);
            int p=pick(n+1);
            auto bad=[&](int a){
                int u=s.h[a],v=s.h[a+1];
                return value(u,v)-du[u]-dv[v];
            };
            for(int i=0;i<3;i++){int j=1+pick(n-1);if(bad(j)<bad(p))p=j;}
            return chain(p);
        }
        if(targeted&&pick(2)){
            inv=1./max(s.g,1.);
            for(int k0=0;k0<2;k0++){
                int z=1+pick(n-1);
                auto merit=[&](int a){int u=s.h[a],v=s.h[a+1];return value(u,v)-du[u]-dv[v];};
                if(merit(z)<merit(center))center=z;
            }
        }
        if(ty<gapRate+10)return rebuild(center);
        if(ty<gapRate+12){
            int u=s.h[center];auto &ls=links[u];if(ls.empty())return false;
            inv=1./max(1.,s.g);high=-1e99;
            for(int j=0;j<2;j++){
                int v=ls[pick(1+pick(min(14,(int)ls.size())))];
                link(center+1,s.pos[v],true,true);
            }
            if(high<-1e90)return false;
            apply(bm,bd);return true;
        }
        int count=1+(!pick(3));
        for(int j=0;j<count;j++){
            for(int z=0;z<12;z++){
                int a=clamp(center+pick(17)-8,1,n),b=clamp(a+pick(57)-28,1,n);
                if(a==b)continue;
                if(a>b)swap(a,b);
                Move m{a,a+1,b,b+1};
                if(ty<gapRate+19){int q=a+1+pick(b-a);m={a,q,q,b+1};}
                if(!legal(s,m))continue;
                apply(m,delta(s,m));break;
            }
        }
        return sz!=0;
    }
    void run(double until,double t0,double t1){
        const int phase=min(runIndex++,3);
        if(hot==0)hot=t0;
        LossScale scales[FamilyCount];
        s=best;end=until;price=5;beta=1./B;tol=.012/n;
        double start=now(),temp=t0;anchor=0;refresh();
        double nextRank=start+(end-start)*.21;
        all();
        int over=0;
        Route old=s;
        double lastBest=best.f;long long stall=0;
        chainCap=6;depthBase=2;depthRange=6;
        const long long stallLimit=2500;
        while(now()<end){
            if((rounds&127)==0){
                if(now()>=nextRank&&end-now()>.05){
                    rerank(s,.65+unit()*.7);
                    nextRank+=max(.12,(end-start)*.24);
                }
                temp=t0*pow(t1/t0,(now()-start)/max(1e-8,end-start));
                price=clamp(price*(over>28?1.22:over<8?.91:1.),1.,10000.);
                over=0;
            }
            rounds++;over+=s.c>B;
            if(best.f>lastBest+1e-12){lastBest=best.f;stall=0;chainCap=6;depthBase=2;depthRange=6;}
            else if(++stall==stallLimit){chainCap=11;depthBase=3;depthRange=7;widened++;}
            touchLo=N;touchHi=0;
            const double bestBefore=best.f;
            const bool kicked=kick();
            FamilyStats &fs=familyStats[phase][family];
            fs.attempts++;
            if(!kicked)continue;
            fs.kickSuccess++;
            climb();
            double df=s.f-old.f-price*double(max(0LL,s.c-B)-max(0LL,old.c-B))*beta;
            bool rollback=false;
            if(df<0){
                double threshold=temp*log(unit());
                double decision=df;
                if(s.c<=B&&old.c<=B&&df< -1e-12){
                    auto &scale=scales[family];
                    decision=df/scale.multiplier;
                    scale.observe(-df,hot);
                }
                rollback=decision<threshold;
            }
            if((rounds&(isWide?3:15))==0){
                int lo=touchLo,hi=touchHi;
                splice();
                touchLo=lo;touchHi=hi;
            }
            if(rollback){
                fs.rejected++;
                s.sync(old,touchLo,touchHi);
            }else{
                fs.accepted++;
                fs.acceptedDelta+=df;
                old.sync(s,touchLo,touchHi);wins+=df>1e-10;
            }
            if(best.f>bestBefore+1e-12){
                fs.bestHits++;
                fs.bestGain+=best.f-bestBefore;
            }
            if(rounds%1024==0){
                s.eval();refresh();
                if(s.f-price*max(0LL,s.c-B)*beta<best.f-45*temp)s=best;
                all();
                old=s;
            }
        }
    }
};
double arcCost[N][N];
struct Profile {
    float at[N][N];
    void prepare(const Route& s){
        for(int u=1;u<=n;u++){
            ll lo=LLONG_MAX;
            for(int i=L[u]-1;i<H[u];i++)
                lo=min(lo,O[u]*(s.p[n]-s.p[i])+P[u]*s.o[i]);
            for(int i=0;i<=n;i++)
                at[u][i]=float((O[u]*(s.p[n]-s.p[i])+P[u]*s.o[i]-lo)/double(B));
        }
    }
    double charge(int u,int v)const{
        float best=1e8f;
        int a=max(L[u],L[v]-1),b=min(H[u],H[v]-1);
        for(int i=a;i<=b;i++)best=min(best,at[u][i-1]+at[v][i]);
        return best;
    }
} profile;
void matchSeed(const Route& ref,double bias,double until,bool adjust=false){
    double row[N]{},col[N]{},minD[N];
    int owner[N]{},way[N]{};
    bool used[N];
    const int m=n+1;
    if(adjust)profile.prepare(cheap);
    double weight=ref.c>.999*B?1.8:.50;
    for(int i=1;i<=m;i++){
        if((i&15)==0&&now()>=until)return;
        for(int j=1;j<=m;j++)arcCost[i][j]=1e5;
        if(i==m){for(int j=1;j<=n;j++)if(L[j]==1)arcCost[i][j]=0;continue;}
        if(H[i]==n)arcCost[i][m]=0;
        for(int j:links[i]){
            double diff=double(O[i]*P[j]-O[j]*P[i])/B;
            int dist=ref.pos[j]-ref.pos[i]-1;
            arcCost[i][j]=e[i][j].r-e[i][j].g/max(1.,ref.g)+bias*(abs(dist)/double(n)+diff*8);
            if(adjust)arcCost[i][j]+=weight*profile.charge(i,j);
        }
    }
    fill(col+1,col+m+1,1e10);
    for(int i=1;i<=m;i++){
        row[i]=*min_element(arcCost[i]+1,arcCost[i]+m+1);
        for(int j=1;j<=m;j++)col[j]=min(col[j],arcCost[i][j]-row[i]);
    }
    bool taken[N]{};
    for(int i=1;i<=m;i++)for(int j=1;j<=m;j++){
        if(!owner[j]&&arcCost[i][j]-row[i]==col[j]){
            owner[j]=i;taken[i]=true;break;
        }
    }
    for(int i=1;i<=m;i++){
        if(taken[i])continue;
        if(now()>until)return;
        fill(used,used+m+1,false);fill(minD,minD+m+1,1e10);
        int j=0;owner[0]=i;
        do{
            used[j]=true;
            int u=owner[j],k=0;
            double step=1e15;
            for(int t=1;t<=m;t++)if(!used[t]){
                double v=arcCost[u][t]-row[u]-col[t];
                if(v<minD[t])minD[t]=v,way[t]=j;
                if(minD[t]<step)step=minD[t],k=t;
            }
            for(int t=0;t<=m;t++){
                if(used[t])row[owner[t]]+=step,col[t]-=step;
                else minD[t]-=step;
            }
            j=k;
        }while(owner[j]);
        while(j){int t=way[j];owner[j]=owner[t];j=t;}
    }
    if(bias==0){
        for(int i=1;i<=n;i++){du[i]=-row[i];dv[i]=-col[i];}
        du[0]=-row[m];dv[0]=-col[m];
    }
    Order next{},visited{},rank{};
    for(int j=1;j<=m;j++)next[owner[j]]=j;
    vector<int> path;
    auto attach=[&](int i){
        while(!visited[i]){visited[i]=1;path.push_back(i);i=next[i];}
    };
    attach(m);
    while((int)path.size()<m){
        if(now()>until)return;
        double bestDiff=1e20;int a=0,b=0;
        for(int i:path)for(int j=1;j<=n;j++)if(!visited[j]){
            double v=arcCost[i][next[j]]+arcCost[j][next[i]]-arcCost[i][next[i]]-arcCost[j][next[j]];
            if(v<bestDiff)a=i,b=j,bestDiff=v;
        }
        attach(b);swap(next[a],next[b]);
    }
    int u=m;for(int i=1;i<=n;i++)rank[u=next[u]]=i;
    for(int mode=0;mode<3;mode++){
        Route t;Order cnt{},deg{};
        for(int i=1;i<=n;i++)cnt[H[i]]++,deg[i]=in[i].size();
        for(int k=1;k<=n;k++){
            int cap=k,count=0;
            while(cap<n&&(count+=cnt[cap])<cap-k+1)cap++;
            int prev=k>1?t.h[k-1]:m;
            int chosen=0;double high=-1e99;
            for(int i=1;i<=n;i++)if(!deg[i]&&L[i]<=k&&H[i]<=cap){
                double v=-rank[i];
                if(mode==1)v+=next[prev]==i?0.25*n:0.;
                if(mode==2)v=-.6*ref.pos[i]-.4*rank[i]+(next[prev]==i?.07*n:0.);
                if(v>high)chosen=i,high=v;
            }
            if(!chosen)return;
            deg[chosen]=-1;cnt[H[chosen]]--;t.h[k]=chosen;
            for(int j:out[chosen])deg[j]--;
        }
        t.eval();save(t);
    }

}

bool frontier(double end,bool rescue=false){
    struct Label{
        bitset<N> placed;
        uint64_t key;
        double val;
        int last,length;
    };
    const int width=n<=17?220000:18000;
    int size=1;while(size<3*width)size*=2;
    vector<int> slot(size,-1),history[N],allowed[N],due[N];
    vector<Label> cur(1),next;
    cur.reserve(width);next.reserve(width);
    uint64_t tag[N];mt19937_64 gen(124337);
    for(int i=1;i<=n;i++){
        tag[i]=gen();
        due[H[i]].push_back(i);
        for(int k=L[i];k<=H[i];k++)allowed[k].push_back(i);
    }
    int total=0;
    double inv=rescue?0.:1./max(1e-8,best.g);
    for(int k=1;k<=n;k++){
        if(now()>=end)return false;
        next.clear();
        auto& back=history[k];
        for(int z=0;z<(int)cur.size();z++){
            if(!(z&1023)&&now()>=end)return false;
            auto &old=cur[z];int must=0;
            for(int u:due[k])if(!old.placed[u]){
                if(must){must=-1;break;}
                must=u;
            }
            if(must<0)continue;
            for(int u:allowed[k]){
                if((must&&u!=must)||old.placed[u])continue;
                bool ok=true;
                for(int v:in[u])if(!old.placed[v]){ok=false;break;}
                if(!ok)continue;
                auto edge=e[old.last][u];
                double val=old.val+(rescue?0.:edge.g*inv-edge.r)
                           -double(old.length*P[u])*(rescue?1.:1./B);
                uint64_t key=old.key^tag[u];
                int hash=((key+u*0x9e3779b97f4a7c15ULL)*0x85ebca77c2b2ae63ULL>>24)&(size-1);
                auto set=old.placed;set[u]=1;
                while(slot[hash]!=-1){
                    auto &a=next[slot[hash]];
                    if(a.last==u&&a.placed==set)break;
                    hash=(hash+1)&(size-1);
                }
                int packed=(z<<9)|u;
                if(slot[hash]<0){
                    if((int)next.size()>=width||++total>8000000)return false;
                    slot[hash]=next.size();
                    next.push_back({set,key,val,u,old.length+int(O[u])});
                    back.push_back(packed);
                }else if(next[slot[hash]].val<val){
                    next[slot[hash]].val=val;back[slot[hash]]=packed;
                }
            }
        }
        if(next.empty())return false;
        swap(cur,next);
        fill(slot.begin(),slot.end(),-1);
    }
    int ix=0;
    for(int i=1;i<(int)cur.size();i++)if(cur[i].val>cur[ix].val)ix=i;
    Route s;
    for(int k=n;k>=1;k--){
        int packed=history[k][ix];s.h[k]=packed&511;ix=packed>>9;
    }
    s.eval();
    if(!s.valid())return false;
    double up=(rescue||best.g<1e-8)?1.:s.g*inv-1.-s.r-double(s.c)/B+lg(best.g)-best.f;
    save(s);return !rescue&&s.c<=B&&up<=1e-11;
}

void rerank(const Route& t,double weight){
    double inv=1./max(t.g,1.);
    int lo[N],hi[N];
    for(int i=1;i<=n;i++){
        lo[i]=L[i];hi[i]=H[i];
        for(int j:in[i])lo[i]=max(lo[i],t.pos[j]+1);
        for(int j:out[i])hi[i]=min(hi[i],t.pos[j]-1);
    }
    for(int i=1;i<=n;i++)for(int j:links[i]){
        int a=t.pos[i],b=t.pos[j],d=b-a-1;
        ll o=t.o[b-1]-t.o[a],p=t.p[b-1]-t.p[a];
        double x=double(o*P[i]-p*O[i])/B,y=double(p*O[j]-o*P[j])/B;
        double fee=.36/n;
        int moveI=b-(d>0),moveJ=a+(d>0);
        if(moveI<lo[i]||moveI>hi[i])x=max(0.,x)+fee;
        if(moveJ<lo[j]||moveJ>hi[j])y=max(0.,y)+fee;
        double shift=clamp(min(x,y),-.07/n,.22/n);
        double travel=min(.16,abs(d)*.00145)/n;
        int prev=t.h[b-1],next=t.h[a+1];
        double opportunity=.42*(e[prev][j].g*inv-e[prev][j].r-du[prev]-dv[j]+
                                 e[i][next].g*inv-e[i][next].r-du[i]-dv[next]);
        arcCost[i][j]=opportunity+e[i][j].r-e[i][j].g*inv+.57*(du[i]+dv[j])
            +weight*(travel+.65*shift)+(d==0?.15/n:0);
    }
    for(int i=1;i<=n;i++){
        auto &a=links[i],&b=incoming[i];
        partial_sort(a.begin(),a.begin()+min(14,(int)a.size()),a.end(),[&](int j,int k){return arcCost[i][j]<arcCost[i][k];});
        partial_sort(b.begin(),b.begin()+min(14,(int)b.size()),b.end(),[&](int j,int k){return arcCost[j][i]<arcCost[k][i];});
    }
}

void solve(){
    cheap.c=LLONG_MAX;
    construct(0);
    if(n<=10){Route s;exact(s,1,base,0,Q,0);return;}
    for(int i=1;i<=14&&now()<limit*.09;i++)construct(i);
    Route s=cheap;
    descend(s,limit*.045,true,2);
    for(int i=0;i<25&&now()<limit*.065;i++)weave(s,1,n+1,i%5,1,true);
    int spanSum=0;for(int i=1;i<=n;i++)spanSum+=H[i]-L[i];
    bool small=n<=17||spanSum<min(n*n/5,29*n);
    if(small&&!best.c)frontier(.28*limit,true);
    if(!best.c&&n<=21)costDP(s,1,n,limit*.9);
    while(!best.c&&now()<limit*.995){
        s=cheap;
        int k=min(n,16);
        costDP(s,1+pick(n-k+1),k,limit*.995);
        if(best.c)break;
        anneal(s,min(limit*.995,now()+.06),.08/n,.00001/n,true);
        if(!best.c)descend(s,min(limit*.995,now()+.025),true,5);
        for(int i=0;i<12&&!best.c&&now()<limit*.995;i++)weave(s,1,n+1,pick(10),1,true);
    }
    if(!best.c||now()>=limit*.89)return;
    if(small){
        for(int it=0;it<4;it++){
            double before=best.f;
            if(frontier(limit*.28)){limit=0;return;}
            if(best.f==before||now()>limit*.26)break;
        }
    }
    s=best;
    double dispersion=0,span=0;
    double factor=n/max(1.,s.g);
    auto v=[&](int a,int b){return e[a][b].g*factor-e[a][b].r*n;};
    for(int i=1;i<=n;i++){
        span+=H[i]-L[i];
        for(int k=1;k<=4;k++){
            int a=1+(i+k*29+k*k)%n,b=1+(i+k*37+2*k*k)%n,c=1+(i+k*43+3*k*k)%n;
            if(i==b||i==c||a==b||a==c)continue;
            dispersion+=abs(v(i,b)+v(a,c)-v(i,c)-v(a,b));
        }
    }
    bool costDriven=dispersion<.045*n;
    candidates(costDriven?s.g:0);
    bool wide=span>.50*n*n;
    bool usePrice=dispersion<1.25*n||s.c>=.988*B||wide;
    if(!costDriven){
        matchSeed(s,0,limit*.10,wide||s.c>=.988*B);

        s=best;
    }
    descend(s,limit*.035,false,2);
    double scale=0;
    for(int i=1;i<=n;i++){
        int j=1+pick(n);
        scale+=abs((e[i][j].g-e[i][s.h[s.pos[i]+1]].g)/max(1.,s.g)-e[i][j].r+e[i][s.h[s.pos[i]+1]].r);
    }
    scale=clamp(scale/n,.015/n,1.2/n);
    Engine search;
    if(costDriven){
        for(int round=0;round<4&&now()<limit*.93;round++){
            s=best;
            double end=limit*(round==0?.44:round==1?.68:round==2?.83:.93);
            anneal(s,end,scale*(round==0?.34:round==1?.16:.085),scale*.003,false);
            s=best;
            descend(s,min(limit*.95,end+.035),false,3);
            for(int i=0;i<24&&now()<end+.045;i++)weave(s,1,n+1,pick(8),1,false);
        }
    }else{
        double temp=clamp(scale*.44,.060/n,.38/n);
        search.gapRate=(wide?83:74);search.k=2;search.reach=5;
        search.targeted=usePrice; search.isWide=wide;
        rerank(best,.64);
        temp*=1.06;
        search.run(limit*.28,temp,temp*.38);
        search.gapRate=(wide?89:80);
        search.k=5;search.reach=11;
        if(now()<limit*.37){
            Route ref=best;
            matchSeed(ref,0,limit*.395,usePrice);
        }
        rerank(best,1.);
        search.run(limit*.58,temp*.49,temp*.21);
        rerank(best,.8);
        search.run(limit*.78,temp*.42,temp*.20);
        rerank(best,1.);
        search.run(limit*.98,temp*.36,temp*.07);
        widenG=search.widened;
    }
    s=best;bridges(s,limit*.982);
    descend(s,limit*.994,false,6);
    while(now()<limit*.997){
        int len=min(n,12+pick(100)),a=1+pick(n-len+1);
        weave(s,a,a+len,pick(9),s.c>.998*B?1+pick(6):1,false);
    }
}
double ddDeadline;
using Mask=uint64_t;
struct Node{Mask done; ll dc; double value; int last,prev;};
const int K=64, W=256;
static Node levels[K+1][W+2],pool[(W+2)*K];
ll so[8][256],sp[8][256];
int changes=0,edits=0;
void sweep(Route& s,int a,int k,int width,double mu,double balance){
    int id[K+1];int ext=s.h[a-1],end=s.h[a+k];
    Mask req[K]{},allow[K]{},due[K]{};
    for(int i=0;i<k;i++){
        int v=id[i]=s.h[a+i];
        for(int u:in[v])if(s.pos[u]>=a)req[i]|=1ULL<<(s.pos[u]-a);
        for(int b=0;b<k;b++){
            if(a+b>=L[v]&&a+b<=H[v])allow[b]|=1ULL<<i;
            if(a+b>=H[v])due[b]|=1ULL<<i;
        }
    }
    for(int j=0;j<(k+7)/8;j++)for(int bits=1;bits<(1<<min(8,k-8*j));bits++){
        int u=id[j*8+__builtin_ctz(bits)];
        so[j][bits]=so[j][bits&(bits-1)]+O[u];
        sp[j][bits]=sp[j][bits&(bits-1)]+P[u];
    }
    double A[K+1][K+1];
    auto val=[&](int u,int v){return e[u][v].g/s.g-e[u][v].r;};
    for(int i=0;i<=k;i++)for(int j=0;j<=k;j++){
        int u=i==k?ext:id[i],v=j==k?end:id[j];
        A[i][j]=val(u,v)-balance*val(u,i==k?id[0]:s.h[a+i+1])-(1-balance)*val(j==k?id[k-1]:s.h[a+j-1],v);
    }
    int num=1;levels[0][0]={0,0,0,k,-1};
    double cb=mu/B;
    for(int b=0;b<k;b++){
        if(now()>=ddDeadline)return;
        int count=0;
        levels[b+1][0]={(1ULL<<(b+1))-1,0,0,b,0};
        for(int p=0;p<num;p++){
            auto t=levels[b][p];
            Mask avail=allow[b]&~t.done, forced=due[b]&~t.done;
            if(forced){if(forced&(forced-1))continue;avail&=forced;}
            for(;avail;avail&=avail-1){
                int j=__builtin_ctzll(avail);
                if((req[j]&~t.done)||(!p&&j==b))continue;
                int u=id[j];
                Mask rem=((1ULL<<j)-1)&~t.done;
                ll o=0,w=0;
                while(rem){
                    int q=__builtin_ctzll(rem)/8,x=(rem>>(q*8))&255;
                    o+=so[q][x];w+=sp[q][x];rem&=~(255ULL<<(q*8));
                }
                ll d=O[u]*w-P[u]*o,c=t.dc+d;
                if(b+1==k&&s.c+c>B)continue;
                double v=t.value+A[t.last][j]-cb*d;
                if(b+1==k)v+=A[j][k];
                pool[count++]={t.done|(1ULL<<j),c,v,j,p};
            }
        }
        auto cmp=[](Node x,Node y){return x.value>y.value;};
        int shortlist=min(count,3*width);
        if(count>shortlist)nth_element(pool,pool+shortlist,pool+count,cmp);
        sort(pool,pool+shortlist,cmp);
        static int slot[8192],stamp[8192],it=0;it++;
        num=1;
        for(int i=0;i<shortlist&&num<width;i++){
            auto &t=pool[i];int x=((t.done^((t.last+1)*0x923bca5615b6d3ULL))*0x9e3779b97f4a7c15ULL)>>51;
            bool found=false;
            while(stamp[x]==it){
                auto &o=levels[b+1][slot[x]];
                if(o.done==t.done&&o.last==t.last){found=true;break;}
                x=(x+1)&8191;
            }
            if(!found){
                stamp[x]=it;slot[x]=num;levels[b+1][num++]=t;
            }
        }
    }
    Route bestLocal=s;
    for(int i=1;i<num;i++){
        Route t=s;int parent=i;
        for(int b=k;b>=1;b--){
            auto &v=levels[b][parent];
            t.h[a+b-1]=id[v.last];parent=v.prev;
        }
        t.eval();
        assert(t.c-s.c==levels[k][i].dc&&t.valid()&&t.c<=B);
        if(t.f>bestLocal.f+1e-11)bestLocal=t;
    }
    if(bestLocal.f>s.f+1e-11){
        ++changes;
        for(int i=a;i<a+k;i++)edits+=s.h[i]!=bestLocal.h[i];
        s=bestLocal;
    }
}

int passes=0;
void diagrams(double until){
    ddDeadline=until;
    if(n<28||best.c==0||best.g<=1e-8)return;
    for(int rep=0;now()<until;rep++){
        for(int k:{28,43,54,32,60,36}){
            if(k>n)continue;
            int m=k<40?256:128;
            int off=rep==0?0:pick(min(n-k+1,k/2));
            for(int a=1+off;a<=n-k+1;a+=k/2){
                if(now()>=until||best.g<=1e-8)return;
                double mu=best.c>.999*B?(passes%3==0?1:passes%3==1?3:8):1;
                sweep(best,a,k,m,mu,(passes%5)*.25);passes++;
            }
        }
    }
}
int main(int argc,char**argv){
    ios::sync_with_stdio(false);cin.tie(nullptr);
    bool stats=false;
    for(int i=1;i<argc;i++){
        if(string(argv[i])=="--ms"&&i+1<argc)limit=atof(argv[++i])/1000;
        else if(string(argv[i])=="--stats")stats=true;
        else if(string(argv[i])=="--seed"&&i+1<argc)seed=stoull(argv[++i]);
    }
    readData();
    double total=limit;
    double span=0;int arcs=0;
    double sx=0,sy=0,sxy=0;
    for(int i=1;i<=n;i++){
        span+=H[i]-L[i];arcs+=out[i].size();
        for(int j=1;j<=n;j++)if(i!=j){
            auto x=e[i][j];
            sx+=x.g;sy+=x.r;sxy+=double(x.g)*x.r;
        }
    }
    bool useDiagram=n>=28&&(span<.09*n*n||arcs>3*n||n*(n-1)*sxy>sx*sy+1e-6);
    if(useDiagram)limit=total*.995;
    solve();
    double before=best.f;
    if(useDiagram&&limit>0)diagrams(total*.997);
    if(stats){
        cerr<<"records "<<spliceCount<<" saved "<<spliceGain<<" time "<<now()<<" rounds "<<rounds<<" climbs "<<climbs<<" repairs "<<repairs<<" wins "<<wins<<" cheapest "<<cheap.c<<" budget "<<B<<" sections "<<passes<<" accepted "<<changes<<" log_gain "<<(best.f-before)<<" widen_events "<<widenG<<'\n';
        for(int p=0;p<4;p++){
            cerr<<"engine_phase "<<(p+1);
            for(int f=0;f<FamilyCount;f++){
                const auto &z=familyStats[p][f];
                cerr<<" "<<familyNames[f]<<"{"<<z.attempts<<","<<z.kickSuccess<<","<<z.accepted<<","<<z.rejected<<","<<z.bestHits<<","<<z.acceptedDelta<<","<<z.bestGain<<"}";
            }
            cerr<<'\n';
        }
    }
    if(!best.c)return 1;
    best.eval();
    if(!best.valid()||best.c>B){
        cheap.eval();
        if(!cheap.valid()||cheap.c>B)return 1;
        best=cheap;
    }
    for(int i=1;i<=n;i++)cout<<best.h[i]<<(i==n?'\n':' ');
    return 0;
}

