#!/usr/bin/env bash
set -euo pipefail
[[ $# == 1 ]] || { echo 'Usage: verify_submission.sh G5_Linux_Project.zip'; exit 2; }
unzip -t "$1"
list=$(unzip -Z1 "$1")
for file in group5.patch .config bzImage test_log.txt report.pdf modules/memstat.ko modules/schedinfo.ko modules/group_dev.ko tests/syscalltest.c tests/memtest.c tests/schedtest.c tests/devtest.c; do
  grep -Fxq "$file" <<< "$list" || { echo "Missing: $file"; exit 1; }
done
echo 'Required filenames present. This does not verify correctness or authenticity.'
