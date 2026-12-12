import ctypes as c, os, sys, subprocess
from scipy.io.wavfile import read, write
import numpy as np
p=c.c_void_p
s=c.c_char_p
f=c.c_float
i=c.c_int
lib=c.CDLL("libflite.so.1",mode=c.RTLD_GLOBAL)
us=c.CDLL("libflite_usenglish.so.1",mode=c.RTLD_GLOBAL)
lex=c.CDLL("libflite_cmulex.so.1",mode=c.RTLD_GLOBAL)
lib.flite_init()
def fun(name, args, res, lib=lib):
 a=getattr(lib,name)
 a.restype=res
 a.argtypes=args
 return a
synth=fun("flite_synth_text",[s,p],p)
rel=fun("utt_relation",[p,s],p)
head=fun("relation_head",[p],p)
nxt=fun("item_next",[p],p)
feat=fun("ffeature_string",[p,s],s)
getfloat=fun("ffeature_float",[p,s],f)
wave=fun("utt_wave",[p],p)
save=fun("cst_wave_save_riff",[p,s],i)
delete=fun("delete_utterance",[p],None)
def voice(name):
 l=c.CDLL("libflite_cmu_us_"+name+".so.1")
 return fun('register_cmu_us_'+name,[s],p,l)(None)
def speak(voice, text,path):
 u=synth(text.encode(),voice)
 k=head(rel(u,b'Segment'))
 words=[]
 last=0
 while k:
  word=feat(k,b'R:SylStructure.parent.parent.name').decode()
  seg=feat(k,b'name').decode()
  end=getfloat(k,b'end')
  if words and words[-1][0]==word:
   words[-1][2]=end
   words[-1][3]+=' '+seg
  else: words.append([word,last,end,seg])
  k=nxt(k)
  last=end
 save(wave(u),path.encode())
 delete(u)
 return words
lines=[
 (.08,3.02,'This kitten got zero likes on his birthday.'),
 (3.24,4.96,'He cried so hard,'),
 (5,7.33,'his tears flooded Dubai.'),
 (7.48,9.94,'The rich escaped on private bananas.'),
 (10.05,13.40,'But one single father of forty seven,'),
 (13.5,16.2,'pedaled six thousand miles through the tears,'),
 (16.35,17.96,'just to give him'),
 (18.26,19.66,'one like.'),
 (20.04,21.28,'Twenty years later,'),
 (21.34,22.97,'that kitten became'),
 (23.03,24.91,'the C E O of water.'),
 (25.03,26.43,'Now every time you scroll,'),
 (26.47,27.88,'he fires a dolphin.'),
 (28.01,29.93,'Type amen to save Gary.')]
if __name__=='__main__':
 for name in ('rms','slt'):
  v=voice(name)
  for j,(a,b,txt) in enumerate(lines):
   words=speak(v,txt,f'vo/{name}{j}.wav')
   print(name,j,b-a, round(words[-2][2]-words[1][1],3), ' '.join(f'{w[0]}{w[1]:.2f}' for w in words), " ".join(w[3] for w in words))
