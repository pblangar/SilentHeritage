#!/usr/bin/env bash
# Creates and tests a password-encrypted PKCS12 backup in a private directory.
# The resulting public certificate fingerprint is printed to stdout.
set -euo pipefail

[[ $# == 1 && -d "$1" && ${#ANDROID_RECOVERY_PASSWORD} -ge 24 ]]
umask 077
backup="$1/silent-heritage-mobile.p12"
restored=$(mktemp -d)
trap 'rm -rf -- "$restored"' EXIT
[[ ! -e "$backup" ]]
alias=silent-heritage-mobile
keytool -genkeypair -storetype PKCS12 -keystore "$backup" -alias "$alias" \
  -keyalg RSA -keysize 4096 -validity 18250 -dname 'CN=Silent Heritage Mobile Android Release' \
  -storepass:env ANDROID_RECOVERY_PASSWORD -keypass:env ANDROID_RECOVERY_PASSWORD >&2

# Reload a copy and prove the private key is usable by verifying a signed CSR.
cp -- "$backup" "$restored/recovered.p12"
keytool -certreq -alias "$alias" -keystore "$restored/recovered.p12" -storetype PKCS12 \
  -storepass:env ANDROID_RECOVERY_PASSWORD -file "$restored/recovered.csr"
openssl req -in "$restored/recovered.csr" -verify -noout >&2
fingerprint() {
  keytool -exportcert -alias "$alias" -keystore "$1" -storetype PKCS12 \
    -storepass:env ANDROID_RECOVERY_PASSWORD | sha256sum | cut -d ' ' -f 1
}
expected=$(fingerprint "$backup")
[[ "$expected" =~ ^[0-9a-f]{64}$ && "$(fingerprint "$restored/recovered.p12")" == "$expected" ]]
printf '%s\n' "$expected"
