# Microcheck
Author: Dxrie

---
## Flag
```
SKICTF{1s_th1s_r3_c0nfu$1ng_f0r_y0u?}
```

## Description
The flag is checked multiple times, are you skilled enough to analyze this binary?

## Hints
1. You can use a constraint solver like z3 to calculate the flag since the flag is checked piece by piece.

2. The program is using putchar to print the characters, check each function to see where the putchar ends.