/*
 * Copyright 2024 whenwords contributors.
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions are met:
 *
 *   1. Redistributions of source code must retain the above copyright notice,
 *      this list of conditions and the following disclaimer.
 *   2. Redistributions in binary form must reproduce the above copyright
 *      notice, this list of conditions and the following disclaimer in the
 *      documentation and/or other materials provided with the distribution.
 *
 * THIS SOFTWARE IS PROVIDED "AS IS" AND ANY EXPRESS OR IMPLIED WARRANTIES,
 * INCLUDING, BUT NOT LIMITED TO, THE IMPLIED WARRANTIES OF MERCHANTABILITY AND
 * FITNESS FOR A PARTICULAR PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL THE
 * COPYRIGHT HOLDER OR CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT,
 * INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT
 * LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA,
 * OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF
 * LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING
 * NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE,
 * EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
 */

#include "whenwords.h"

#include <algorithm>
#include <cmath>
#include <ctime>
#include <regex>
#include <sstream>
#include <string>
#include <vector>

namespace whenwords {

// ─── Internal helpers ─────────────────────────────────────────────────────────

static long long round_half_up(double v)
{
    return static_cast<long long>(std::floor(v + 0.5));
}

static const char* month_names[] =
{
    "January", "February", "March",     "April",   "May",      "June",
    "July",    "August",   "September", "October", "November", "December"
};

static const char* weekday_names[] =
{
    "Sunday", "Monday", "Tuesday", "Wednesday", "Thursday", "Friday", "Saturday"
};

// UTF-8 encoding of U+2013 EN DASH
static const char EN_DASH[] = "\xe2\x80\x93";

static struct tm utc_tm(long long ts)
{
    time_t t = static_cast<time_t>(ts);
    struct tm result = {};
#ifdef _WIN32
    gmtime_s(&result, &t);
#else
    gmtime_r(&t, &result);
#endif
    return result;
}

// Returns the UTC calendar day number (floor(ts / 86400)).
static long long utc_day(long long ts)
{
    if (ts >= 0)
        return ts / 86400LL;
    return (ts - 86399LL) / 86400LL;   // floor for negative timestamps
}

static std::string trim(const std::string& s)
{
    const char* ws = " \t\n\r";
    size_t start = s.find_first_not_of(ws);
    if (start == std::string::npos)
        return "";
    size_t end = s.find_last_not_of(ws);
    return s.substr(start, end - start + 1);
}

static std::string to_lower(std::string s)
{
    std::transform(s.begin(), s.end(), s.begin(),
                   [](unsigned char c) { return static_cast<char>(std::tolower(c)); });
    return s;
}

// ─── timeago ─────────────────────────────────────────────────────────────────

std::string timeago(long long timestamp, long long reference)
{
    const long long diff     = reference - timestamp;
    const bool      is_future = diff < 0;
    const long long abs_diff  = is_future ? -diff : diff;

    std::string label;

    if (abs_diff < 45LL)
    {
        return "just now";
    }
    else if (abs_diff < 90LL)
    {
        label = "1 minute";
    }
    else if (abs_diff < 45LL * 60)
    {
        long long n = round_half_up(static_cast<double>(abs_diff) / 60.0);
        label = std::to_string(n) + (n == 1 ? " minute" : " minutes");
    }
    else if (abs_diff < 90LL * 60)
    {
        label = "1 hour";
    }
    else if (abs_diff < 22LL * 3600)
    {
        long long n = round_half_up(static_cast<double>(abs_diff) / 3600.0);
        label = std::to_string(n) + (n == 1 ? " hour" : " hours");
    }
    else if (abs_diff < 36LL * 3600)
    {
        label = "1 day";
    }
    else if (abs_diff < 26LL * 86400)
    {
        long long n = round_half_up(static_cast<double>(abs_diff) / 86400.0);
        label = std::to_string(n) + (n == 1 ? " day" : " days");
    }
    else if (abs_diff < 46LL * 86400)
    {
        label = "1 month";
    }
    else if (abs_diff < 320LL * 86400)
    {
        long long n = round_half_up(static_cast<double>(abs_diff) / (30.0 * 86400.0));
        label = std::to_string(n) + (n == 1 ? " month" : " months");
    }
    else if (abs_diff < 548LL * 86400)
    {
        label = "1 year";
    }
    else
    {
        long long n = round_half_up(static_cast<double>(abs_diff) / (365.0 * 86400.0));
        label = std::to_string(n) + (n == 1 ? " year" : " years");
    }

    return is_future ? "in " + label : label + " ago";
}

// ─── duration ────────────────────────────────────────────────────────────────

std::string duration(double seconds, DurationOptions opts)
{
    if (seconds < 0.0)
        throw std::invalid_argument("seconds must be non-negative");

    const long long total = static_cast<long long>(seconds);

    struct Unit
    {
        const char* singular;
        const char* plural_str;
        const char* compact_sym;
        long long   secs;
    };

    static const Unit units[] =
    {
        { "year",   "years",   "y",  31536000LL },
        { "month",  "months",  "mo",  2592000LL },
        { "day",    "days",    "d",     86400LL },
        { "hour",   "hours",   "h",      3600LL },
        { "minute", "minutes", "m",        60LL },
        { "second", "seconds", "s",         1LL },
    };

    static const int NUM_UNITS = static_cast<int>(sizeof(units) / sizeof(units[0]));

    if (total == 0)
        return opts.compact ? "0s" : "0 seconds";

    struct Part { long long count; int unit_idx; };

    std::vector<Part> parts;
    long long remaining = total;

    for (int i = 0; i < NUM_UNITS && static_cast<int>(parts.size()) < opts.max_units; ++i)
    {
        if (remaining < units[i].secs)
            continue;

        long long count = remaining / units[i].secs;
        remaining       = remaining % units[i].secs;
        parts.push_back({ count, i });
    }

    // Round the last displayed unit using the remainder of smaller units.
    if (!parts.empty() && remaining > 0)
    {
        Part& last  = parts.back();
        double frac = static_cast<double>(remaining) /
                      static_cast<double>(units[last.unit_idx].secs);
        last.count  = round_half_up(static_cast<double>(last.count) + frac);
    }

    std::string result;

    for (size_t i = 0; i < parts.size(); ++i)
    {
        if (i > 0)
            result += opts.compact ? " " : ", ";

        const Unit& u = units[parts[i].unit_idx];
        result += std::to_string(parts[i].count);

        if (opts.compact)
        {
            result += u.compact_sym;
        }
        else
        {
            result += ' ';
            result += (parts[i].count == 1 ? u.singular : u.plural_str);
        }
    }

    return result;
}

// ─── parse_duration ───────────────────────────────────────────────────────────

double parse_duration(const std::string& input)
{
    const std::string s = trim(input);

    if (s.empty())
        throw std::invalid_argument("duration string is empty");

    if (s[0] == '-')
        throw std::invalid_argument("duration must not be negative");

    // Colon notation: h:mm  or  h:mm:ss
    static const std::regex colon_re("^(\\d+):(\\d+)(?::(\\d+))?$");
    std::smatch colon_m;
    if (std::regex_match(s, colon_m, colon_re))
    {
        double hours   = std::stod(colon_m[1].str());
        double minutes = std::stod(colon_m[2].str());
        double secs    = colon_m[3].matched ? std::stod(colon_m[3].str()) : 0.0;
        return hours * 3600.0 + minutes * 60.0 + secs;
    }

    // Token-based: <number> <unit-alias>
    // Units ordered longest-match first to avoid "m" stealing from "min"/"minute".
    static const std::regex token_re(
        "(\\d+\\.?\\d*)\\s*"
        "(years?|yrs?|y"
        "|weeks?|wks?|w"
        "|days?|d"
        "|hours?|hrs?|h"
        "|minutes?|mins?|m"
        "|seconds?|secs?|s)",
        std::regex_constants::icase);

    double total = 0.0;
    bool   found = false;

    auto it  = std::sregex_iterator(s.begin(), s.end(), token_re);
    auto end = std::sregex_iterator();

    for (; it != end; ++it)
    {
        found = true;

        const double      value = std::stod((*it)[1].str());
        const std::string unit  = to_lower((*it)[2].str());

        if      (unit == "y"   || unit == "yr"     || unit == "yrs"    ||
                 unit == "year"|| unit == "years")
            total += value * 365.0 * 86400.0;
        else if (unit == "w"   || unit == "wk"     || unit == "wks"    ||
                 unit == "week"|| unit == "weeks")
            total += value * 7.0 * 86400.0;
        else if (unit == "d"   || unit == "day"    || unit == "days")
            total += value * 86400.0;
        else if (unit == "h"   || unit == "hr"     || unit == "hrs"    ||
                 unit == "hour"|| unit == "hours")
            total += value * 3600.0;
        else if (unit == "m"   || unit == "min"    || unit == "mins"   ||
                 unit == "minute" || unit == "minutes")
            total += value * 60.0;
        else    // seconds: s, sec, secs, second, seconds
            total += value;
    }

    if (!found)
        throw std::invalid_argument("no parseable duration units found in: " + input);

    return total;
}

// ─── human_date ───────────────────────────────────────────────────────────────

std::string human_date(long long timestamp, long long reference)
{
    const long long day_ts   = utc_day(timestamp);
    const long long day_ref  = utc_day(reference);
    const long long day_diff = day_ref - day_ts;   // positive → timestamp is in the past

    if (day_diff == 0)  return "Today";
    if (day_diff == 1)  return "Yesterday";
    if (day_diff == -1) return "Tomorrow";

    struct tm tm_ts = utc_tm(timestamp);

    if (day_diff >= 2 && day_diff <= 6)
        return std::string("Last ") + weekday_names[tm_ts.tm_wday];

    if (day_diff <= -2 && day_diff >= -6)
        return std::string("This ") + weekday_names[tm_ts.tm_wday];

    // 7+ days away: absolute date
    struct tm tm_ref = utc_tm(reference);

    std::string result = std::string(month_names[tm_ts.tm_mon]) + " " +
                         std::to_string(tm_ts.tm_mday);

    if (tm_ts.tm_year != tm_ref.tm_year)
        result += ", " + std::to_string(1900 + tm_ts.tm_year);

    return result;
}

// ─── date_range ───────────────────────────────────────────────────────────────

std::string date_range(long long start, long long end)
{
    if (start > end)
        std::swap(start, end);

    const struct tm s = utc_tm(start);
    const struct tm e = utc_tm(end);

    const bool same_day   = (s.tm_year == e.tm_year &&
                              s.tm_mon  == e.tm_mon  &&
                              s.tm_mday == e.tm_mday);
    const bool same_month = (s.tm_year == e.tm_year &&
                              s.tm_mon  == e.tm_mon);
    const bool same_year  = (s.tm_year == e.tm_year);

    const std::string sm = month_names[s.tm_mon];
    const std::string em = month_names[e.tm_mon];
    const std::string sy = std::to_string(1900 + s.tm_year);
    const std::string ey = std::to_string(1900 + e.tm_year);
    const std::string sd = std::to_string(s.tm_mday);
    const std::string ed = std::to_string(e.tm_mday);

    if (same_day)
    {
        // "March 5, 2024"
        return sm + " " + sd + ", " + sy;
    }

    if (same_month)
    {
        // "March 5–7, 2024"
        return sm + " " + sd + EN_DASH + ed + ", " + sy;
    }

    if (same_year)
    {
        // "March 5 – April 7, 2024"
        return sm + " " + sd + " " + EN_DASH + " " + em + " " + ed + ", " + sy;
    }

    // "December 28, 2024 – January 3, 2025"
    return sm + " " + sd + ", " + sy + " " + EN_DASH + " " + em + " " + ed + ", " + ey;
}

} // namespace whenwords
