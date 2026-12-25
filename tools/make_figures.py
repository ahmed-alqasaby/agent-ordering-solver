import matplotlib;matplotlib.use('Agg');import matplotlib.pyplot as plt,numpy as np,glob,re,json
from matplotlib.patches import FancyBboxPatch,FancyArrowPatch,Rectangle
D='/home/claude/agent-ordering-solver/docs/'
plt.rcParams.update({'font.family':'DejaVu Sans','font.size':12,'axes.spines.top':False,'axes.spines.right':False})
INK='#1a202c';MUT='#718096';BLUE='#2b6cb0';LB='#bee3f8';GR='#edf2f7';RED='#c53030';GRN='#2f855a';ORG='#c05621'
def title(f,t,s=None):
    f.text(.012,.965,t,fontsize=16,fontweight='bold',color=INK,va='top')
    if s:f.text(.012,.905,s,fontsize=11.5,color=MUT,va='top')
def box(a,x,y,w,h,fc=GR,ec='#4a5568',lw=1.3):a.add_patch(FancyBboxPatch((x,y),w,h,boxstyle='round,pad=0,rounding_size=0.12',fc=fc,ec=ec,lw=lw))
def arr(a,p,q,c='#4a5568',rad=0,lw=1.6):a.add_patch(FancyArrowPatch(p,q,arrowstyle='-|>',mutation_scale=16,color=c,lw=lw,connectionstyle=f'arc3,rad={rad}'))

# 1 problem
f,a=plt.subplots(figsize=(12,6.4),dpi=150);a.axis('off');a.set_xlim(0,12);a.set_ylim(-1.9,4.3)
title(f,'The problem: choose the order agents run in','Each agent reads everything written before it, so agents placed late read more and cost more.')
names=['C','A','E','B','D'];out=[1.0,.5,1.4,.7,.9];x0=.3;w=1.9;gap=.5;ctx=.35
for i,n in enumerate(names):
    x=x0+i*(w+gap)
    a.add_patch(Rectangle((x+.3,1.55),.5,ctx,fc='#cbd5e0',ec='none'));a.text(x+.55,1.55+ctx+.08,'reads',ha='center',fontsize=9,color=MUT)
    a.add_patch(Rectangle((x+1.1,1.55),.5,out[i],fc=BLUE,ec='none',alpha=.8));a.text(x+1.35,1.55+out[i]+.08,'writes',ha='center',fontsize=9,color=MUT)
    box(a,x,.55,w,.85,fc=LB if n=='E' else GR);a.text(x+w/2,.97,f'Agent {n}',ha='center',va='center',fontsize=12.5,fontweight='bold')
    a.text(x+w/2,.3,f'slot {i+1}',ha='center',fontsize=10,color=MUT)
    ctx+=out[i]*.5
    if i<4:arr(a,(x+w+.03,.97),(x+w+gap-.03,.97));a.text(x+w+gap/2,1.12,'gain\nrisk',ha='center',fontsize=8.5,color=GRN,va='bottom')
xa=x0+1*(w+gap)+w/2;xd=x0+4*(w+gap)+w/2
arr(a,(xa,.2),(xd,.2),c=ORG,rad=.12);a.text((xa+xd)/2,-.62,'A must run before D',ha='center',fontsize=9.5,color=ORG)
a.plot([x0+1*(w+gap),x0+3*(w+gap)+w],[2.0+.0,2.0],alpha=0)
R3=[('Allowed slots','each agent has a window\n(e.g. E: slots 2-4)'),('Precedence','some agents must come\nbefore others'),('Budget','total reading cost\nmust stay under a limit')]
for k,(t,d) in enumerate(R3):
    x=x0+k*3.95;box(a,x,-1.85,3.65,1.05,fc='white',ec=ORG,lw=1.1)
    a.text(x+.2,-1.08,t,fontsize=11,fontweight='bold',color=ORG,va='center');a.text(x+.2,-1.5,d,fontsize=9.5,color=INK,va='center')
f.text(.012,.06,'Score rises with gain between neighbours and falls with risk and cost.',fontsize=10.5,color=MUT)
f.savefig(D+'problem.png',bbox_inches='tight');plt.close()

# 2 time budget timeline
f,a=plt.subplots(figsize=(12,4.2),dpi=150);a.set_xlim(0,4.88);a.set_ylim(.2,3.0);a.axis('off')
title(f,'Where the 4.88 seconds go','The search engine (blue) owns almost all of the clock. Times are for a typical 500-agent test.')
S=[(0,.49,'Build','greedy orders,\nexact DP',GR),(.49,1.37,'Engine 1','fast, hot',BLUE),(1.37,1.93,'Re-guide','new link\nprices',GR),(1.93,2.83,'Engine 2','deeper',BLUE),(2.83,3.81,'Engine 3','reheat',BLUE),(3.81,4.78,'Engine 4','cool down',BLUE),(4.78,4.88,'','',GR)]
for s,e,t,d,c in S:
    a.add_patch(Rectangle((s,1.2),e-s,1.0,fc=c,ec='white',lw=2,alpha=.85 if c==BLUE else 1))
    tc='white' if c==BLUE else INK
    if t:a.text((s+e)/2,1.85,t,ha='center',fontsize=11.5,fontweight='bold',color=tc);a.text((s+e)/2,1.45,d,ha='center',fontsize=9,color=tc,va='center')
