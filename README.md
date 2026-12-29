🔒 **Try File Locker online:** [https://hasaanology.github.io/file-cipher/]. Encrypt or decrypt files right in your browser, with no installation and no uploads.

# File Cipher

A small C++ command-line tool that scrambles and restores files with a password.

> **Warning:** this uses a Vigenère cipher, which is easy to break. It is a learning project. Do not use it to protect sensitive data.

## Features
- Works with text and binary files
- Password-based key
- Lets you choose input and output names
- Never overwrites an existing file
- Handles missing files and invalid menu choices

## Build and run
Requires a C++11 compiler.

```sh
g++ -std=c++11 src/main.cpp -o file-cipher
./file-cipher
```

On Windows, run `file-cipher.exe`. With `make` on Linux or macOS, `make test` also checks an encrypt and decrypt round trip.

## Example
```
Choose an option: 1
Input file: notes.txt
Output file: notes.enc
Password: mypassword
Done. Saved to 'notes.enc'.
```

To restore it, choose option 2 and enter the same password. A wrong password gives unreadable output without an error. The password is visible while you type it.

## Web app: File Locker
`docs/index.html` is a browser version that uses AES-256-GCM with a PBKDF2 password key, unlike the learning cipher in the C++ program. The two formats are not compatible. Files are processed on your device and are not uploaded. It has not had an independent security review.

