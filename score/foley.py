import numpy as np
from scipy import signal, ndimage
from scipy.io import wavfile
r=np.random.default_rng(126)
s=48000
dry=np.zeros((30*s,2));verb=np.zeros_like(dry)
def tsec(d):return np.arange(round(d*s))/s
def noise(t):return r.normal(0,1,len(t))
def bp(x,f,ord=2):
    return signal.sosfilt(signal.butter(ord,f,btype='bandpass',fs=s,output='sos'),x,axis=0)
def pn(t,lo,hi):return norm(bp(noise(t),[lo,hi]))
def norm(x):return x/(np.std(x)+1e-12)
def sin(ph):return np.sin(2*np.pi*ph)
def pitch(t,f):return sin(np.cumsum(np.broadcast_to(f,t.shape))/s)
def line(t,*points):
    return np.interp(t/t[-1],points[::2],points[1::2])
def ar(t,a=.01,d=.03):
    return np.minimum(1,t/a)*np.minimum(1,(t[-1]-t)/d)
def put(at,x,v=.3,p=0,w=.15):
    # Calibrate each event to its loudest 30ms.
    lens=len(x)
    tm=np.pad(x,(0,(-lens)%1440)).reshape(-1,1440)
    z=np.sqrt(np.max(np.mean(tm**2,axis=1)))
    p=np.asarray(p)
    y=(x*v*.55/z)[:,None]*np.column_stack([np.sqrt(1-p),np.sqrt(1+p)])
    ix=round(at*s)
    y=y[:min(len(dry)-ix,lens)]
    dry[ix:ix+len(y)]+=y
    verb[ix:ix+len(y)]+=y*w
def ding(at,f,vol=.2,d=.6,p=0,metal=False):
    t=tsec(d);x=0
    for q,g,dec in ([(1,1,3.2),(1.005,.35,4.),(1.51,.33,6),(2.33,.38,8),(3.94,.11,10)] if metal else [(1,1,4),(2.003,.23,6),(3.02,.18,9)]):
        if f*q<15000:x+=sin(t*f*q)*g*np.exp(-dec*t/d)
    x+=pn(t,2400,7300)*.28*np.exp(-t*900)
    put(at,x*ar(t,.001,.014),vol,p,.43)
def sparkle(at,base=1046,v=.15,speed=.05):
    for i,n in enumerate([0,7,12,16,19,24,19]):
        ding(at+i*speed,base*2**(n/12),v*(1-i*.083),.42+i*.037,r.uniform(-.5,.5))
def cat(at,d,v,cry):
    t=tsec(d);u=t/d
    f=(line(t,0,420,.07,585,.18,830,.31,940,.47,825,.60,894,.82,640,.93,512,1,460) if cry else line(t,0,470,.1,570,.19,740,.34,846,.49,820,.74,674,.90,498,1,448))
    f*=1+.021*sin(t*8.6)+.006*sin(t*21.4)+.007*pn(t,4,74)
    ph=np.cumsum(f)/s
    form1=line(t,0,460,.14,730,.32,1060,.55,1140,.87,690,1,462)
    form2=line(t,0,3250,.15,3020,.28,2520,.51,2100,.81,1290,1,1060)
    body=0
    for k in range(1,12):
        freq=f*k
        amp=(.2/k+1.03*np.exp(-.5*((freq-form1)/379)**2)+.72*np.exp(-.5*((freq-form2)/449)**2)+.32*np.exp(-.5*((freq-3670)/553)**2)+.16*np.exp(-.5*((freq-5300)/520)**2))/k**.33
        body+=sin(ph*k+0.16*k)*amp
    body+=.09*pn(t,2500,6700)*(.28+.64*sin(ph))+.045*pn(t,300,4700)
    if cry:body+=.12*sin(ph*.5)
    amp=line(t,0,0,.05,.34,.15,.69,.27,1,.54,.87,.67,.74,.82,.5,.94,.17,1,0)
    put(at,np.tanh(body*1.3)*amp*(1+.06*sin(t*10.4)),v,.05,.27)
def drop(at,d,f,v,p=0):
    t=tsec(d)
    freq=f*(.65+1.45*(1-np.exp(-t*4/d)))
    ph=np.cumsum(freq)/s
    x=(sin(ph)+.33*sin(2.2*ph)+.09*pn(t,860,3100))*np.exp(-t*6/d)
    put(at,x*ar(t,.002,.005),v,p,.18)
