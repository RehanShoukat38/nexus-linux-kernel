#!/usr/bin/env bash
set -euo pipefail
[[ $# == 5 ]] || { echo 'Usage: collect_submission.sh SOURCE_ROOT KERNEL_TREE PATCH TEST_LOG REPORT_PDF'; exit 2; }
root=$(realpath "$1"); k=$(realpath "$2"); patch=$(realpath "$3"); log=$(realpath "$4"); report=$(realpath "$5")
out="$PWD/G5_Linux_Project.zip"
[[ ! -e "$out" ]] || { echo 'Move existing submission ZIP first'; exit 1; }
[[ $(uname -r) == *-G5-ZENOVIX ]] || { echo 'Boot custom kernel first'; exit 1; }
[[ $(make -s -C "$k" kernelrelease) == "$(uname -r)" ]] || { echo 'Build tree does not match running kernel'; exit 1; }
tmp=$(mktemp -d); trap 'rm -rf "$tmp"' EXIT
mkdir -p "$tmp/modules" "$tmp/tests" "$tmp/screenshots"
cp "$patch" "$tmp/group5.patch"; cp "$log" "$tmp/test_log.txt"; cp "$report" "$tmp/report.pdf"
cp "$k/.config" "$tmp/.config"; cp "$k/arch/x86/boot/bzImage" "$tmp/bzImage"
for pair in 'folder 1/module3:memstat' 'folder 2/module2:schedinfo' 'folder 2/module4:group_dev'; do
  dir=${pair%:*}; name=${pair##*:}; file="$root/$dir/$name.ko"
  [[ $(modinfo -F vermagic "$file" | cut -d' ' -f1) == "$(uname -r)" ]] || { echo "Module mismatch: $file"; exit 1; }
  cp "$file" "$tmp/modules/"
done
for pair in 'folder 1/module1:syscalltest' 'folder 1/module3:memtest' 'folder 2/module2:schedtest' 'folder 2/module4:devtest'; do
  dir=${pair%:*}; name=${pair##*:}; cp "$root/$dir/$name.c" "$tmp/tests/"; cp "$root/$dir/$name" "$tmp/tests/"
done
cp "$root/folder 1/module1/syscall_numbers.h" "$tmp/tests/"
cp "$root/folder 2/module4/group_ioctl.h" "$tmp/tests/"
[[ -d "$root/screenshots" ]] || { echo 'Add real screenshots under SOURCE_ROOT/screenshots first'; exit 1; }
find "$root/screenshots" -maxdepth 1 -type f \( -iname '*.png' -o -iname '*.jpg' -o -iname '*.jpeg' \) -exec cp -t "$tmp/screenshots" {} +
[[ -n $(ls -A "$tmp/screenshots") ]] || { echo 'Screenshots missing'; exit 1; }
(cd "$tmp"; find . -type f ! -name SHA256SUMS -print0 | sort -z | xargs -0 sha256sum > SHA256SUMS; zip -qr "$out" .)
echo "Created $out; inspect evidence and submission requirements manually."
