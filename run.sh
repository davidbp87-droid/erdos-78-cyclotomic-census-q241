#!/bin/sh
set -e
cd "$(dirname "$0")"
gcc -O3 -o code/mcs code/mcs.c -lm
gcc -O3 -o code/verify2 code/verify2.c
nice -n 10 python3 code/verify.py
