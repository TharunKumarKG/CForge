<p align="center"><img src="cforgelogo.png" alt="CForge logo" width="240"></p> 

## CForge

A small C11 library of utility functions.

| Header | Contents |
|---|---|
| `cforge/array.h` | sorting, searching and totals for `int` arrays |
| `cforge/arraylist.h` | growable list of `double` |
| `cforge/statistics.h` | mean, variance, percentile, rank and more |
| `cforge/stack.h`, `queue.h`, `deque.h` | fixed-capacity containers of `int` |
| `cforge/hashset.h` | set of up to 101 `int` values |
| `cforge/strutil.h` | trim, case changes, join, replace |
| `cforge/matrix.h`, `matrixd.h` | integer and double matrices, eigen (2x2, 3x3) |
| `cforge/algebra.h` | quadratic and cubic roots |

## Build

```bash
git clone https://github.com/TharunKumarKG/CForge.git
cd CForge
make          # builds libcforge.a
make test
make demo
```

## Use

```c
#include "cforge.h"
```

```bash
cc -Iinclude app.c libcforge.a -lm
```

## License

MIT. See [LICENSE](LICENSE).

## Separate libraries

`make` also builds one library per module in `lib/`, for example:

```bash
cc -Iinclude app.c lib/libstack.a -o app
```

Add `-lm` for `libalgebra.a`, `libdistributions.a`, `libhypothesis.a`, `libregression.a`, `libnumeric.a`, `libdataframe.a`, `libstatistics.a`, `libmatrix.a` and `libmatrixd.a`.

## For students

Install packages with `./cforge install <name>`. See [Getting started](docs/GETTING_STARTED.md).

## Windows

With GCC (MinGW) installed, run `build.bat`, then `run.bat myapp.c`. `build.bat test` also runs the tests.

See the [function reference](FUNCTIONS.md).
