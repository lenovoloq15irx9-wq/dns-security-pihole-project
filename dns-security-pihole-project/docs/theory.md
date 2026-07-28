# Theory

## The problem: DNS was never designed to be trustworthy

DNS was designed in the 1980s with no authentication built in. When a resolver asks "what's the IP for bank.com?", it has no way to verify the response actually came from the real authoritative server rather than an attacker who intercepted or injected a fake reply. This is what makes DNS cache poisoning / spoofing possible - an attacker sends a fake response, the resolver caches it, and devices get silently redirected to a malicious server.

## How DNSSEC fixes this

DNSSEC adds cryptographic signatures to DNS records, without encrypting anything - the goal is authenticity and integrity, not privacy.

1. Every DNS zone generates a private key (kept secret) and a public key (published openly)
2. The zone owner signs their DNS records with the private key
3. A resolver checking the domain fetches the public key and verifies the signature mathematically matches the record
4. If it matches, the record is trusted; if not, it is rejected

An attacker cannot forge a valid signature without the private key - there is no partial credit in cryptography, either the signature checks out or it does not.

Chain of trust: a domain's public key is itself signed by its parent zone's key, up to the root zone. Only the root key is trusted unconditionally, and it is publicly known and built into resolver software.

Important limitation: DNSSEC proves authenticity, not privacy. Anyone monitoring traffic can still see which domains are being queried - that is a separate problem addressed by DNS-over-HTTPS and DNS-over-TLS.

## Threat intelligence blocklists

This project uses URLhaus, maintained by abuse.ch, which tracks live malware distribution domains in real time. If malware on a device tries to contact its command-and-control server, it first has to resolve that server's domain via DNS. Blocking that resolution stops the connection before it is ever attempted - the same core technique used by commercial products like Cisco Umbrella and Cloudflare Gateway.

## Known limitations of DNS-layer filtering

- DoH/DoT bypass: encrypted DNS direct to a remote resolver can skip local filtering entirely
- CNAME cloaking: some trackers alias through a legitimate-looking hostname to evade domain-based blocklists
- Domain churn: malware domains are often short-lived, so blocklists rely on frequent updates
