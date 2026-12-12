from speech import *
from scipy import signal, ndimage
import json
sr=48000
N=sr*30
T=np.arange(N)/sr
def get(name):
 fs,y=read(name+'.wav');return y/32768.
def filt(y,f,t='highpass',order=2):
 return signal.sosfilt(signal.butter(order,f,btype=t,fs=sr,output='sos'),y,axis=0)
def env(y,n=.08):
 return np.sqrt(np.maximum(0,ndimage.uniform_filter1d(y*y,size=int(n*sr),axis=0)))
def put(y,path):
 print(path,'rms',20*np.log10(np.mean(y**2)**.5),'peak',np.max(abs(y)))
 write(path+'.wav',sr,np.int16(32767*np.clip(y,-1,1)))
v=voice("rms")
lines[4]=(10.02,13.41,"But this pelican, a single dad of forty seven,")
lines[10]=(23.00,24.84,"the C. E. O. of water.")
lines[11]=(25.00,26.31,"Every time you scroll,")
lines[1]=(3.29,4.80,"He cried so hard,")
lines[2]=(5.03,7.02,"his tears flooded Dubai.")
lines[6]=(16.43,17.76,"just to give him")
lines[7]=(18.22,19.15,"one like.")
audio=np.zeros(N)
echo=np.zeros((N,2))
times=[]
for j,(a,b,txt) in enumerate(lines):
 words=speak(v,txt,f'vo/rms{j}.wav')
 st=words[1][1];en=words[-2][2]
 pitch=[1.046,1.035,1.02,1.04,1.047,1.06,1.015,.957,1.05,1.025,.975,1.065,1.012,1.071][j]
 tempo=max((en-st)/(b-a)/pitch,.865)
 ratio=pitch*tempo
 wav=subprocess.check_output(['ffmpeg','-loglevel','error','-i',f'vo/rms{j}.wav','-af',f'asetrate={int(pitch*16000)},aresample=48000,atempo={tempo:.5f}','-f','f32le','-'])
 y=np.frombuffer(wav,dtype=np.float32).astype(float)
 y=filt(y,84)
 y+=.65*filt(y,2300)+.25*filt(y,[1100,2200],'bandpass')
 y/=(np.mean(y*y)**.5+.0001)
 y*=np.clip(1/(.29+env(y,.06)),.26,2.5)**.67
 y=np.tanh(.45*y)
 y*=.148/(np.mean(y*y)**.5)
 pos=int((a-st/ratio)*sr)
 r=min(N,pos+len(y))
 l=max(0,pos)
 audio[l:r]+=y[l-pos:r-pos]
 if j in (0,2,3,4,7,10,12,13):
  for k in range(1,4):
   for c in (0,1):
    x=pos+int(sr*k*(.144+c*.029))
    length=min(len(y),N-x)
    echo[x:x+length,c]+=y[:length]*(.20 if j in (7,10) else .10)*.48**(k-1)*np.clip(np.arange(length)/sr-(en-st)/ratio+.63,0,.24)/.24
 print(j, ' '.join(f'{w[0]} {a+(w[1]-st)/ratio:.2f}' for w in words if w[0]!='0'), 'end',round(a+(en-st)/ratio,2))
 times.append([(w[0],a+(w[1]-st)/ratio) for w in words if w[0]!='0'])
json.dump(times,open("vo/timing.json","w"))
# a bit of live room
rng=np.random.default_rng(167)
for c in (0,1):
 ir=rng.normal(size=int(sr*.37))
 ir[:1200]=0
 ir=filt(ir*np.exp(-np.arange(len(ir))/(sr*.067)),[300,4500],'bandpass')
 echo[:,c]+=.065*signal.fftconvolve(audio,ir/np.linalg.norm(ir))[:N]
voicebus=.98*audio[:,None]+echo
put(voicebus,'vo/voice')
duck=ndimage.uniform_filter1d(np.clip(env(audio,.18)*11,0,1),size=6800)[:,None]
score=get("score")
fx=get("foley")
music=(.53-.21*duck)*score
# a quick drop-out on the firing
music*=np.interp(T,[0,3.6,5,9,10,12,17.85,18.1,18.36,19.98,20.12,22.8,24.6,25.8,26.32,26.44,27.4,27.54,28.1,30],[1.4,1.22,1.,1.,1.2,1.,1.,.65,1.,1.1,1.14,.94,1.,1.,.82,.12,.26,1.,.82,.93])[:,None]
fx*=.78-.29*duck
fx*=np.interp(T,[0,3,3.3,4.1,4.8,8,11.4,11.8,12.9,13,19.2,20.2,23,25,26.3,26.65,27,30],[.9,.9,.95,.8,.65,.89,.95,.7,.7,.96,1.,.89,.91,.94,1.18,1.13,.99,1.])[:,None]
mix=voicebus+music+fx
peak=ndimage.maximum_filter1d(np.max(abs(mix),axis=1),size=1700)
lim=ndimage.uniform_filter1d(np.minimum(1,.84/np.maximum(peak,.01)),size=1000)
mix*=lim[:,None]
mix*=np.clip((30.-T)*20,0,1)[:,None]
put(mix,'mix')
