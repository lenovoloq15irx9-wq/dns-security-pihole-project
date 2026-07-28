#!/bin/bash
echo "=== Test 1: Legitimate domain (should resolve) ==="
nslookup google.com 127.0.0.1

echo ""
echo "=== Test 2: Ad/tracker domain (should be blocked, 0.0.0.0) ==="
nslookup doubleclick.net 127.0.0.1

echo ""
echo "=== Test 3: DNSSEC validation - broken signature (should fail/SERVFAIL) ==="
nslookup dnssec-failed.org 127.0.0.1

echo ""
echo "=== Test 4: Threat intel - known malware domain (should be blocked, 0.0.0.0) ==="
nslookup 123.ywxww.net 127.0.0.1

echo ""
echo "All tests complete."
