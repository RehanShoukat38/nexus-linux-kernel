import sys,pathlib,re
p=pathlib.Path(sys.argv[1])/'include/linux/sched/rt.h'
s=p.read_text();s,n=re.subn(r'(?m)^#define\s+RR_TIMESLICE\s+.*$', '#define RR_TIMESLICE (100 * HZ / 1000) /* ZENOVIX G5 */',s);assert n==1;p.write_text(s)
