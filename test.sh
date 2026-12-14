#!/usr/bin/env bash

export ASAN_OPTIONS=detect_leaks=0

green=$'\033[1;92m'
red=$'\033[1;91m'
dim=$'\033[2m'
reset=$'\033[0m'

passed=0
total=0

check() {
    local name=$1
    local source=$2
    local expected=$(sed -n 's/^.*; => //p' <<< "${source}")
    local got=$(./main <(echo "${source}") 2>&1)

    ((++total))
    if [[ "${got}" == "${expected}" ]]; then
        echo "${green}✓${reset} ${name}"
        ((++passed))
    else
        echo "${red}✗${reset} ${name}"
        diff --unchanged-line-format= \
             --old-line-format="  ${dim}expected:${reset} %L" \
             --new-line-format="  ${dim}got:${reset}      %L" \
             <(echo "${expected}") <(echo "${got}")
    fi
}

for file in tests/*.scm; do
    check "${file}" "$(< "${file}")"
done

block=0
while IFS= read -r -d '' source; do
    check "README.md ($((++block)))" "${source}"
done < <(awk -v RS='```' 'sub(/^scheme\n/, "") { printf "%s%c", $0, 0 }' README.md)

((passed == total)) && color=${green} || color=${red}
echo "[${color}${passed}/${total}${reset}]"
exit $((passed != total))