def spray(at,d,v,burst=False):
    t=tsec(d)
    for p in [-.59,.59]:
        x=pn(t,125,1200)*.75+pn(t,850,4200)*.6+pn(t,3300,13000)*.41
        amp=1+.13*pn(t,5,37)+.13*pn(t,39,88)
        shape=(line(t,0,0,.025,1,.17,.86,.48,.56,.71,.25,1,0) if burst else line(t,0,0,.08,.63,.31,.97,.46,.66,.78,.8,1,0))
        put(at,x*shape*amp,v*.61,p,.12)
    for j in range(int(67*d)):
        tm=r.uniform(0,1)
        drop(at+tm*d,r.uniform(.02,.086),10**r.uniform(2.28,3.31),r.uniform(.08,.35)*v*(1-.65*tm),r.uniform(-.84,.84))
def woosh(at,d,v,dir=1):
    t=tsec(d);u=t/d
    amp=np.exp(-np.abs((u-.51)/.186)**1.5)
    x=pn(t,60,390)+pn(t,390,2200)*(.87-u*.6)+pn(t,2400,8400)*(.14+.35*u)+pitch(t,512-414*u)*.44
    put(at,x*amp*ar(t,.008,.04),v,(u*1.65-.825)*dir,.36)
def knock(at,f,v=.29,d=.14,p=0):
    t=tsec(d)
    h=f*(1+2.8*np.exp(-t*80))
    put(at,ar(t,.0004,.015)*(pitch(t,h)+.38*pitch(t,2.7*h)+.84*pn(t,720,5600)*np.exp(-t*190))*np.exp(-t*6/d),v,p,.19)
def tweet(at,d,f,v,p=0,dolphin=False):
    t=tsec(d);u=t/d
    if dolphin:
        fq=f*line(t,0,.75,.1,.81,.23,1.29,.43,1.4,.57,1.17,.80,.78,.94,.69,1,.72)*(1+.07*sin(29*t)+.025*sin(61*t))
        env=line(t,0,0,.07,.38,.21,1,.6,.78,.85,.7,1,0)*(1+.21*sin(28*t))
    else:
        fq=f*line(t,0,.78,.32,1.23,.85,.73,1,.83)*(1+.024*sin(t*43))
        env=ar(t,.018,.045)
    ph=np.cumsum(fq)/s
    body=sin(ph)+.21*sin(2*ph)+.13*sin(3*ph)+.07*pn(t,2740,8400)
    if dolphin:body+=.21*sin(ph/2)+.1*sin(ph*3.5)
    put(at,body*env,v,p,.29)
# 0.0 forgotten kitten
sparkle(.003,784,.158,.043)
cat(.245,.755,.245,False)
t=tsec(.38)
put(1.105,pitch(t,line(t,0,526,.17,424,.36,422,.48,281,.90,233,1,210))*ar(t,.002,.07)*line(t,0,1,.26,.56,.33,0,.39,.94,.55,.76,1,.11),.185,.06,.13)
knock(1.1,465,.14,.105)
cat(3.255,1.27,.34,True)
spray(3.57,1.53,.20)
spray(4.89,2.98,.265,True)
woosh(4.689,.59,.33)
# rolling thunder
for j in range(3):
    t=tsec(2.36-j*.4)
    x=pn(t,28,110)*1.8+pn(t,116,443)*.73+.31*pn(t,500,900)*np.exp(-t*6)
    x=np.tanh(x*.57)*(1+.39*pn(t,2,14))*np.exp(-t*1.29)
    x+=pn(t,460,7800)*1.03*np.exp(-t*22)
    put(6.055+j*.247,x*ar(t,.002,.45),.352*(.65**j),[-.16,.43,-.6][j],.72)
# banana turbine
t=tsec(2.62);u=t/t[-1]
q=(t-1.122)
rate=1-.39*q/np.sqrt(q*q+.061)
whine=pitch(t,1178*rate)+.37*pitch(t,1997*rate)+.6*pitch(t,408*rate)
x=.42*whine+pn(t,65,520)*1.12+pn(t,530,1880)*.79+pn(t,2150,8400)*.42
put(7.105,x*ar(t,.27,.44)*(.18/np.sqrt(q**2+.05))**.97,.343,.82*np.tanh(q*2.42),.27)
# heaven opens
woosh(9.67,.68,.242,-1)
for i,k in enumerate([311,466,622,783,932,1245,1865]):
    ding(10.011+i*.045,k,.19/(1+.1*i),1.69,p=(-1)**i*.42,metal=False)
