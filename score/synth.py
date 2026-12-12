import os
os.environ['OMP_NUM_THREADS']='1'
os.environ['OPENBLAS_NUM_THREADS']='1'
import ctypes as ct, numpy as np
from scipy import signal
from scipy.io import wavfile
sr=48000
N=30*sr
B=.625
rng=np.random.default_rng(57)
P=ct.c_void_p
I=ct.c_int
D=ct.c_double
S=ct.c_char_p
lib=ct.CDLL('libfluidsynth.so.3')
def fn(name,ret,*argtypes):
    f=getattr(lib,name)
    f.restype=ret
    f.argtypes=list(argtypes)
    return f
setg=fn('new_fluid_settings',P)()
seti=fn('fluid_settings_setint',I,P,S,I)
setf=fn('fluid_settings_setnum',I,P,S,D)
seti(setg,b'synth.reverb.active',0)
seti(setg,b'synth.chorus.active',0)
seti(setg,b'synth.polyphony',128)
setf(setg,b'synth.sample-rate',sr)
setf(setg,b'synth.gain',.6)
inst=fn('new_fluid_synth',P,P)(setg)
sf=fn('fluid_synth_sfload',I,P,S,I)(inst,b'/usr/share/sounds/sf2/TimGM6mb.sf2',1)
on=fn('fluid_synth_noteon',I,P,I,I,I)
off=fn('fluid_synth_noteoff',I,P,I,I)
sel=fn('fluid_synth_program_select',I,P,I,I,I,I)
cc=fn('fluid_synth_cc',I,P,I,I,I)
pben=fn('fluid_synth_pitch_bend',I,P,I,I)
write=fn('fluid_synth_write_float',I,P,I,P,I,I,P,I,I)
reset=fn('fluid_synth_system_reset',I,P)
kill=fn('fluid_synth_all_sounds_off',I,P,I)
def render(programs,items):
    reset(inst)
    for i,(prg,pan,ct) in enumerate(programs):
        sel(inst,i,sf,128 if prg==128 else 0,prg%128)
        cc(inst,i,10,pan)
        cc(inst,i,7,105)
        pben(inst,i,8192+int(8192*ct/200))
    notes=[]
    for t,d,n,v,c in items:
        if t>=48:continue
        v=int(np.clip(v,1,127))
        notes.append((max(0,round(t*B*sr)),v,c,n))
        notes.append((max(0,round((t+d)*B*sr)),0,c,n))
    p=0
    out=np.zeros((N,2),dtype=np.float32)
    for ts,v,c,n in sorted(notes)+[(N,0,0,0)]:
        ts=min(ts,N)
        if ts>p:
            ptr=out.ctypes.data
            assert write(inst,ts-p,ptr,2*p,2,ptr,2*p+1,2)==0
            p=ts
        if ts>=N:break
        if v:
            on(inst,c,n,v)
        else:off(inst,c,n)
    kill(inst,-1)
    return out.astype('float64')
def filt(a,freq,mode='lowpass',order=2):
    coeff=signal.butter(order,freq,btype=mode,fs=sr,output='sos')
    return signal.sosfilt(coeff,a,axis=0)
def rms(a):
    return np.sqrt(np.mean(a**2)+1e-15)
def db(a):
    return 20*np.log10(a+1e-12)
def ref(a,level,percentile=92):
    peaks=np.sqrt(np.mean(a.reshape(120,-1)**2,axis=-1)+1e-20)
    return a*10**(level/20)/np.percentile(peaks[peaks>np.max(peaks)/60],percentile)
def levels(a):
    return ' '.join('%d'%db(rms(w)) for w in np.array_split(a,12))+' p%2d'%db(np.max(abs(a)))
