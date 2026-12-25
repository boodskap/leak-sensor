#!/bin/sh
# Checks that need no hardware. Needs g++.
set -e
cd "$(dirname "$0")/.."
out=$(mktemp -d)
trap 'rm -rf "$out"' EXIT
g++ -std=c++11 -Wall -Wextra tests/test_leak_logic.cpp -o "$out/leak"
"$out/leak"
