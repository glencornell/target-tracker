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

# Isolated fixture: enrollment must match retained production sources.
source_dir="$work/source"
mkdir -p "$source_dir/src" "$source_dir/apps" "$source_dir/tests" "$source_dir/cmake"
touch "$source_dir/src/gps_tracker.cpp" "$source_dir/apps/live.cpp"
touch "$source_dir/src/look_angle.cpp" "$source_dir/apps/look_angle_calculator.cpp" \
    "$source_dir/src/geographic_coordinate.cpp" \
    "$source_dir/apps/geotracker_validate.cpp" \
    "$source_dir/apps/record_parser.cpp" \
    "$source_dir/apps/target_tracker.cpp" \
    "$source_dir/tests/test_only.cpp" "$source_dir/cmake/probe.cpp"

check() {
    cmake -DGCOV="$work/gcov" -DBUILD_DIR="$work" \
        -DSOURCE_DIR="$source_dir" -DMIN_LINE_PERCENT="$1" -P "$script_dir/check_coverage.cmake"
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

# Missing and stale coverage entries fail before collecting coverage summaries.
mkdir -p "$source_dir/apps/new"
touch "$source_dir/apps/new/unlisted.cc"
if output="$(check 0 2>&1)"; then
    echo "Expected missing enrollment to fail" >&2
    exit 1
fi
if [[ "$output" != *"Missing coverage enrollment: apps/new/unlisted.cc"* ]]; then
    printf 'Unexpected missing-enrollment failure:\n%s\n' "$output" >&2
    exit 1
fi
rm "$source_dir/apps/new/unlisted.cc"
rm "$source_dir/apps/record_parser.cpp"
if output="$(check 0 2>&1)"; then
    echo "Expected stale enrollment to fail" >&2
    exit 1
fi
if [[ "$output" != *"Stale coverage enrollment: apps/record_parser.cpp"* ]]; then
    printf 'Unexpected stale-enrollment failure:\n%s\n' "$output" >&2
    exit 1
fi
