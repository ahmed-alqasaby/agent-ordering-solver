"""Judge-like generator: probe-bin S/R model recovered from gen_v2; w from PDF window classes; smithB calibrated to judge scores."""
import json, sys, os, numpy as np
from concurrent.futures import ProcessPoolExecutor
def smith_cost(O,pin,pout,L0,h):
    o=O[h].astype(np.int64);c=np.concatenate([[0],np.cumsum(o)[:-1]])+L0
    return int((pin[h].astype(np.int64)*c).sum()+(pout.astype(np.int64)*O).sum())
def mk(p,rng,N):
    mS,mR,c=p['mS'],p['mR'],p['corr']
    if p['addS']:
        e=12.0;A=1.5*e;z1,z2=rng.standard_normal(N),rng.standard_normal(N)
        S=mS+(A*z1)[:,None]+(A*(.5*z1+np.sqrt(.75)*z2))[None,:]+e*rng.standard_normal((N,N))
        S=np.clip(S,0,100);S+=mS-S.mean();S=np.clip(S,0,100)
    else:
        sm=min(100.,1.7*mS) if mS>20 else 60.
        S=sm*rng.random((N,N))**max(0.,sm/mS-1)
    u=S/100;sig=.15
    if p['addR']:
        a=rng.random(N)*2*sig;b=rng.random(N)*2*sig
        noise=a[:,None]+b[None,:]-2*sig+.3*sig*rng.standard_normal((N,N))
    else: noise=sig*rng.standard_normal((N,N))
    R=c*sig/(u.std()*np.sqrt(1-c*c))*u+noise
    off=~np.eye(N,dtype=bool);r0=mR-R[off].mean()
    for _ in range(4): r0+=mR-np.clip(R+r0,0,1)[off].mean()
    R=np.clip(R+r0,0,1);S=np.round(S,3);R=np.round(R,3)
    np.fill_diagonal(S,0);np.fill_diagonal(R,0);return S,R
def build(p,seed):
    N=p['N'];rng=np.random.default_rng(seed)
    Q=rng.integers(0,100001,N)/1000.;O=rng.integers(1,50001,N);pin=rng.integers(1,10001,N);pout=rng.integers(1,10001,N);L0=int(rng.integers(1,200001))
    S,R=mk(p,rng,N);ratio=np.log((O+1.)/pin)
    sm=smith_cost(O,pin,pout,L0,np.argsort(O/pin,kind='stable'));T=p['smithB'];z=rng.standard_normal(N)
    h=None
    for sg in (1e9,8,4,2,1,.5,.25,.12,.06,.03,.015,0.):
        h=np.argsort(ratio+sg*z,kind='stable');ch=smith_cost(O,pin,pout,L0,h)
        if sm/ch>=T*.999:break
    B=max(ch,int(sm/T));pos=np.empty(N,int);pos[h]=np.arange(N)
    M=min(5000,int(p['mn']*N),N*(N-1)//4);pr=set()
    while len(pr)<M:
        i,j=sorted(rng.integers(0,N,2))
        if i!=j:pr.add((int(h[i]),int(h[j])))
    w=max(1,int(round(p['w']*N)))
    lo=np.maximum(0,pos-rng.integers(0,w+1,N));hi=np.minimum(N-1,pos+rng.integers(0,w+1,N))
    f=lambda X:'\n'.join(' '.join('%.3f'%x for x in r) for r in X)
    return f"{N} {L0} {B}\n"+'\n'.join(f"{Q[i]:.3f} {O[i]} {pin[i]} {pout[i]}" for i in range(N))+'\n'+f(S)+'\n'+f(R)+f"\n{len(pr)}\n"+'\n'.join(f"{a+1} {b+1}" for a,b in pr)+'\n'+'\n'.join(f"{lo[i]+1} {hi[i]+1}" for i in range(N))+'\n'
NB=dict(zip(range(1,26),[350,437,490,350,437,490,150,350,437,490,250,437,490,350,490,250,437,490,350,80,350,437,490,150,490]))
SB=dict(zip(range(1,26),[42.5,57.5,57.5,42.5,42.5,27.5,42.5,57.5,57.5,14,57.5,57.5,42.5,57.5,57.5,57.5,42.5,42.5,27.5,42.5,57.5,57.5,14,42.5,57.5]))
RB=dict(zip(range(1,26),[.275,.275,.275,.275,.275,.425,.275,.06,.275,.275,.275,.425,.275,.275,.425,.275,.425,.275,.275,.275,.06,.275,.275,.425,.275]))
WIDE=[1,2,6,10,11,13,14,15,19,23,24]
WT={3:.15,5:.2,7:.2,8:.1,9:.2,12:.15,16:.2,18:.12,20:.05,21:.08,22:.06,25:.15,4:.4,17:.4}
MN={t:[.3,1,3,.5,2][t%5] for t in range(1,26)}
def one(a):
    t,p,s,d=a;open(f"{d}/t{t:02d}.txt",'w').write(build(p,s*1000+t))
if __name__=='__main__':
    P=json.load(open('prof.json'));d=sys.argv[1];s=int(sys.argv[2]);os.makedirs(d,exist_ok=True)
    ts=[int(x) for x in sys.argv[3:]] or range(1,26)
    with ProcessPoolExecutor(2) as ex:list(ex.map(one,[(t,P[str(t)],s,d) for t in ts]))
