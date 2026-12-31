#!/usr/bin/env bash
set -euo pipefail
exe=$1
coproc STREAM { "$exe" --live --max-age-ms 60000; }
pid=$STREAM_PID
input=${STREAM[1]}
output=${STREAM[0]}
t=$(date +%s%3N)
send() {
    printf '%s\n' "$1" >&"$input"
    read -r -t 10 line <&"$output"
    echo "$line"
    [[ $line == *"status=$2"* && $line != *position=* ]]
    if [[ $2 != ready ]]; then [[ $line != *azimuth* ]]; fi
}
send "observer,$t,0,0,0,0" waiting
[[ $line == *"interval_ms=unknown accuracy_m=0"* ]]
send "target,$t,0,0,10" ready
[[ $line == *"interval_ms=unknown accuracy_m=unknown"*'azimuth_deg=undefined elevation_deg=90 slant_range_m=10' ]]
sleep 0.1
send "observer,$t,0,0,20" ready
[[ $line == *'elevation_deg=-90 slant_range_m=10' && $line =~ interval_ms=([0-9]+) ]]
(( BASH_REMATCH[1] >= 90 ))
send "target,$t,0,0,50" ready
[[ $line == *'elevation_deg=90 slant_range_m=30' ]]
send "target,$t,0,0,50" ready
send "target,0,nofix" out_of_order
send "observer,9223372036854775807,0,0,0" future
send "observer,$t,nofix" nofix
send "target,$t,0,0,0" nofix
send "observer,$t,0,0,0" coincident
send "observer,$t,0,0,10" ready
exec {input}>&-
wait "$pid"

shown=$(printf 'target,0,0,1,2,3.5\r\n' | "$exe" --live --show-positions)
[[ $shown == *'accuracy_m=3.5 position=0,1,2 status=stale'* ]]
if bad=$(printf '%s\n' "bad" "target,x,0,0,0" "observer,$t,91,0,0" "target,$t,0,0" \
    "target,$t,0,0,1,-2" "target,$t,0,0,0," "target,$t,0,0,100001" \
     | "$exe" --live --max-age-ms 60000); then
    exit 1
else
    [[ $? == 1 ]]
fi
[[ $(grep -c status=invalid <<<"$bad") == 10 && $bad == *status=ready* ]]
if "$exe" --live --max-age-ms -1; then exit 1; else [[ $? == 2 ]]; fi
if printf '%04100d\n' 0 | "$exe" --live; then exit 1; else [[ $? == 1 ]]; fi
if printf 'observer,0,nofix\n' | "$exe" --live >/dev/full; then exit 1; else [[ $? == 1 ]]; fi
target,0,1,2,3\r,4'  | "$exe" --live --max-age-ms 60000); then
    exit 1
else
    [[ $? == 1 ]]
fi
[[ $(grep -c status=invalid <<<"$bad") == 7 && $bad == *status=ready* ]]
if "$exe" --live --max-age-ms -1; then exit 1; else [[ $? == 2 ]]; fi
if printf '%04100d\n' 0 | "$exe" --live; then exit 1; else [[ $? == 1 ]]; fi
if printf 'observer,0,nofix\n' | "$exe" --live >/dev/full; then exit 1; else [[ $? == 1 ]]; fi
target,0,1,2,3\r\r' "target,0,1,2,3,-1e-5000" \
    "target,$t,0,0,0" "observer,$t,0,0,5" | "$exe" --live --max-age-ms 60000); then
    exit 1
else
    [[ $? == 1 ]]
fi
[[ $(grep -c status=invalid <<<"$bad") == 7 && $bad == *status=ready* ]]
if "$exe" --live --max-age-ms -1; then exit 1; else [[ $? == 2 ]]; fi
if printf '%04100d\n' 0 | "$exe" --live; then exit 1; else [[ $? == 1 ]]; fi
if printf 'observer,0,nofix\n' | "$exe" --live >/dev/full; then exit 1; else [[ $? == 1 ]]; fi
