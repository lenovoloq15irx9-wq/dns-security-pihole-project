# Secure DNS Server with Threat Intelligence Filtering

A self-hosted DNS resolver hardened with DNSSEC validation and live threat-intelligence blocklists, built to detect and block malicious/malware domains at the network layer before a connection is ever made.

## What this does

- Runs Pi-hole as a local DNS resolver
- Validates every DNS response with DNSSEC, rejecting forged/tampered responses
- Blocks known malware distribution domains using a live threat intel feed from URLhaus (abuse.ch), alongside a standard ad/tracker blocklist
- Logs and visualizes all DNS activity via a dashboard

## Why DNS-layer security

DNS is one of the earliest points in any network connection. Filtering and validating at this layer stops malicious connections before they start, using the same technique as commercial products like Cisco Umbrella and Cloudflare Gateway.

## Results

| Test | Domain | Expected | Result |
|---|---|---|---|
| Legitimate traffic | google.com | Resolves normally | Resolved |
| Ad/tracker blocking | doubleclick.net | Blocked (0.0.0.0) | Blocked |
| DNSSEC validation | dnssec-failed.org | Rejected (SERVFAIL) | Rejected |
| Threat intel blocking | 123.ywxww.net (live URLhaus entry) | Blocked (0.0.0.0) | Blocked |

See docs/screenshots/ for evidence of each result.

## Screenshots

- Dashboard overview: docs/screenshots/dashboard.png
- DNSSEC setting enabled: docs/screenshots/dbsseC_SETTING.png
- DNSSEC test result: docs/screenshots/DNSSEC_TEST_Result.png
- Legitimate domain test: docs/screenshots/legitdomain.png
- Malware blocklist active: docs/screenshots/malwarelist.png
- pihole -g output: docs/screenshots/pihole-g-output.png
- Adblocker + malware domain test: docs/screenshots/adblocker-and-malware-test.png

## Blocklists used

- StevenBlack's hosts list - ads and tracking domains
- URLhaus (abuse.ch) - live, actively-tracked malware distribution domains

Full list in config/blocklists.txt.

## Documentation

- docs/setup-guide.md - full step-by-step build process, including issues hit and fixes
- docs/theory.md - DNSSEC and threat intelligence concepts explained

## Test it yourself

    ./scripts/test-queries.sh

## Limitations & future work

- DNS-over-HTTPS/TLS (DoH/DoT) can bypass local DNS filtering entirely
- CNAME cloaking can evade domain-based blocklists (e.g. ads.facebook.com)
- Currently scoped to a single device; whole-network filtering would need router-level config

## Stack

Pi-hole, DNSSEC, Bash, Linux (Ubuntu)
