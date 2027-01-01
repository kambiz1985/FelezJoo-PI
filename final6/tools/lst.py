#!/usr/bin/env python3
"""lst.py -- print a byte-address range of the oracle annotated listing.

Usage:  python3 final6/tools/lst.py 0x1bfe 0x1f60
The listing lines look like:  "    1bf2:\t<bytes>\t<mnemonic>\t<operands>\t; comment"
"""
import re
import sys

LST = "/home/user/FelezJoo-PI/firmware/x3clone/x3_reference/x3_annotated.lst"
PAT = re.compile(r"^\s*([0-9a-f]{4}):\t")


def main() -> None:
    lo = int(sys.argv[1], 0)
    hi = int(sys.argv[2], 0)
    for line in open(LST, encoding="utf-8", errors="replace"):
        m = PAT.match(line)
        if not m:
            continue
        a = int(m.group(1), 16)
        if lo <= a < hi:
            sys.stdout.write(line.expandtabs(8).rstrip() + "\n")


if __name__ == "__main__":
    main()
