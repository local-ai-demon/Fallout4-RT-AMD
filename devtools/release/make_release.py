#!/usr/bin/env python3
"""Makes the release zip. usage: make_release.py <version> <original exe> <built exe> <FSR SDK folder> <Install.exe> <output folder>
The patch holds only the bytes the built executable has and the original does not; everything else is a reference into the player's own
original. It is checked before it is packed."""
import sys,os,struct,hashlib,zipfile
ver,old,new,sdk,setup,out=sys.argv[1:7]; H=os.path.dirname(os.path.abspath(__file__)); R=os.path.dirname(os.path.dirname(H))
rd=lambda p:open(p,'rb').read(); a,b=rd(old),rd(new); assert len(b)>=len(a); e=a+bytes(len(b)-len(a)); r=[]; ops=[]; lit=bytearray(); B=64; K=16; NEW=0xFFFFFFFF
for i in range(0,len(b),B):
    if e[i:i+B]!=b[i:i+B]:
        if r and r[-1][1]==i: r[-1][1]=min(i+B,len(b))
        else: r.append([i,min(i+B,len(b))])
at={}
for o in range(0,len(a)-K,K): at.setdefault(a[o:o+K],o)
def new(i,n):
    if ops and ops[-1][2]==NEW and ops[-1][0]+ops[-1][1]==i: ops[-1][1]+=n
    else: ops.append([i,n,NEW])
    lit.extend(b[i:i+n])
for s,t in r:
    i=s
    while i<t:
        k=b[i:i+K]; o=at.get(k) if t-i>=K and len(set(k))>1 else None
        if o is None: new(i,1); i+=1; continue
        n=K
        while i+n<t and o+n<len(a) and b[i+n]==a[o+n]: n+=1
        ops.append([i,n,o]); i+=n
sha=lambda x:hashlib.sha256(x).digest()
p=b'F4RTPAT2'+struct.pack('<II',len(a),len(b))+sha(a)+sha(b)+struct.pack('<I',len(ops))+b''.join(struct.pack('<III',*x) for x in ops)+bytes(lit)
o=bytearray(e); q=84+12*len(ops)
for d,n,s in ops:
    if s==NEW: o[d:d+n]=p[q:q+n]; q+=n
    else: o[d:d+n]=a[s:s+n]
assert bytes(o)==b and q==len(p); print(len(ops),'ranges;',len(lit),'new bytes,',sum(n for d,n,s in ops if s!=NEW),'taken from the original')
crlf=lambda x:x.replace(b'\r\n',b'\n').replace(b'\n',b'\r\n'); bin_=sdk+'/Kits/FidelityFX/signedbin/'; F='amd_fidelityfx_%s_dx12.dll'
files={'Install.exe':rd(setup),'Uninstall.bat':b'@"%~dp0Install.exe" /uninstall %*\r\n','README.txt':crlf(rd(H+'/README.txt')),'install.sh':rd(H+'/install.sh'),'start-linux.sh':rd(H+'/start-linux.sh'),
 'files/install.py':rd(H+'/install.py'),'files/fallout4.patch':p,'files/f4rhi.dll':rd(R+'/rhi/out/f4rhi.dll'),**{'files/'+F%k:rd(bin_+F%k) for k in ('loader','upscaler','denoiser')},
 'licences/f4rhi (MIT).md':rd(R+'/LICENSE-f4rhi.md'),'licences/f4_decomp (CC0).txt':rd(R+'/LICENSE'),'licences/Credits.md':rd(R+'/CREDITS.md'),
 'licences/AMD FidelityFX SDK.md':rd(sdk+'/docs/license.md'),'licences/AMD FidelityFX SDK Kits.md':rd(sdk+'/Kits/FidelityFX/docs/license.md')}
n=f'Fallout4-RT-AMD-{ver}'; os.makedirs(out,exist_ok=True); z=f'{out}/{n}.zip'
with zipfile.ZipFile(z,'w',zipfile.ZIP_DEFLATED,compresslevel=9) as f:
    for k,v in files.items():
        i=zipfile.ZipInfo(f'{n}/{k}',(2026,12,27,0,0,0)); i.compress_type=zipfile.ZIP_DEFLATED; i.create_system=3; i.external_attr=(0o100755 if k.endswith('.sh') else 0o100644)<<16; f.writestr(i,v)
print(z,os.path.getsize(z),hashlib.sha256(rd(z)).hexdigest())
