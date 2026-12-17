#!/usr/bin/env bash
set -euo pipefail
[[ $# == 3 ]] || { echo 'Usage: make_patch.sh PRISTINE_TREE MODIFIED_TREE OUTPUT_PATCH'; exit 2; }
old=$(realpath "$1"); new=$(realpath "$2"); out=$(realpath -m "$3")
[[ "$old" != "$new" && -f "$old/Makefile" && -f "$new/Makefile" ]]
tmp=$(mktemp -d); trap 'rm -rf "$tmp"' EXIT
files=(Makefile init/main.c kernel/Makefile kernel/zenovix.c include/linux/syscalls.h arch/x86/entry/syscalls/syscall_64.tbl include/linux/sched/rt.h)
for f in "${files[@]}"; do
  for side in a b; do
    src=$old; [[ $side == b ]] && src=$new
    if [[ -f "$src/$f" ]]; then mkdir -p "$tmp/$side/$(dirname "$f")"; cp "$src/$f" "$tmp/$side/$f"; fi
  done
done
[[ -f "$new/kernel/zenovix.c" ]] || { echo 'Custom syscall source missing'; exit 1; }
mkdir -p "$(dirname "$out")"
cd "$tmp"
rc=0; diff -ruN a b > "$out" || rc=$?
[[ $rc == 1 ]] || { echo "Expected differences, diff status=$rc"; exit 1; }
cd "$old"; patch --dry-run -p1 < "$out"
echo "Patch created: $out (known seven paths only; inspect other VM changes separately)"
