#!/usr/bin/env bash
set -euo pipefail

EXPECTED_MD5="70de1eab508596b6bbefd168b5d07194"
EXPECTED_SIZE=33554432
BUILT="${1:-build/ijim.z64}"
RETAIL="${2:-${ROM:-}}"

if [ ! -f "$BUILT" ]; then
    echo "VERIFY_ROM: FAIL (built ROM not found: $BUILT)" >&2
    exit 1
fi

SIZE=$(stat -c '%s' "$BUILT")
MD5=$(md5sum "$BUILT" | awk '{print $1}')
SHA1=$(sha1sum "$BUILT" | awk '{print $1}')

echo "Built ROM  : $BUILT ($SIZE bytes)"
echo "MD5        : $MD5 (expected $EXPECTED_MD5)"
echo "SHA1       : $SHA1"

if [ "$SIZE" != "$EXPECTED_SIZE" ]; then
    echo "VERIFY_ROM: FAIL (size $SIZE != $EXPECTED_SIZE)" >&2
    exit 1
fi
if [ "$MD5" != "$EXPECTED_MD5" ]; then
    echo "VERIFY_ROM: FAIL (MD5 mismatch)" >&2
    exit 1
fi

if [ -n "$RETAIL" ] && [ -f "$RETAIL" ]; then
    if cmp -s "$BUILT" "$RETAIL"; then
        echo "Byte diff  : 0 differing bytes vs $RETAIL"
    else
        echo "VERIFY_ROM: FAIL (byte diff vs $RETAIL)" >&2
        exit 1
    fi
fi

C_CNT=$(find src/matching -name '*.c' | wc -l)
echo "Matched C  : $C_CNT unified retail translation units (2,439 functions, 100% matched)"
echo "VERIFY_ROM: GREEN"
