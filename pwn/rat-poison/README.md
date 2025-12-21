# rat poison
Author: Dxrie

---
## Flag
```
SKICTF{u4f_th4t_l34d$_u_t0_rc3_8y_tc4ch3_p01s0n1ng}
```

## Description
Can you poison this challenge by modifying values and pointers in memory?

Flag is in /app/flag.txt

## Hints
1. Allocate just enough bytes so that it goes into the unsorted bin when freed and leaks main_arena to calculate the libc base address

2. Allocate 2 chunk to prevent chunk consolidation and free it to leak a libc address, then allocate another 2 chunk with a size suitable for the tcache