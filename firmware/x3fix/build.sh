#!/bin/sh
# Rebuild all x3fix HEX files and avr8js symbol maps from scratch.
set -eu
cd "$(dirname "$0")"
make clean
make all
