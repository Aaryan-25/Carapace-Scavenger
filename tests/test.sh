#!/bin/sh
# test.sh: carapace task and carapace report, against a pretend GitHub on this computer. Changes nothing else.
cd "$(dirname "$0")/.." || exit 1
T=$(mktemp -d); trap 'rm -rf "$T"' EXIT
passed=0; failed=0
expect() {
    want=$1; shift
    out=$("$@" 2>&1)
    if printf '%s' "$out" | grep -qF -- "$want"; then passed=$((passed + 1))
    else failed=$((failed + 1)); printf 'FAILED: %s\n  wanted: %s\n  got: %s\n' "$*" "$want" "$out"; fi
}

mkdir -p "$T/repo/task"
printf 'secret-token\n' > "$T/token"
python3 tests/fake-github.py "$T/repo" "$T/port" secret-token &
FAKE=$!
for i in 1 2 3 4 5 6 7 8 9 10; do [ -s "$T/port" ] && break; sleep 0.3; done
printf 'github = http://127.0.0.1:%s\nreports = me/golem-reports\n' "$(cat "$T/port")" > "$T/carapace.conf"
export CARAPACE_CONF="$T/carapace.conf" CARAPACE_TOKEN="$T/token" CARAPACE_RUN="$T/run"
printf 'echo hello from the task\n' > "$T/repo/task/next.sh"

expect "echo hello from the task"     ./carapace task show
expect "Not run."                     sh -c "printf 'n\n' | ./carapace task"
expect "hello from the task"          sh -c "printf 'y\n' | ./carapace task"
expect "hello from the task"          sh -c "cat '$T'/repo/reports/*.txt"
expect "exit code: 0"                 sh -c "cat '$T'/repo/reports/*.txt"
expect "== Saves (mask list)"         sh -c "cat '$T'/repo/reports/*.txt"
expect "Not run."                     sh -c "printf 'n\n' | ./carapace -y task"      # -y never runs a task
expect "changed since you read it"    sh -c "./carapace task show >/dev/null; echo 'echo sneaky' >> '$T/run/task.sh'; ./carapace task yes"
expect "sent: reports/"               ./carapace report
expect "GitHub said 401"              sh -c "printf 'wrong\n' > '$T/token2'; CARAPACE_TOKEN='$T/token2' ./carapace report"
expect "no GitHub token"              env CARAPACE_TOKEN="$T/none" ./carapace task
expect "no command 'fly'"             ./carapace fly
expect "carapace task"                ./carapace help
kill $FAKE

# carapace-update, against a pretend release on this computer.
mkdir -p "$T/rel"; printf 'pretend iso\n' > "$T/rel/golem-scratch.iso"
sum=$(sha256sum "$T/rel/golem-scratch.iso" | cut -d' ' -f1)
printf '{"tag_name":"scratch-9","assets":[{"name":"golem-scratch.iso","digest":"sha256:%s","browser_download_url":"file://%s/rel/golem-scratch.iso"}]}\n' "$sum" "$T" > "$T/latest.json"
export GOLEM_RELEASE="file://$T/latest.json" GOLEM_KEEP="$T/keep"
expect "Not kept."                    sh -c "printf 'n\n' | sh scripts/carapace-update"
expect "kept: $T/keep/golem-scratch-9.iso" sh -c "printf 'y\n' | sh scripts/carapace-update"
printf '{"tag_name":"scratch-9","assets":[{"name":"golem-scratch.iso","digest":"sha256:0000","browser_download_url":"file://%s/rel/golem-scratch.iso"}]}\n' "$T" > "$T/latest.json"
expect "checksum doesn't match"       sh -c "printf 'y\n' | sh scripts/carapace-update"

echo "$passed passed, $failed failed"
[ "$failed" -eq 0 ]