a.annotate('Final polish (0.1 s)',(4.83,1.2),(4.45,.55),ha='center',fontsize=9.5,color=MUT,arrowprops=dict(arrowstyle='-',color=MUT))
for t in range(5):a.text(t,.95,f'{t} s',ha='center',fontsize=10,color=MUT)
f.savefig(D+'time_budget.png',bbox_inches='tight');plt.close()

# 3 engine loop
f,a=plt.subplots(figsize=(11,6.2),dpi=150);a.axis('off');a.set_xlim(0,11);a.set_ylim(.3,6.1);a.set_aspect('equal')
title(f,'One round of the search engine','Repeated about 200,000-400,000 times per test.')
c=(5.5,3.1);R=2.2;P={'Kick':(c[0],c[1]+R),'Climb':(c[0]+R*1.75,c[1]),'Splice':(c[0],c[1]-R),'Accept?':(c[0]-R*1.75,c[1])}
txt={'Kick':'Break a weak link with a chain\nof 2-7 block exchanges',
     'Climb':'Repair only the links\nthat changed',
     'Splice':'Copy better pieces into\nthe best route found so far',
     'Accept?':'Keep the new route, or\nroll back the changed part'}
for k,(x,y) in P.items():
    box(a,x-1.45,y-.6,2.9,1.2,fc=LB if k=='Kick' else GR)
    a.text(x,y+.25,k,ha='center',fontsize=13,fontweight='bold');a.text(x,y-.22,txt[k],ha='center',va='center',fontsize=9.3,color='#2d3748')
o=list(P.values())
arr(a,(o[0][0]+1.45,o[0][1]-.2),(o[1][0]-.2,o[1][1]+.6),rad=-.3)
arr(a,(o[1][0]-.2,o[1][1]-.6),(o[2][0]+1.45,o[2][1]+.2),rad=-.3)
arr(a,(o[2][0]-1.45,o[2][1]+.2),(o[3][0]+.2,o[3][1]-.6),rad=-.3)
arr(a,(o[3][0]+.2,o[3][1]+.6),(o[0][0]-1.45,o[0][1]-.2),rad=-.3)
a.text(c[0],c[1]+.15,'Worse routes are sometimes\naccepted, so the search\ncan leave a local optimum',ha='center',va='center',fontsize=10,color=MUT)
a.text(c[0],c[1]-.75,'Splice keeps the good parts\neven when a round is rolled back',ha='center',va='center',fontsize=10,color=GRN)
f.savefig(D+'engine_loop.png',bbox_inches='tight');plt.close()

# 4 where the gain comes from (audit)
T=np.array([.02,.03,.05,.07,.1,.15,.2,.3,.5,.75,1,1.37,1.9,2.4,2.83,3.3,3.81,4.3,4.78,4.88]);curves=[]
for fn in sorted(glob.glob('res/tl_*.txt')):
    ev=[(float(l.split()[0]),float(l.split()[1])) for l in open(fn) if l[0]!='A' and float(l.split()[1])>-90]
    if len(ev)<5:continue
    f0,f1=ev[0][1],ev[-1][1]
    if f1-f0<1e-9:continue
    curves.append([ (next((b for t,b in reversed(ev) if t<=x),f0)-f0)/(f1-f0)*100 for x in T])
m=np.mean(curves,0)
f,a=plt.subplots(figsize=(11,5.4),dpi=150)
for s,e,c in [(.49,1.37,BLUE),(1.93,2.83,BLUE),(2.83,3.81,BLUE),(3.81,4.78,BLUE)]:a.axvspan(s,e,color=c,alpha=.07)
a.plot(T,m,color=BLUE,lw=2.8);a.set_xscale('log');a.set_xlim(.02,4.9);a.set_ylim(0,103)
a.set_xticks([.02,.05,.1,.2,.5,1,2,4.88],['0.02','0.05','0.1','0.2','0.5','1','2','4.88']);a.set_xlabel('Seconds (log scale)');a.set_ylabel('% of final score gain reached')
for x,lab in[(.1,None),(1.37,None)]:
    y=np.interp(np.log(x),np.log(T),m);a.plot(x,y,'o',color=INK);a.annotate(f'{y:.0f}% at {x} s',(x,y),(8,-22),textcoords='offset points',fontsize=11)
