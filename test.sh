#!/usr/bin/env bash

export ASAN_OPTIONS=detect_leaks=0

green=$'\033[1;92m'
red=$'\033[1;91m'
dim=$'\033[2m'
reset=$'\033[0m'

passed=0
total=0

for file in tests/*.scm; do
    expected=$(sed -n 's/^.*; => //p' "${file}")
    got=$(./main "${file}" 2>&1)

    if [[ "${got}" == "${expected}" ]]; then
        echo "${green}✓${reset} ${file}"
        ((passed++))
    else
        echo "${red}✗${reset} ${file}"
        diff --unchanged-line-format= \
             --old-line-format="  ${dim}expected:${reset} %L" \
             --new-line-format="  ${dim}got:${reset}      %L" \
             <(echo "${expected}") <(echo "${got}")
    fi
    ((total++))
done

if ((passed == total)); then
    echo "[${green}${passed}/${total}${reset}]"
    exit 0
else
    echo "[${red}${passed}/${total}${reset}]"
    exit 1
fi
