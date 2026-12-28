"""Linux installer of the release package (install.sh runs it); does what install.cpp does. usage: install.py [--uninstall] [game folder]"""
import sys,os,struct,hashlib,shutil
H=os.path.dirname(os.path.abspath(__file__)); FILES=['f4rhi.dll','amd_fidelityfx_loader_dx12.dll','amd_fidelityfx_upscaler_dx12.dll','amd_fidelityfx_denoiser_dx12.dll']
def stop(m,c=1): print(m); sys.exit(c)
def rd(p):
    with open(p,'rb') as f: return f.read()
def wr(p,b):
    with open(p+'.new','wb') as f: f.write(b); f.flush(); os.fsync(f.fileno())
    os.replace(p+'.new',p)
sha=lambda b:hashlib.sha256(b).digest()
def main():
    a=sys.argv[1:]; remove='--uninstall' in a; a=[x for x in a if x!='--uninstall']; game=lambda d:os.path.isfile(os.path.join(d,'Fallout4.exe'))
    if a: d=a[0]
    else:
        d=next((x for x in (os.path.dirname(H),os.path.dirname(os.path.dirname(H)),os.path.expanduser('~/Games/Heroic/Fallout 4 GOTY')) if game(x)),'')
        t=input(f'Found the game in:\n  {d}\nPress Enter to use it, or type another folder: ' if d else 'Type or paste the folder that has Fallout4.exe in it: ').strip().strip('\'"')
        d=t or d
    d=os.path.expanduser(d)
    if not d or not game(d): stop('There is no Fallout4.exe in that folder. Nothing was changed.',2)
    exe,orig=os.path.join(d,'Fallout4.exe'),os.path.join(d,'Fallout4_original.exe'); p=rd(H+'/fallout4.patch'); assert p[:8]==b'F4RTPAT2'
    osz,nsz=struct.unpack_from('<II',p,8); so,sn=p[16:48],p[48:80]; n,=struct.unpack_from('<I',p,80); cur=rd(exe); sc=sha(cur); was=sc==so
    old=rd(orig) if os.path.isfile(orig) else b''; have=bool(old) and sha(old)==so
    if remove:
        if not was:
            if not have: stop('Fallout4_original.exe is missing or is not the original 1.10.163 file. Nothing was changed.',3)
            os.replace(orig,exe)
        for f in FILES:
            t=os.path.join(d,f)
            if os.path.exists(t): os.remove(t)
            if os.path.exists(t+'.before-f4rt'): os.replace(t+'.before-f4rt',t)
        stop('Done: the original Fallout4.exe is back. Saves were not touched.',0)
    if sc!=sn:
        src=cur if was else old if have else None
        if src is None: stop('This Fallout4.exe is not the one this package is for. Nothing was changed.\n\nIt needs the GOG version of Fallout 4 1.10.163, unmodified (65,319,936 bytes).\nSteam\'s exe and newer game versions do not work.',4)
        out=bytearray(src)+bytes(nsz-osz); at=84+12*n
        for i in range(n):
            o,l,s=struct.unpack_from('<III',p,84+12*i)
            if s==0xFFFFFFFF: out[o:o+l]=p[at:at+l]; at+=l
            else: out[o:o+l]=src[s:s+l]
        if len(out)!=nsz or sha(out)!=sn: stop('The patch did not give the expected file. Nothing was changed. Download the package again.',5)
        if old and not have: stop('There is a Fallout4_original.exe that is not the original 1.10.163 file. Rename it and try again. Nothing was changed.',5)
        if not have: wr(orig,cur)
        wr(exe,out)
    for f in FILES:
        t=os.path.join(d,f); b=rd(os.path.join(H,f))
        if os.path.exists(t) and rd(t)==b: continue
        if was and os.path.exists(t) and not os.path.exists(t+'.before-f4rt'): shutil.copyfile(t,t+'.before-f4rt')
        wr(t,b)
    print('Done. Your original exe is kept as Fallout4_original.exe.')
try: main()
except PermissionError as e: stop(f'No permission to write: {e.filename}',6)
except OSError as e: stop(f'Could not finish: {e}. Run it again, or run ./install.sh --uninstall.',6)
except (KeyboardInterrupt,EOFError): stop('\nStopped.',1)
