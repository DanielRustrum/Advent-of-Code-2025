# Advent of Code – C++ Solutions

This repository contains my solutions to [**Advent of Code**](https://adventofcode.com/) written in **C++**.

Each day lives in its own folder (e.g. `day1/`, `day2/`, …), and each day has:

- `p1.cpp` – Part 1 solution
- `p2.cpp` – Part 2 solution

There is also a shared `utils/` folder for common helpers that can be reused across days.

A single `Makefile` in the repository root handles building and running each day/part.

---

## Project Structure

Example layout:
.
├── utils/
│   ├── foo.cpp
│   ├── foo.hpp
│   └── ...
├── day01/
│   ├── p1.cpp
│   └── p2.cpp
├── day02/
│   ├── p1.cpp
│   └── p2.cpp
└── Makefile
---

## Prerequisites

You’ll need:
* A C++ compiler that supports **C++23** (e.g. `g++` 13+, `clang++` recent)
* `make`

On most Linux distros:
```bash
sudo apt-get install build-essential
# or equivalent for your distro
```

---

## Building and Running
All commands are run from the **repository root** (where the `Makefile` is).

### Run a single day/part
```bash
make run day=<N> part=<P>
```

* `<N>` = day number / folder suffix (e.g. `1`, `2`, `10` or `01`, `02`, `10`)
* `<P>` = `1` or `2` (part 1 or part 2)

Examples:

```bash
# Day 1, Part 1 -> runs day1/p1.cpp
make run day=1 part=1

# Day 1, Part 2 -> runs day1/p2.cpp
make run day=1 part=2

# Day 10, Part 1 (if your folder is day10/)
make run day=10 part=1

# Zero-padded style (if your folder is day01/)
make run day=01 part=2
```

The compiled binaries are placed in the `bin/` directory (e.g. `bin/day1_p1`, `bin/day1_p2`, etc).
---

### Build
If you just want to compile without executing:
```bash
make build day=<N> part=<P>
```

Example:

```bash
make build day=5 part=2
```

This will create `bin/day5_p2` (or `bin/day05_p2` if you’re using zero-padded days), but won’t run it.

You can then run the binary manually:

```bash
./bin/day5_p2
```
---

### Run both parts for a day
There’s a convenience target to run **Part 1 and Part 2** back-to-back:

```bash
make day day=<N>
```

Example:

```bash
# Runs day3/p1.cpp then day3/p2.cpp
make day day=3
```

---

### Clean builds
To delete all compiled binaries:

```bash
make clean
```

This removes the `bin/` directory and everything inside it.

---

## Using the `utils` Folder
Common functions that are shared across multiple days live in `utils/`.

Example layout:

```text
utils/
├── input.cpp
├── input.hpp
└── math.hpp
```

You can include them in your day files like this:

```cpp
// day3/p1.cpp
#include <iostream>
#include "input.hpp"   // from utils/

int main() {
    auto lines = read_input("day3/input.txt");
    // ...
}
```

The `Makefile`:

* Compiles all `utils/*.cpp` into object files in `bin/`
* Links those objects into every day’s executable automatically
* Adds `utils/` to the include path (`-Iutils`), so `#include "foo.hpp"` just works

You don’t need to do anything special in the commands; just keep your helper `.hpp`/`.cpp` files under `utils/`.
---

## Default Make Usage Reminder

If you run plain `make` with no arguments, you’ll see a short usage summary:

```bash
make
```

This prints the available targets and examples for quick reference.