#!/usr/bin/env bash
# Exercise the actual coverage report script with deterministic summaries.
set -euo pipefail
script_dir="$(cd -- "$(dirname -- "$0")" && pwd)"
work="$(mktemp -d)"
trap 'rm -rf -- "$work"' EXIT

cat > "$work/gcov" <<'EOF'
#!/usr/bin/env bash
set -euo pipefail
file="${!#}"
file="${file##*/}"
file="${file%.gcno}"
if [[ "$file" == target_tracker.cpp ]]; then
    percent=79.50
else
    percent=100.00
fi
printf "File '%s'\nLines executed:%s%% of 200\n" "$file" "$percent"
EOF
chmod +x "$work/gcov"

check() {
    cmake -DGCOV="$work/gcov" -DBUILD_DIR="$work" \
        -DMIN_LINE_PERCENT="$1" -P "$script_dir/check_coverage.cmake"
}

check 0
check 79.50

if output="$(check 80 2>&1)"; then
    echo "Expected coverage check to reject a file below the threshold" >&2
    exit 1
fi
if [[ "$output" != *"target_tracker.cpp: 79.50% below 80% line coverage"* ]]; then
    printf 'Unexpected coverage failure:\n%s\n' "$output" >&2
    exit 1
fi

for invalid in -1 101 invalid; do
    if output="$(check "$invalid" 2>&1)"; then
        echo "Expected invalid threshold to fail: $invalid" >&2
        exit 1
    fi
    if [[ "$output" != *"MIN_LINE_PERCENT must be a number from 0 to 100"* ]]; then
        printf 'Unexpected invalid-threshold failure:\n%s\n' "$output" >&2
        exit 1
    fi
done