a.text(3.3,60,'Engine phases 2-4:\n70% of the time,\nabout 1% of the gain\n(still ~4 points)',ha='center',fontsize=10.5,color=BLUE)
a.grid(axis='y',color='#e2e8f0');a.set_axisbelow(True)
title(f,'Most of the score is found in the first tenth of a second','Average over 24 local test instances; shaded bands are the four engine phases.')
f.tight_layout(rect=(0,0,1,.86));f.savefig(D+'gain_over_time.png');plt.close()

# 5 per-test judge scores
J=[48.0266211961,43.8444258668,34.6969214034,32.9689555219,30.0434856267,38.7030720537,32.1149524413,39.8486640396,29.3704305364,37.314635074,46.9520476849,27.5504448297,25.4387211677,46.9309865464,44.5592460135,36.0417643954,33.4319422903,30.1553559676,40.4523143145,29.2808911263,41.2111274661,29.8308478552,36.3864376171,47.8741017224,27.8252326669]
W=[1,2,6,10,11,13,14,15,19,23,24];M=[4,17]
col=[BLUE if t in W else ORG if t in M else '#38a169' for t in range(1,26)]
f,a=plt.subplots(figsize=(12,5),dpi=150);a.bar(range(1,26),J,color=col,width=.72)
for t,v in enumerate(J,1):a.text(t,v+.5,f'{v:.1f}',ha='center',fontsize=8.5,color='#4a5568')
a.set_xticks(range(1,26));a.set_xlabel('Official test');a.set_ylabel('Points (max 100 each)');a.set_ylim(0,55)
from matplotlib.patches import Patch
a.legend(handles=[Patch(color=BLUE,label=f'Wide windows (11): {sum(J[t-1] for t in W):.1f}'),Patch(color=ORG,label=f'Medium (2): {sum(J[t-1] for t in M):.1f}'),Patch(color='#38a169',label=f'Tight windows (12): {sum(J)-sum(J[t-1] for t in W+M):.1f}')],frameon=False,loc='upper right',ncol=3,fontsize=10)
title(f,'Official judge result: 910.85 over 25 tests','Test #20 is solved exactly in 31 ms; all others use the full search.')
f.tight_layout(rect=(0,0,1,.87));f.savefig(D+'judge_results.png');plt.close()

# 6 experiments
def g(S,c):
    out=[]
    for t in range(1,26):
        x=open(f'res/{S}_{c}_{t:02d}.s').read().split();out.append(float(x[0]))
    return np.array(out)
E=[('Guided link kick + memory of tried links','memgl_0_1',('s1','s2')),('Memory of tried links only','mem3_0_1',('s1','s2')),('Budget-aware splice + 4-cut kick','v4_0_1',('s1',)),
   ('Group splice (light)','abl_0_1',('s1','s2')),('Group splice (full)','abs_0_1',('s1','s2')),('45% guided link kicks','r0_1_1',('s1',)),('Branching chain','br3_0_1',('s1',)),
   ('Protected repair after kicks','rp_1_1',('s1',)),('Choose weakest spots first','r0_4_1',('s1',)),('75% guided link kicks','r0_2_1',('s1',)),
   ('Scenario router, shuffled labels','r0_5_1',('s1',)),('Scenario router','r0_3_1',('s1',))]
rows=[]
for name,c,ss in E:
    d=np.concatenate([g(S,c)-(g(S,'base0_0_1')+g(S,'base0_0_2'))/2 for S in ss])
    rows.append((name,d.mean()*25,d.std(ddof=1)/np.sqrt(len(d))*25,len(ss)))
json.dump(rows,open('exp_rows.json','w'))
rows=sorted(rows,key=lambda r:r[1])
f,a=plt.subplots(figsize=(11,6.4),dpi=150)
y=np.arange(len(rows));v=[r[1] for r in rows];e=[r[2] for r in rows]
a.barh(y,v,xerr=e,color=[GRN if x>0 else '#a0aec0' for x in v],height=.62,error_kw=dict(ecolor='#4a5568',lw=1,capsize=3))
a.set_yticks(y,[r[0] for r in rows],fontsize=10.5);a.axvline(0,color=INK,lw=1)
for i,x in enumerate(v):a.text((x+e[i]+.05) if x>=0 else (x-e[i]-.05),i,f'{x:+.2f}',va='center',ha='left' if x>=0 else 'right',fontsize=9.5,color=INK)
a.set_xlabel('Change in points over 25 tests vs the 910.85 solver (bars: ± 1 standard error)');a.set_xlim(-1.9,.7)
title(f,'Most new ideas tied or lost','Paired local runs on 25 judge-calibrated instances (one or two suites). Seed-to-seed noise is about ±0.2.')
f.tight_layout(rect=(0,0,1,.87));f.savefig(D+'experiments.png');plt.close()
print('done')
