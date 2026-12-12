from synth import *
# Notes are bass, low octave, tenor, alto, high harmonies.
H=[
 [36,48,55,60,63,67,74], # Cm9
 [34,46,53,58,62,65,72], # Bb
 [32,44,51,56,60,63,70], # Abmaj9
 [31,43,50,55,59,62,67], # G
 [36,48,55,60,63,67,74], # storm
 [32,44,51,56,60,63,68],
 [29,41,48,53,56,60,65],
 [31,43,50,55,59,62,65],
 [39,46,51,55,58,63,70], # hero Eb
 [38,46,53,58,62,65,70],
 [36,48,55,60,63,67,72],
 [32,44,51,56,60,63,68],
 [29,41,48,53,56,60,65], # rescue
 [31,43,51,55,58,63,67],
 [32,44,51,56,60,63,68],
 [34,46,53,58,62,65,70],
 [39,46,51,55,58,63,70], # triumph
 [34,46,53,58,62,65,70],
 [36,48,55,60,63,67,72],
 [32,44,51,56,60,63,68],
 [41,48,53,57,60,65,72], # modulation
 [40,48,55,60,64,67,72],
 [29,41,48,53,57,60,65],
 [29,41,48,53,57,60,65],
]
# beat, length, key
M=[
(0,.7,79),(.75,.2,77),(1,.86,75),(2,1.,74),(3,.56,70),(3.66,.3,72),
(4,.65,75),(4.75,.2,74),(5,.83,72),(6,1.77,71),
(8,.67,67),(8.75,.2,65),(9,.85,63),(10,1.24,60),(11.33,.51,63),
(12,.74,65),(12.75,.21,67),(13,.8,68),(14,.66,67),(14.75,.22,68),(15,.62,71),
(16,.72,79),(16.75,.22,77),(17,1.,75),(18,.89,74),(19,.67,70),(19.67,.3,72),
(20,.72,75),(20.75,.21,74),(21,.92,72),(22,1.39,70),(23.5,.44,72),
(24,.72,77),(24.75,.21,75),(25,.85,72),(26,.91,70),(27,.5,75),(27.5,.4,77),
(28,.9,79),(29,.85,80),(30,.72,82),(30.75,.21,84),(31,.51,86),
(32,.72,91),(32.75,.22,89),(33,.95,87),(34,.98,86),(35,.65,82),(35.67,.3,84),
(36,.72,87),(36.75,.21,86),(37,.92,84),(38,1.4,82),(39.5,.45,84),
(40,.72,93),(40.75,.22,91),(41,.99,89),(42,.93,88),(43,.43,84),(43.5,.44,88),
(44,3.54,89)
]
mixer=np.zeros((N,2))
send=mixer.copy()
sec=np.arange(N)/sr
def curve(pairs):
    return np.interp(sec,*zip(*pairs))[:,None]
def layer(name,progs,notes,dbv,hp,lp,wet,mult=1):
    t=render(progs,notes)
    t=filt(filt(t,hp,'highpass'),lp)
    t=ref(t,dbv)*mult
    print('%-12s'%name,levels(t),flush=True)
    mixer[:]+=t
    send[:]+=t*wet
def human(n,amt=.007):
    return rng.normal(0,amt)
pno=[]
cel=[]
for t,d,k in M:
    vel=105+human(0,4)
    pno.append((t,d*1.12,k,vel,0))
    if t<8 or t>=16:
        if t>=32:pno.append((t+.01,d*1.12,k-12,vel-7,0))
        if t==0 or (t<32 and d>.65) or t>=32:
            cel.append((t+.01,d+.3,k+12*(t<32),82+human(0,5),0))
for i,h in enumerate(H):
    if i==23:break
    t=i*2
    pno.append((t,2,h[0],76,1))
    arp=[1,2,4,5] if i%2==0 else [1,2,4,3]
    if i<8 or i>=16:
        for j,k in enumerate(arp):
            pno.append((t+.5*j+.02+human(0),2.05-.5*j,h[k],75-j*3+human(0,5),1))
    else:
        for j,k in enumerate([2,4,5]):pno.append((t+j*.02+.02,1.93,h[k],73+human(0,5),1))
for j,k in enumerate([65,69,72,77,81,84,89,93]):
    cel.append((44+j*.17,2,k,97-j*2,0))
    pno.append((44+j*.17,2,k,89-j*2,0))
