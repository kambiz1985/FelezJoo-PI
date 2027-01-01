import re
src=open("final6/src/fj_search.c").read()
i=src.find("enum")
seg=src[max(0,i-2000):i]
for m in re.finditer(r"M_ABOUT|M_PASSWORD|M_N\b",seg):
    pass
