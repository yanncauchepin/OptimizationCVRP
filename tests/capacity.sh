#!/bin/sh
# Exercise the parser and the complete split without touching the sample output.
set -eu
solver="$(cd "$(dirname "$0")/.." && pwd)/cvrp"
tmp=$(mktemp -d)
trap 'rm -f "$tmp/input.txt" "$tmp/output/output.txt"; rmdir "$tmp/output" "$tmp"' EXIT
cd "$tmp"
mkdir output

instance() {
    cat > input.txt <<EOF
2
$1
${2:-2 2}
0 2 3
2 0 1
3 1 0
EOF
}

check() {
    instance "$1" "${4:-2 2}"
    printf '1\n' | "$solver" input.txt >/dev/null
    grep -Fqx "Total distance cost : $2.000000." output/output.txt
    test "$(grep -c '^Ordered Round ' output/output.txt)" -eq "$3"
}

# Separate trips cost 2*2 + 2*3. A combined trip costs 2 + 1 + 3.
check 3 10 2
check 3.5 10 2
check 3.999999 10 2
check 4 6 1
check 4.5 6 1
check 2 10 2

# Neither the capacity nor the accumulated load is limited to a signed int.
check 2999999999.5 10 2 "1500000000 1500000000"
check 3000000000.5 6 1 "1500000000 1500000000"

rm output/output.txt
for value in 1.9 0 -1 nan inf 4.5kg; do
    instance "$value"
    status=0
    printf '1\n' | "$solver" input.txt >/dev/null 2>&1 || status=$?
    test "$status" -eq 1
    test ! -e output/output.txt
done
