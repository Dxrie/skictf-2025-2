# Limitless
Author: Dxrie

---
## Flag
```
SKICTF{r0p_ch41n_w1th_f0rm4t_str1ng}
```

## Description
Idk why I name this challenge limitless but yea goodluck I let you guys input stuff multiple times this should be easy now.

Flag is in /app/flag.txt

## Hints
1. The binary is compiled with Full RELRO meaning there's no GOT overwrite, you're going to need to overwrite the stack values that holds the return address to trigger a ROP chain.