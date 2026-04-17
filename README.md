# whenwords for C++

Human-friendly time formatting and parsing, implemented in C++17.

A C++ port of [whenwords](https://github.com/dbreunig/whenwords) — a library that converts
timestamps to readable strings like "3 hours ago" and parses duration strings like "2h 30m"
into seconds.

Code organization and style follow [artemkin/z85](https://github.com/artemkin/z85).

---

## Features

- **`timeago`** — "5 hours ago", "in 3 days", "just now"
- **`duration`** — "1 hour, 30 minutes", compact "1h 30m", configurable max units
- **`parse_duration`** — parses "2h30m", "2.5 hours", "1:30:00", "2 hours and 30 minutes"
- **`human_date`** — "Today", "Yesterday", "Last Friday", "March 5", "January 1, 2023"
- **`date_range`** — "March 5–7, 2024", "January 1 – March 31, 2024"

All functions are pure — no side effects, no system clock access.  Timestamps are Unix seconds
(UTC).  All strings are UTF-8.

---

## Building

```sh
make test      # build and run all tests
make clean     # remove build artifacts
```

Requires a C++17 compiler (GCC 7+, Clang 5+, MSVC 2017+) and no external dependencies.

---

## Usage

Copy `src/whenwords.h` and `src/whenwords.cpp` into your project and compile them together
with your sources.

```cpp
#include "whenwords.h"

int64_t now  = 1704067200;   // 2024-01-01 00:00:00 UTC
int64_t past = 1703991600;   // 21 hours earlier

whenwords::timeago(past, now);           // → "21 hours ago"
whenwords::duration(5400);               // → "1 hour, 30 minutes"
whenwords::parse_duration("2h 30m");     // → 9000.0
whenwords::human_date(past, now);        // → "Yesterday"
whenwords::date_range(past, now);        // → "December 31, 2023 – January 1, 2024"
```

See [usage.md](usage.md) for the full API reference.

---

## Tests

Tests are generated from the language-agnostic `tests.yaml` in the
[whenwords specification](https://github.com/dbreunig/whenwords).
The test runner uses [lest](https://github.com/martinmoene/lest), a lightweight
header-only framework (included in `test/lest.hpp`).

```sh
make test
```

---

## License

BSD 2-Clause.
