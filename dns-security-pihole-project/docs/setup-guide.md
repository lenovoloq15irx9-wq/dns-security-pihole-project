# Setup guide

Environment: Ubuntu (Debian-based), Pi-hole installed natively on a laptop, DNS scoped to the local machine only.

## 1. Check for port 53 conflicts

    sudo ss -tulpn | grep -w ':53'

If something is bound there, disable systemd-resolved's stub listener:

    sudo nano /etc/systemd/resolved.conf
    (set DNSStubListener=no)
    sudo systemctl restart systemd-resolved

## 2. Install Pi-hole

    curl -sSL https://install.pi-hole.net | bash

Choices made: kept detected local IP, chose Cloudflare (DNSSEC-capable) as upstream, accepted default blocklists, enabled web admin interface, selected "Show everything" for FTL privacy mode.

## 3. Point system DNS to Pi-hole

    sudo nmcli connection modify "<connection-name>" ipv4.dns "127.0.0.1"
    sudo nmcli connection modify "<connection-name>" ipv4.ignore-auto-dns yes
    sudo nmcli connection down "<connection-name>" && sudo nmcli connection up "<connection-name>"

Verify:

    resolvectl status
    nslookup google.com 127.0.0.1

## 4. Enable DNSSEC

Dashboard -> Settings -> DNS -> Advanced DNS settings -> check "Use DNSSEC" -> Save.

Test:

    nslookup dnssec-failed.org 127.0.0.1   (expected: SERVFAIL)
    nslookup google.com 127.0.0.1          (expected: resolves normally)

## 5. Add a threat intelligence blocklist

Dashboard -> Lists (not "Groups") -> add:

    https://urlhaus.abuse.ch/downloads/hostfile/

Then rebuild:

    sudo pihole -g

## 6. Verify blocking works

    nslookup doubleclick.net 127.0.0.1   (ad/tracker -> 0.0.0.0)
    nslookup youtube.com 127.0.0.1       (legitimate -> resolves normally)

For a live threat intel test, pull a current entry and test it directly:

    curl -s https://urlhaus.abuse.ch/downloads/hostfile/ | grep -v '^#' | head -5
    nslookup <one-of-those-domains> 127.0.0.1   (expected: 0.0.0.0)

## Issues hit during this build (and fixes)

- urlhaus.malware.abuse.ch returned NXDOMAIN - the maintainers changed the URL; correct endpoint is urlhaus.abuse.ch/downloads/hostfile/
- Added the blocklist under "Groups" instead of "Lists" - Groups only assigns which clients a policy applies to, the actual blocklist source goes under "Lists"
- DNS queries silently bypassed Pi-hole due to a second active network interface still using the original DNS - fixed by testing with an explicit resolver (nslookup <domain> 127.0.0.1)
