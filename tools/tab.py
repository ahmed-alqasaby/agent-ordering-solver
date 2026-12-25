import sys,numpy as np
S=sys.argv[1];cs=sys.argv[2:];W=[1,2,6,10,11,13,14,15,19,23,24];M=[4,17]
def g(c):
    r=[]
    for t in range(1,26):
        x=open(f'res/{S}_{c}_{t:02d}.s').read().split();r.append(np.nan if x[0]=='BAD' else float(x[0]))
    return np.array(r)
b=g(cs[0]);print(cs[0],'%.3f'%b.sum())
w=np.array([t in W for t in range(1,26)])
for c in cs[1:]:
    x=g(c);d=x-b;print(f"{c:14s} {x.sum():.3f} d={d.sum():+.3f} se={d.std(ddof=1)*5:.3f} wide={d[w].sum():+.3f} rest={d[~w].sum():+.3f} W/L={(d>.002).sum()}/{(d<-.002).sum()}  "+' '.join('%+.2f'%v for v in d))
