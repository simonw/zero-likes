from synth import *
stems=np.load('stems.npz')
mixer=stems['mixer']
send=stems['send']
sec=np.arange(N)/sr
def curve(pairs):
    return np.interp(sec,*zip(*pairs))[:,None]
def levels(a):
    return ' '.join('%d'%db(rms(w)) for w in np.array_split(a,12))+' p%2d'%db(np.max(abs(a)))
def add(dst,t,x):
    ix=round(t*sr)
    n=min(len(x),len(dst)-ix)
    if x.ndim==1:x=x[:,None]
    dst[ix:ix+n]+=x[:n]
def time(dur):
    return np.arange(round(dur*sr))/sr
def sine(ph):
    return np.sin(2*np.pi*ph)
def noise(t):
    return rng.standard_normal(len(t))
def fall(t,nu):
    return np.exp(-nu*t)
def gain(t,d=.01):
    return np.minimum(1,(t/d).clip(0,1)) 
low=mixer*0
kick=mixer*0
sweep=mixer*0
for index,r in enumerate([36,34,32,31,36,32,29,31,39,38,36,32,29,31,32,34,39,34,36,32,41,40,29]):
    if index<4:continue
    t0=index*B*2
    f=440*2**((r-69)/12)
    if f>74:f*=.5
    dur=1.24
    if index in [7,15,19]:dur=1.05
    if index==22:dur=2.32
    t=time(dur)
    ph=f*(t-.004*fall(t,32))
    vol=.18 if index<8 else .15 if index<16 else .23
    a=(sine(ph)+.42*sine(2*ph)+.21*sine(3*ph)+.1*sine(4*ph))*vol
    a*=gain(t,.06)*gain(dur-t,.09 if index!=22 else .9)*(.84+.16*sine(t/B-.25))
    add(low,t0,a)
    ks=[0.]
    if index!=22:
        ks+=([.75,1.5] if not index%2 else [1.5]) if index<12 else ([.75,1.5] if index%2==0 else [1])
        if index>=16:ks=[0.,1.]
    for b in ks:
        if index in [7,15,19] and b>=1.5:continue
        t=time(.77)
        amp=(.68 if b==0 else .51)*(.84 if index<16 else 1.)
        ph=48*t+2.6*(1-fall(t,31.0))+.33*(1-fall(t,450))
        beat=(np.tanh(1.7*sine(ph)*fall(t,6.8))+.15*noise(t)*fall(t,160))*amp*gain(t,.0007)
        add(kick,t0+b*B,beat)
    if index in [4,8,12,16,20,22]:
        t=time(2.3)
        ph=32*t+12*(1-fall(t,3.2))
        add(low,t0,(sine(ph)+.3*sine(ph*2))*.25*fall(t,2.5)*gain(t,.008))
        dur=1.18 if index in [4,8,20,22] else 2.1
        t=time(dur)
        for c in range(2):
            a=noise(t)
            whoosh=filt(a,[700,9000],'bandpass')
            whoosh+=2.4*filt(a,[155,1400],'bandpass')
            whoosh=whoosh[:,None]*np.eye(2)[c][None,:]
            w=fall((dur-t),3.8/dur)*gain(dur-t,.05)
            add(sweep,t0-dur,whoosh*w[:,None]*(.10 if index<16 else .14))
    if index in [7,15,19]:
        t=time(.32)
        for c in range(2):
            add(sweep,t0+1.25-.32,.045*filt(noise(t),[2100,13600],'bandpass')[:,None]*np.eye(2)[c][None,:]*gain(t,.32)[:,None])
print('original',levels(mixer))
print('sub',levels(low))
print('beat',levels(kick))
print('sweep',levels(sweep))
# synthesize a stereo concert hall with sparse early reflections and a diffuse tail
verb=mixer*0
for c in range(2):
    t=time(3.8)
    rev=noise(t)*gain(t-.03,.077)*fall(t,2.95)
    rev=filt(filt(rev,3600),220,'highpass')
    rev*=.55/np.sqrt(np.sum(rev**2))
    for j in range(6):
        ix=int((.023+j*.017+rng.uniform(.001,.01))*sr)
        rev[ix]=rng.choice([-1,1])*.15*np.exp(-j*.17)
    src=send[:,c]*.75+send[:,1-c]*.35
    verb[:,c]=signal.fftconvolve(src,rev)[:N]
print('hall',levels(verb))
mixer+=.46*verb+sweep
for t0 in [10,20,25]:
    a=.3 if t0==20 else .15
    mixer*=curve([(0,1),(t0-a-.07,1),(t0-a,.5),(t0-.007,.4),(t0+.003,1)])
# transient sidechain
env=filt(abs(kick),12).clip(0,1)
mixer*=1-.63*env
mixer+=.80*low+.86*kick
mixer*=curve([(0,2.),(2.5,1.95),(4.75,1.59),(5,1.15),(9,1.12),(10,1.),(15,1.05),(20,1.13),(25,1.11),(27.5,1.14),(28.45,1.14),(29.42,.65),(29.975,0)])
mixer=filt(mixer,32,'highpass')
mixer-=.17*filt(mixer,[200,500],'bandpass')
mixer+=.12*filt(mixer,6500,'highpass')
# light midrange dip under narration
mixer-=.09*filt(mixer,[1100,3500],'bandpass')
print('mix',levels(mixer))
comp=np.sqrt(filt(np.mean(mixer**2,axis=1),3.5,order=1).clip(.00001))
comp=signal.fftconvolve(comp,np.ones(2000)/2000,'same')
compress=(.18/np.maximum(.18,comp))**.50
mixer*=compress[:,None]
mixer=np.tanh(mixer*.88)
print('pre',levels(mixer))
mixer*=.81/np.max(abs(mixer))
print('master',levels(mixer))
wavfile.write('../score.wav',sr,np.round(mixer*32767).astype(np.int16))