sparkle(10.295,932,.111,.062)
for j in range(11):
    p=r.uniform(-.72,.72);f=r.uniform(1790,3480)
    tweet(11.598+.114*j,r.uniform(.095,.19),f,r.uniform(.068,.134),p)
    if j%3==0: tweet(11.81+.114*j,.111,f*.91,.076,p)
woosh(13.343,.489,.26)
# Bicycle bell, water sprint
for tt,fr in [(14.342,1832),(14.473,1514),(14.722,1832),(14.831,1514)]:
    knock(tt,711,.073,.06)
    ding(tt,fr,.175,.82,.14,True)
spray(15.125,1.19,.192)
for j in range(15):
    a=15.143+.098*j-.00195*j*j
    knock(a,790,.091,.048,r.uniform(-.24,.24))
sparkle(16.319,1046,.14,.043)
# Like received
drop(18.309,.188,430,.32)
ding(18.35,1318.51,.299,.42)
ding(18.478,1975.53,.268,.57)
ding(18.547,2637,.139,.53)
drop(18.527,.177,905,.117)
# time jump harp gliss
for i,n in enumerate([0,3,7,10,12,15,19,22,24,27,31,34,36,39,43,46]):
    ding(19.95+i*.045,155.56*2**(n/12),.141/(1+.036*i),.89,-.49+i*.061)
sparkle(20.579,932,.107,.042)
# cash drawer
for ix in range(9):
    knock(21.335+.021*ix,r.uniform(120,525),.118,.08)
knock(21.394,103,.28,.17)
ding(21.49,1496,.24,.81,.065,True)
ding(21.52,1797,.17,.83,.05,True)
for j in range(19):
    ding(21.592+r.uniform(0,.57),r.uniform(2942,5730),r.uniform(.028,.079),r.uniform(.037,.109),r.uniform(-.5,.5),True)
knock(22.071,138,.14,.127)
# blorp
drop(23.124,.171,251,.173)
drop(23.232,.307,341,.307)
drop(23.43,.21,748,.166)
drop(23.623,.11,1210,.096)
woosh(24.892,.648,.293,-1)
# bottomless bass punctuation
t=tsec(1.42)
fo=43+64*np.exp(-t*13)+142*np.exp(-t*91)
ph=np.cumsum(fo)/s
x=sin(ph)+.77*sin(2*ph)+.54*sin(3*ph)+.37*sin(4*ph)+.15*sin(6*ph)
x+=pn(t,71,197)*.69+pn(t,305,1180)*.71*np.exp(-t*8)+pn(t,1010,11070)*np.exp(-t*60)
put(26.328,np.tanh(x*.89)*np.exp(-t*2.9)*ar(t,.001,.085),.79,0,.81)
# doleful dolphin
for at,d,f,v in [(27.101,.39,1528,.18),(27.51,.247,1360,.192),(27.84,.504,1036,.17),(29.27,.198,1720,.17),(29.462,.339,1180,.223)]:
    tweet(at,d,f,v,.02,True)
    for j in range(3):
        knock(at-.046+j*.014,1588,.032,.026)
# Spatial cues and tame peaks
t=tsec(2)
for c in range(2):
    h=pn(t,165,6100)*np.exp(-t*5.2)*np.clip((t-.019)/.04,0,1)
    h*=.54/np.linalg.norm(h)
    h[round(.029*s)]=.24;h[round(.043*s)]=-.16
    dry[:,c]+=signal.fftconvolve(h,verb[:,c]*.72+verb[:,1-c]*.28)[:len(dry)]
dry*=ar(tsec(30),.001,.109)[:,None]
dry=bp(dry,[28,16600])
def stats(y):
    print('peak',round(20*np.log10(abs(y).max()),2),'rms',round(20*np.log10(np.mean(y**2)**.5),2))
    print('sec',' '.join(str(round(20*np.log10(np.mean(a**2)**.5+1e-12))) for a in np.array_split(y,30)))
stats(dry)
out=.795*np.tanh(dry*.947)
stats(out)
wavfile.write('../foley.wav',s,np.round(out*32767).astype(np.int16))