layer('piano',[(0,71,1),(0,50,-2)],pno,-19,70,8500,.56,curve([(0,1.2),(4.9,1.2),(5,.72),(9.95,.76),(10,.9),(19,.85),(20,.86),(27.4,.85),(27.55,1.05)]))
layer('sparkle',[(10,77,0)],cel,-30.5,350,10000,.78)
# Strings bloom under opening motif and rise into chorus.
pad=[];choir=[];horn=[];vln=[];cello=[];ost=[]
for i,h in enumerate(H):
    if i==23:break
    t=i*2
    length=1.98 if i!=22 else 3.
    if i in [7,15,19]: length=1.6
    for j,k in enumerate(h[1:6]):
        pad.append((t+human(0,.015),length,k,85+human(0,4),j%2))
        if i>=8 or i in [4,5]:
            choir.append((t+human(0,.022),length,k,99+human(0,5),j%2))
            if i>=16 and j>2: choir.append((t,length,k+12,91,1-j%2))
        if i>=8 and j<4:
            horn.append((t+human(0),length*.92,k,93+human(0,5),0 if j>1 else 1))
    cello.append((t,length,h[0]+12,93,0))
    cello.append((t,length,h[0],99,1))
    if 4<=i<=21:
        arp= [1,2,1,3,1,2,3,2] if i<8 else [2,3,4,5,3,4,5,4] if i%2==0 else [2,4,5,4,2,4,3,4]
        for j,k in enumerate(arp):
            if j>=6 and i in [7,15,19]: continue
            vel=[107,77,85,95,80,84,95,73][j]+human(0,6)
            ost.append((t+j*.25+human(0),.15,h[k],vel,0))
            if j%2==0:ost.append((t+j*.25+human(0),.22,h[1],vel,1))
            if i>=12:ost.append((t+j*.25+human(0),.15,h[k]+12,vel-8,2))
for t,d,k in M:
    if t>=8:
        if t>=16: vln.append((t,d,k-12*(t>=32),103,0))
        if t>=32: vln.append((t,d,k,95,1))
        if t>=16: horn.append((t,d,k-12-12*(t>=32),109,2))
        else: cello.append((t,d,k-12,90,0))
layer('strings',[(48,25,-5),(49,104,6)],pad,-20.5,93,7800,.58,curve([(0,.08),(1,.26),(3.65,.42),(4.95,.88),(5.1,.6),(9.8,.85),(10,.92),(15,.78),(19.4,.98),(20,1),(27.5,1.1)]))
layer('cello',[(42,46,-1),(43,72,3)],cello,-22.5,48,4500,.39,curve([(0,.19),(3,.4),(4.8,.84),(5,.98)]))
layer('ostinato',[(48,39,-1),(45,80,0),(48,93,2)],ost,-24,120,8800,.48)
layer('violins',[(48,53,4),(48,76,-6)],vln,-21.7,180,7300,.59)
layer('choir',[(52,36,5),(52,88,-5)],choir,-21.5,120,7200,.80,curve([(0,.43),(9.9,.55),(10,.77),(17,.78),(20,1.14),(28,1.25)]))
layer('brass',[(60,89,-3),(57,35,2),(60,62,0)],horn,-22.2,73,4900,.55)
# drums
timp=[];cym=[];sn=[]
for i,h in enumerate(H):
    if i==23:break
    t=i*2
    if i>=4:
        tnote=h[0]+12 if h[0]<=36 else h[0]
        timp.append((t,.67,tnote,116,0))
        if i<22:
            for off in ([.75,1.5] if i%2==0 else [1,1.5]):
                if i in [7,15,19] and off>=1.5:continue
                timp.append((t+off,.36,tnote,99,0))
    if i in [4,8,12,16,20,22]:
        cym.append((t,2,49 if i%4==0 else 57,100 if i<16 else 122,0))
for t in range(8,44):
    if t%4==2 or (t>=32 and t%2==1):
        sn.append((t,.5,38,115,0))
        sn.append((t+.01,.5,40,122,0))
    if t in (15,31,39,43):
        for j in range(5 if t!=43 else 8):sn.append((t+j*.125,.2,38,75+j*6,0))
    if 24<=t<44:
        for j in range(4): cym.append((t+j*.25,.21,42 if j!=2 else 46,[60,45,88,53][j],0))
layer('timpani',[(47,66,-1)],timp,-22,36,4500,.75)
layer('crash',[(128,64,0)],cym,-26.7,450,14500,.75)
layer('snare',[(128,64,0)],sn,-22.3,110,12800,.78)
np.savez('stems.npz',mixer=mixer,send=send)
