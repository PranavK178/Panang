#!/usr/bin/env bash
set -e
shopt -s nullglob
pass=0; fail=0
for pn in tests/cases/*.pn; do
    name="${pn%.pn}"
    actual=$(./build/panang "$pn" 2>&1) || true
    expected=$(cat "${name}.expected")
    if [ "$actual" == "$expected" ]; then pass=$((pass+1));
    else fail=$((fail+1)); echo "FAIL: $pn"; fi
done
echo "Passed: $pass, Failed: $fail"
[ "$fail" -eq 0 ]
