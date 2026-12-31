#!/usr/bin/env bash
set -euo pipefail
exe="$1"
work="$(mktemp -d)"
trap 'rm -rf -- "$work"' EXIT
failure() {
    local want="$1" status=0
    shift
    "$exe" "$@" >"$work/out" 2>"$work/err" || status=$?
    [[ "$status" == "$want" && ! -s "$work/out" && -s "$work/err" ]]
}
failure 2
failure 2 0,0,0
failure 1 0,0,0 0,0,1e-6
printf -v boundary '%04092d,0,0' 0
"$exe" "$boundary" 0,0,1 >"$work/boundary"
failure 1 "0$boundary" 0,0,1
failure 1 0,0,1 "0$boundary"
failure 1 bad 0,0,0
failure 1 0,0,0 91,0,0
failure 1 0,0 0,1,0
failure 1 0,0,0 0,1,100001
failure 1 0,0,0 0,0,0
"$exe" --help >"$work/help"
grep -q Usage "$work/help"
[[ "$("$exe" 0,0,0 0,0,10)" == $'azimuth_deg=undefined\nelevation_deg=90\nslant_range_m=10' ]]
"$exe" 0,0,0 0,90,0 >"$work/result"
grep -qx 'azimuth_deg=90' "$work/result"
if [[ -e /dev/full ]]; then
    check_write_error() {
        local status=0
        "$exe" "$@" >/dev/full 2>"$work/err" || status=$?
        [[ "$status" == 1 ]]
        grep -qx 'error: output write failed' "$work/err"
    }
    check_write_error 0,0,0 0,0,10
    check_write_error --help
fi
