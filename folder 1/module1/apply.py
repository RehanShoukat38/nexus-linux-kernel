import pathlib, re, sys, shutil
if len(sys.argv)!=4: sys.exit('Usage: python3 apply.py KERNEL_TREE ROLL1 ROLL2')
p=pathlib.Path(sys.argv[1]).resolve()
rolls=sys.argv[2:]
if any(not re.fullmatch(r'[A-Za-z0-9_-]+', x) for x in rolls): sys.exit('Invalid roll number')
t=p/'arch/x86/entry/syscalls/syscall_64.tbl'
s=t.read_text()
if 'zen_process' in s: sys.exit('Already applied')
# Allocate unused native x86-64 syscall numbers above existing common entries.
nums=[int(m.group(1)) for m in re.finditer(r'^\s*(\d+)\s+(?:common|64)\s+',s,re.M) if int(m.group(1))<512]
a=max(nums)+1; b=a+1
if b>=512: sys.exit('Inspect syscall table manually')
for n in (a,b):
    if re.search(r'^\s*'+str(n)+r'\s',s,re.M): sys.exit('Number collision')
# Insert ahead of x32 range, preserving numeric order.
lines=s.splitlines(True); idx=next((i for i,l in enumerate(lines) if re.match(r'^\s*512\s',l)),len(lines))
lines[idx:idx]=[f'{a}\t64\tzen_process\tsys_zen_process\n',f'{b}\t64\tzen_group\tsys_zen_group\n']; t.write_text(''.join(lines))
shutil.copyfile(pathlib.Path(__file__).with_name('zenovix.c'),p/'kernel/zenovix.c')
with (p/'kernel/Makefile').open('a') as f: f.write('\nobj-y += zenovix.o\n')
h=p/'include/linux/syscalls.h'; s=h.read_text(); pos=s.rfind('#endif'); h.write_text(s[:pos]+'struct zen_process;\nstruct zen_group;\nasmlinkage long sys_zen_process(struct zen_process __user *out);\nasmlinkage long sys_zen_group(struct zen_group __user *out);\n'+s[pos:])
m=p/'Makefile'; s=m.read_text(); m.write_text(re.sub(r'^EXTRAVERSION\s*=.*$', 'EXTRAVERSION = -G5-ZENOVIX',s,count=1,flags=re.M))
m=p/'init/main.c'; s=m.read_text(); needle='pr_notice("%s", linux_banner);'; assert needle in s, 'Inspect boot banner location'; m.write_text(s.replace(needle,needle+'\n\tpr_info("ZENOVIX Linux | Group 5 | Rolls: '+', '.join(rolls)+'\\n");',1))
pathlib.Path(__file__).with_name('syscall_numbers.h').write_text(f'#define ZEN_PROCESS {a}\n#define ZEN_GROUP {b}\n')
print('Allocated syscall numbers:',a,b)
