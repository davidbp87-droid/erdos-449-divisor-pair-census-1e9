#!/bin/sh
set -eu
cd "$(dirname "$0")"
gcc -O3 -Wall -Wextra -o /tmp/census449_ap2 census.c
gcc -O3 -Wall -Wextra -o /tmp/verify2_449_ap2 verify2.c
/tmp/census449_ap2 10000000 10000000 > /tmp/census449_1e7.json
/tmp/verify2_449_ap2 10000000 > /tmp/verify2_449_1e7.json
python3 - <<'PY'
import json
c=json.load(open('/tmp/census449_1e7.json')); v=json.load(open('/tmp/verify2_449_1e7.json'))
rows=[json.loads(l) for l in open('data/checkpoints.jsonl')]
for k in v: assert v[k]==c[k]==rows[0][k], k
print('census/verify2/checkpoint agree at 1e7')
PY
python3 verify.py
sha256sum -c SHA256SUMS
echo PASS
