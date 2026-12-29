#!/bin/sh
# Encrypts and decrypts a binary file, then checks that it is unchanged.
set -e
app="$(pwd)/file-cipher"
dir=$(mktemp -d)
cd "$dir"
head -c 5000 /dev/urandom > original
printf '1\noriginal\nlocked\nsecret key\n2\nlocked\nrestored\nsecret key\n3\n' | "$app" > /dev/null
cmp original restored
! cmp -s original locked
rm -rf "$dir"
echo "Test passed."
