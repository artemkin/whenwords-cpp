# whenwords for C++

Human-friendly time formatting and parsing.

## Installation

Copy two files into your project:

```
src/whenwords.h
src/whenwords.cpp
```

Compile `whenwords.cpp` alongside your sources with `-std=c++17`.

```sh
g++ -std=c++17 -I path/to/whenwords/src yourapp.cpp whenwords.cpp -o yourapp
```

## Quick start

```cpp
#include "whenwords.h"
#include <iostream>

int main()
{
    long long now  = 1704067200;   // 2024-01-01 00:00:00 UTC
    long long then = 1703991600;   // 21 hours earlier

    std::cout << whenwords::timeago(then, now)       << "\n";  // 21 hours ago
    std::cout << whenwords::duration(5400)           << "\n";  // 1 hour, 30 minutes
    std::cout << whenwords::parse_duration("2h 30m") << "\n";  // 9000
    std::cout << whenwords::human_date(then, now)    << "\n";  // Yesterday
    std::cout << whenwords::date_range(then, now)    << "\n";  // December 31, 2023 – January 1, 2024
}
```

## Functions

### `timeago(timestamp, reference) → string`

```cpp
std::string whenwords::timeago(long long timestamp, long long reference);
```

Returns a human-readable relative time string.

| `reference - timestamp` | Output |
|-------------------------|--------|
| 0–44 s | "just now" |
| 45–89 s | "1 minute ago" |
| 90 s–44 min | "{n} minutes ago" |
| 45–89 min | "1 hour ago" |
| 90 min–21 h | "{n} hours ago" |
| 22–35 h | "1 day ago" |
| 36 h–25 d | "{n} days ago" |
| 26–45 d | "1 month ago" |
| 46–319 d | "{n} months ago" |
| 320–547 d | "1 year ago" |
| 548+ d | "{n} years ago" |

Future timestamps produce "in {n} {unit}".

```cpp
timeago(1704067110, 1704067200)  // → "2 minutes ago"
timeago(1704078000, 1704067200)  // → "in 3 hours"
```

---

### `duration(seconds, opts?) → string`

```cpp
std::string whenwords::duration(double seconds,
                                whenwords::DurationOptions opts = {});
```

Formats a non-negative number of seconds as a human-readable duration.

`DurationOptions` fields:

| Field | Type | Default | Description |
|-------|------|---------|-------------|
| `compact` | `bool` | `false` | Use compact notation ("2h 30m") |
| `max_units` | `int` | `2` | Maximum units to display |

```cpp
duration(3661)                           // → "1 hour, 1 minute"
duration(3661, {.compact=true})          // → "1h 1m"
duration(3661, {.max_units=1})           // → "1 hour"
duration(0)                              // → "0 seconds"
```

Throws `std::invalid_argument` for negative input.

---

### `parse_duration(string) → double`

```cpp
double whenwords::parse_duration(const std::string& input);
```

Parses a human-written duration string and returns the total number of seconds.

Accepted formats:

```
"2h30m"                          compact
"2h 30m"  /  "2h, 30m"          compact with separators
"2 hours 30 minutes"             verbose
"2 hours and 30 minutes"         verbose with "and"
"2.5 hours"  /  "1.5h"          decimal
"90m"  /  "90min"  /  "90 mins"  single unit
"2:30"                           h:mm  (colon notation)
"1:30:00"                        h:mm:ss
"1d 2h 30m"                      mixed
```

Unit aliases: `s sec secs second seconds` · `m min mins minute minutes` ·
`h hr hrs hour hours` · `d day days` · `w wk wks week weeks`  
Input is case-insensitive and whitespace-tolerant.

Throws `std::invalid_argument` for empty strings, unrecognised formats, or negative values.

---

### `human_date(timestamp, reference) → string`

```cpp
std::string whenwords::human_date(long long timestamp, long long reference);
```

Returns a contextual date string relative to `reference` (UTC calendar days).

| Relationship | Output |
|--------------|--------|
| Same day | "Today" |
| 1 day ago | "Yesterday" |
| 1 day ahead | "Tomorrow" |
| 2–6 days ago | "Last {Weekday}" |
| 2–6 days ahead | "This {Weekday}" |
| Same year | "March 5" |
| Different year | "March 5, 2023" |

```cpp
human_date(1705190400, 1705276800)  // → "Yesterday"
human_date(1705449600, 1705276800)  // → "This Wednesday"
human_date(1672531200, 1705276800)  // → "January 1, 2023"
```

---

### `date_range(start, end) → string`

```cpp
std::string whenwords::date_range(long long start, long long end);
```

Formats a date range with smart abbreviation.  If `start > end` they are swapped.

| Condition | Output |
|-----------|--------|
| Same day | "March 5, 2024" |
| Same month | "March 5–7, 2024" |
| Same year | "March 5 – April 7, 2024" |
| Different years | "December 28, 2024 – January 3, 2025" |

Range separators use the Unicode EN DASH (U+2013, UTF-8: `\xe2\x80\x93`).

---

## Error handling

All error conditions throw `std::invalid_argument`:

```cpp
try {
    auto secs = whenwords::parse_duration("not a duration");
} catch (const std::invalid_argument& e) {
    std::cerr << e.what() << "\n";
}
```

## Accepted types

All timestamp parameters are `long long` Unix seconds (UTC).  Convert from other types:

```cpp
#include <chrono>
auto now_tp = std::chrono::system_clock::now();
long long now_ts = std::chrono::duration_cast<std::chrono::seconds>(
    now_tp.time_since_epoch()).count();
whenwords::timeago(event_ts, now_ts);
```
