# ZENOVIX Group 5 — supplemental files
This archive supplements ZENOVIX_G5_Source.zip; none of its original files are repeated. It contains new automation and templates, not compiled kernel artifacts or fabricated results. Run on Ubuntu, not Windows PowerShell. Copy the supplemental files into the original extracted project root. Install zip, unzip and patch if needed. Build and load modules using the original README before collecting logs. The device test clears its buffer; run only in your project VM.

From the combined project root:
```bash
chmod +x scripts/*.sh
ROOT="$PWD"
K="$HOME/zen-kernel/linux-7.0"
# Extract the original archive into a separate directory first, if not already done.
# Example: mkdir -p ~/pristine; tar -xf ~/zen-kernel/linux-7.0.tar.xz -C ~/pristine
bash scripts/make_patch.sh ~/pristine/linux-7.0 "$K" "$ROOT/group5.patch"
bash scripts/run_tests.sh "$ROOT" "$ROOT/test_log.txt"
# Add actual screenshots under screenshots/ and final PDF as report.pdf.
bash scripts/collect_submission.sh "$ROOT" "$K" "$ROOT/group5.patch" "$ROOT/test_log.txt" "$ROOT/report.pdf"
bash scripts/verify_submission.sh G5_Linux_Project.zip
```
Paths are examples based on original README. Change them to actual VM paths. Patch helper covers only the known seven original kernel paths, not unspecified changes made in your VM. Inspect the patch and extend the path list if needed. The log runner records output and exit codes, not automatic proof of passing. Review all output before submitting. Do not rerun source modification scripts on an already modified tree.
