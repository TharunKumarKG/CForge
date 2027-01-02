# CForge for students

Works in Linux, WSL and GitHub Codespaces. You need `gcc` and `make`.

## Install

```bash
git clone https://github.com/TharunKumarKG/CForge.git
cd CForge
./cforge list
./cforge install all        # or a single package or group: stack, ds, numpy
```

## First program

Save as `hello.c`:

```c
#include <stdio.h>
#include "cforge.h"

int main(void) {
    int n;
    unsigned long long result;
    if (ioReadInt("Number: ", &n) && n >= 0 && algoFactorial((unsigned)n, &result))
        printf("%d! = %llu\n", n, result);
    else
        printf("Choose a number from 0 to 20.\n");
    return 0;
}
```

Run it from the CForge folder:

```bash
./cforge run hello.c
```

## Packages

| Group | What you learn |
|---|---|
| `basic`, `algorithms` | input, sorting, primes, dynamic programming |
| `ds` | stacks, queues, trees, heaps, graphs |
| `math`, `numpy` | algebra, matrices, array maths |
| `stats` | statistics, distributions, regression, tests |
| `scipy` | roots, integration, equations, interpolation |
| `pandas` | tables and CSV files |

All functions are listed in [FUNCTIONS.md](../FUNCTIONS.md).
The `numpy`, `scipy` and `pandas` groups cover the basics, not everything in those Python libraries.
