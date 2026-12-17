#!/usr/bin/env bash
set -uo pipefail
[[ $# == 2 ]] || { echo 'Usage: run_tests.sh SOURCE_ROOT OUTPUT_LOG'; exit 2; }
root=$(realpath "$1"); log=$(realpath -m "$2")
[[ $(uname -r) == *-G5-ZENOVIX ]] || { echo 'Boot the custom kernel before running tests.'; exit 1; }
sudo -v || exit 1
mkdir -p "$(dirname "$log")"
exec > >(tee "$log") 2>&1
fails=0
run(){ printf '\n$'; printf ' %q' "$@"; printf '\n'; "$@"; local rc=$?; echo "Exit status: $rc"; if ((rc)); then fails=$((fails+1)); fi; }
run date -Is
run uname -r
run sudo dmesg --level=warn,err
run bash -c 'sudo dmesg | grep -i zenovix'
run lsmod
run timeout 10 "$root/folder 1/module1/syscalltest"
run cat /proc/sys/kernel/sched_rr_timeslice_ms
run bash -c 'sudo cat /proc/schedinfo_g5 | head -20'
run timeout 15 "$root/folder 2/module2/schedtest"
run sudo timeout 15 "$root/folder 2/module2/schedtest" rr
run bash -c 'echo $$ | sudo tee /proc/memstat_g5; sudo cat /proc/memstat_g5'
run sudo timeout 30 "$root/folder 1/module3/memtest"
run sudo timeout 10 "$root/folder 2/module4/devtest"
run sudo cat /proc/group5_stats
run bash -c 'sudo dmesg | grep -i threshold | tail -10'
echo "Commands with nonzero exit status: $fails (inspect outputs manually; not a functional pass certificate)"
exit "$((fails != 0))"
