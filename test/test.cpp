/*
 * Test suite for whenwords, generated from tests.yaml v0.1.0
 *
 * Uses the lest header-only test framework (same as artemkin/z85).
 * All test cases are sourced verbatim from the language-agnostic tests.yaml.
 */

#include "lest.hpp"
#include "whenwords.h"

using whenwords::timeago;
using whenwords::duration;
using whenwords::parse_duration;
using whenwords::human_date;
using whenwords::date_range;
using whenwords::DurationOptions;

// ─── helpers ─────────────────────────────────────────────────────────────────

static DurationOptions compact_opts()
{
    DurationOptions o;
    o.compact = true;
    return o;
}

static DurationOptions max_units_opts(int n)
{
    DurationOptions o;
    o.max_units = n;
    return o;
}

static DurationOptions compact_max_opts(int n)
{
    DurationOptions o;
    o.compact   = true;
    o.max_units = n;
    return o;
}

// ─── Test specification ───────────────────────────────────────────────────────

const lest::test specification[] =
{
    // ── timeago ──────────────────────────────────────────────────────────────

    { "timeago: just now - identical timestamps", []
    {
        EXPECT( timeago(1704067200, 1704067200) == "just now" );
    }},

    { "timeago: just now - 30 seconds ago", []
    {
        EXPECT( timeago(1704067170, 1704067200) == "just now" );
    }},

    { "timeago: just now - 44 seconds ago", []
    {
        EXPECT( timeago(1704067156, 1704067200) == "just now" );
    }},

    { "timeago: 1 minute ago - 45 seconds", []
    {
        EXPECT( timeago(1704067155, 1704067200) == "1 minute ago" );
    }},

    { "timeago: 1 minute ago - 89 seconds", []
    {
        EXPECT( timeago(1704067111, 1704067200) == "1 minute ago" );
    }},

    { "timeago: 2 minutes ago - 90 seconds", []
    {
        EXPECT( timeago(1704067110, 1704067200) == "2 minutes ago" );
    }},

    { "timeago: 30 minutes ago", []
    {
        EXPECT( timeago(1704065400, 1704067200) == "30 minutes ago" );
    }},

    { "timeago: 44 minutes ago", []
    {
        EXPECT( timeago(1704064560, 1704067200) == "44 minutes ago" );
    }},

    { "timeago: 1 hour ago - 45 minutes", []
    {
        EXPECT( timeago(1704064500, 1704067200) == "1 hour ago" );
    }},

    { "timeago: 1 hour ago - 89 minutes", []
    {
        EXPECT( timeago(1704061860, 1704067200) == "1 hour ago" );
    }},

    { "timeago: 2 hours ago - 90 minutes", []
    {
        EXPECT( timeago(1704061800, 1704067200) == "2 hours ago" );
    }},

    { "timeago: 5 hours ago", []
    {
        EXPECT( timeago(1704049200, 1704067200) == "5 hours ago" );
    }},

    { "timeago: 21 hours ago", []
    {
        EXPECT( timeago(1703991600, 1704067200) == "21 hours ago" );
    }},

    { "timeago: 1 day ago - 22 hours", []
    {
        EXPECT( timeago(1703988000, 1704067200) == "1 day ago" );
    }},

    { "timeago: 1 day ago - 35 hours", []
    {
        EXPECT( timeago(1703941200, 1704067200) == "1 day ago" );
    }},

    { "timeago: 2 days ago - 36 hours", []
    {
        EXPECT( timeago(1703937600, 1704067200) == "2 days ago" );
    }},

    { "timeago: 7 days ago", []
    {
        EXPECT( timeago(1703462400, 1704067200) == "7 days ago" );
    }},

    { "timeago: 25 days ago", []
    {
        EXPECT( timeago(1701907200, 1704067200) == "25 days ago" );
    }},

    { "timeago: 1 month ago - 26 days", []
    {
        EXPECT( timeago(1701820800, 1704067200) == "1 month ago" );
    }},

    { "timeago: 1 month ago - 45 days", []
    {
        EXPECT( timeago(1700179200, 1704067200) == "1 month ago" );
    }},

    { "timeago: 2 months ago - 46 days", []
    {
        EXPECT( timeago(1700092800, 1704067200) == "2 months ago" );
    }},

    { "timeago: 6 months ago", []
    {
        EXPECT( timeago(1688169600, 1704067200) == "6 months ago" );
    }},

    { "timeago: 11 months ago - 319 days", []
    {
        EXPECT( timeago(1676505600, 1704067200) == "11 months ago" );
    }},

    { "timeago: 1 year ago - 320 days", []
    {
        EXPECT( timeago(1676419200, 1704067200) == "1 year ago" );
    }},

    { "timeago: 1 year ago - 547 days", []
    {
        EXPECT( timeago(1656806400, 1704067200) == "1 year ago" );
    }},

    { "timeago: 2 years ago - 548 days", []
    {
        EXPECT( timeago(1656720000, 1704067200) == "2 years ago" );
    }},

    { "timeago: 5 years ago", []
    {
        EXPECT( timeago(1546300800, 1704067200) == "5 years ago" );
    }},

    { "timeago: future - in just now (30 seconds)", []
    {
        EXPECT( timeago(1704067230, 1704067200) == "just now" );
    }},

    { "timeago: future - in 1 minute", []
    {
        EXPECT( timeago(1704067260, 1704067200) == "in 1 minute" );
    }},

    { "timeago: future - in 5 minutes", []
    {
        EXPECT( timeago(1704067500, 1704067200) == "in 5 minutes" );
    }},

    { "timeago: future - in 1 hour", []
    {
        EXPECT( timeago(1704070200, 1704067200) == "in 1 hour" );
    }},

    { "timeago: future - in 3 hours", []
    {
        EXPECT( timeago(1704078000, 1704067200) == "in 3 hours" );
    }},

    { "timeago: future - in 1 day", []
    {
        EXPECT( timeago(1704150000, 1704067200) == "in 1 day" );
    }},

    { "timeago: future - in 2 days", []
    {
        EXPECT( timeago(1704240000, 1704067200) == "in 2 days" );
    }},

    { "timeago: future - in 1 month", []
    {
        EXPECT( timeago(1706745600, 1704067200) == "in 1 month" );
    }},

    { "timeago: future - in 1 year", []
    {
        EXPECT( timeago(1735689600, 1704067200) == "in 1 year" );
    }},

    // ── duration ─────────────────────────────────────────────────────────────

    { "duration: zero seconds", []
    {
        EXPECT( duration(0) == "0 seconds" );
    }},

    { "duration: 1 second", []
    {
        EXPECT( duration(1) == "1 second" );
    }},

    { "duration: 45 seconds", []
    {
        EXPECT( duration(45) == "45 seconds" );
    }},

    { "duration: 1 minute", []
    {
        EXPECT( duration(60) == "1 minute" );
    }},

    { "duration: 1 minute 30 seconds", []
    {
        EXPECT( duration(90) == "1 minute, 30 seconds" );
    }},

    { "duration: 2 minutes", []
    {
        EXPECT( duration(120) == "2 minutes" );
    }},

    { "duration: 1 hour", []
    {
        EXPECT( duration(3600) == "1 hour" );
    }},

    { "duration: 1 hour 1 minute", []
    {
        EXPECT( duration(3661) == "1 hour, 1 minute" );
    }},

    { "duration: 1 hour 30 minutes", []
    {
        EXPECT( duration(5400) == "1 hour, 30 minutes" );
    }},

    { "duration: 2 hours 30 minutes", []
    {
        EXPECT( duration(9000) == "2 hours, 30 minutes" );
    }},

    { "duration: 1 day", []
    {
        EXPECT( duration(86400) == "1 day" );
    }},

    { "duration: 1 day 2 hours", []
    {
        EXPECT( duration(93600) == "1 day, 2 hours" );
    }},

    { "duration: 7 days", []
    {
        EXPECT( duration(604800) == "7 days" );
    }},

    { "duration: 1 month (30 days)", []
    {
        EXPECT( duration(2592000) == "1 month" );
    }},

    { "duration: 1 year (365 days)", []
    {
        EXPECT( duration(31536000) == "1 year" );
    }},

    { "duration: 1 year 2 months", []
    {
        EXPECT( duration(36720000) == "1 year, 2 months" );
    }},

    { "duration: compact - 1h 1m", []
    {
        EXPECT( duration(3661, compact_opts()) == "1h 1m" );
    }},

    { "duration: compact - 2h 30m", []
    {
        EXPECT( duration(9000, compact_opts()) == "2h 30m" );
    }},

    { "duration: compact - 1d 2h", []
    {
        EXPECT( duration(93600, compact_opts()) == "1d 2h" );
    }},

    { "duration: compact - 45s", []
    {
        EXPECT( duration(45, compact_opts()) == "45s" );
    }},

    { "duration: compact - 0s", []
    {
        EXPECT( duration(0, compact_opts()) == "0s" );
    }},

    { "duration: max_units 1 - hours only", []
    {
        EXPECT( duration(3661, max_units_opts(1)) == "1 hour" );
    }},

    { "duration: max_units 1 - days only", []
    {
        EXPECT( duration(93600, max_units_opts(1)) == "1 day" );
    }},

    { "duration: max_units 3", []
    {
        EXPECT( duration(93661, max_units_opts(3)) == "1 day, 2 hours, 1 minute" );
    }},

    { "duration: compact max_units 1", []
    {
        EXPECT( duration(9000, compact_max_opts(1)) == "3h" );
    }},

    { "duration: error - negative seconds", []
    {
        EXPECT_THROWS( duration(-100) );
    }},

    // ── parse_duration ────────────────────────────────────────────────────────

    { "parse_duration: compact hours minutes", []
    {
        EXPECT( parse_duration("2h30m") == 9000.0 );
    }},

    { "parse_duration: compact with space", []
    {
        EXPECT( parse_duration("2h 30m") == 9000.0 );
    }},

    { "parse_duration: compact with comma", []
    {
        EXPECT( parse_duration("2h, 30m") == 9000.0 );
    }},

    { "parse_duration: verbose", []
    {
        EXPECT( parse_duration("2 hours 30 minutes") == 9000.0 );
    }},

    { "parse_duration: verbose with and", []
    {
        EXPECT( parse_duration("2 hours and 30 minutes") == 9000.0 );
    }},

    { "parse_duration: verbose with comma and", []
    {
        EXPECT( parse_duration("2 hours, and 30 minutes") == 9000.0 );
    }},

    { "parse_duration: decimal hours", []
    {
        EXPECT( parse_duration("2.5 hours") == 9000.0 );
    }},

    { "parse_duration: decimal compact", []
    {
        EXPECT( parse_duration("1.5h") == 5400.0 );
    }},

    { "parse_duration: single unit minutes verbose", []
    {
        EXPECT( parse_duration("90 minutes") == 5400.0 );
    }},

    { "parse_duration: single unit minutes compact", []
    {
        EXPECT( parse_duration("90m") == 5400.0 );
    }},

    { "parse_duration: single unit min", []
    {
        EXPECT( parse_duration("90min") == 5400.0 );
    }},

    { "parse_duration: colon notation h:mm", []
    {
        EXPECT( parse_duration("2:30") == 9000.0 );
    }},

    { "parse_duration: colon notation h:mm:ss", []
    {
        EXPECT( parse_duration("1:30:00") == 5400.0 );
    }},

    { "parse_duration: colon notation with seconds", []
    {
        EXPECT( parse_duration("0:05:30") == 330.0 );
    }},

    { "parse_duration: days verbose", []
    {
        EXPECT( parse_duration("2 days") == 172800.0 );
    }},

    { "parse_duration: days compact", []
    {
        EXPECT( parse_duration("2d") == 172800.0 );
    }},

    { "parse_duration: weeks verbose", []
    {
        EXPECT( parse_duration("1 week") == 604800.0 );
    }},

    { "parse_duration: weeks compact", []
    {
        EXPECT( parse_duration("1w") == 604800.0 );
    }},

    { "parse_duration: mixed verbose", []
    {
        EXPECT( parse_duration("1 day, 2 hours, and 30 minutes") == 95400.0 );
    }},

    { "parse_duration: mixed compact", []
    {
        EXPECT( parse_duration("1d 2h 30m") == 95400.0 );
    }},

    { "parse_duration: seconds only verbose", []
    {
        EXPECT( parse_duration("45 seconds") == 45.0 );
    }},

    { "parse_duration: seconds compact s", []
    {
        EXPECT( parse_duration("45s") == 45.0 );
    }},

    { "parse_duration: seconds compact sec", []
    {
        EXPECT( parse_duration("45sec") == 45.0 );
    }},

    { "parse_duration: hours hr", []
    {
        EXPECT( parse_duration("2hr") == 7200.0 );
    }},

    { "parse_duration: hours hrs", []
    {
        EXPECT( parse_duration("2hrs") == 7200.0 );
    }},

    { "parse_duration: minutes mins", []
    {
        EXPECT( parse_duration("30mins") == 1800.0 );
    }},

    { "parse_duration: case insensitive", []
    {
        EXPECT( parse_duration("2H 30M") == 9000.0 );
    }},

    { "parse_duration: whitespace tolerance", []
    {
        EXPECT( parse_duration("  2 hours   30 minutes  ") == 9000.0 );
    }},

    { "parse_duration: error - empty string", []
    {
        EXPECT_THROWS( parse_duration("") );
    }},

    { "parse_duration: error - no units", []
    {
        EXPECT_THROWS( parse_duration("hello world") );
    }},

    { "parse_duration: error - negative", []
    {
        EXPECT_THROWS( parse_duration("-5 hours") );
    }},

    { "parse_duration: error - just number", []
    {
        EXPECT_THROWS( parse_duration("42") );
    }},

    // ── human_date ────────────────────────────────────────────────────────────
    // Reference: 2024-01-15 00:00:00 UTC (Monday) = 1705276800

    { "human_date: today", []
    {
        EXPECT( human_date(1705276800, 1705276800) == "Today" );
    }},

    { "human_date: today - same day different time", []
    {
        EXPECT( human_date(1705320000, 1705276800) == "Today" );
    }},

    { "human_date: yesterday", []
    {
        EXPECT( human_date(1705190400, 1705276800) == "Yesterday" );
    }},

    { "human_date: tomorrow", []
    {
        EXPECT( human_date(1705363200, 1705276800) == "Tomorrow" );
    }},

    { "human_date: last Sunday (1 day before Monday)", []
    {
        EXPECT( human_date(1705190400, 1705276800) == "Yesterday" );
    }},

    { "human_date: last Saturday (2 days ago)", []
    {
        EXPECT( human_date(1705104000, 1705276800) == "Last Saturday" );
    }},

    { "human_date: last Friday (3 days ago)", []
    {
        EXPECT( human_date(1705017600, 1705276800) == "Last Friday" );
    }},

    { "human_date: last Thursday (4 days ago)", []
    {
        EXPECT( human_date(1704931200, 1705276800) == "Last Thursday" );
    }},

    { "human_date: last Wednesday (5 days ago)", []
    {
        EXPECT( human_date(1704844800, 1705276800) == "Last Wednesday" );
    }},

    { "human_date: last Tuesday (6 days ago)", []
    {
        EXPECT( human_date(1704758400, 1705276800) == "Last Tuesday" );
    }},

    { "human_date: last Monday (7 days ago) - becomes date", []
    {
        EXPECT( human_date(1704672000, 1705276800) == "January 8" );
    }},

    { "human_date: this Tuesday (1 day future)", []
    {
        EXPECT( human_date(1705363200, 1705276800) == "Tomorrow" );
    }},

    { "human_date: this Wednesday (2 days future)", []
    {
        EXPECT( human_date(1705449600, 1705276800) == "This Wednesday" );
    }},

    { "human_date: this Thursday (3 days future)", []
    {
        EXPECT( human_date(1705536000, 1705276800) == "This Thursday" );
    }},

    { "human_date: this Sunday (6 days future)", []
    {
        EXPECT( human_date(1705795200, 1705276800) == "This Sunday" );
    }},

    { "human_date: next Monday (7 days future) - becomes date", []
    {
        EXPECT( human_date(1705881600, 1705276800) == "January 22" );
    }},

    { "human_date: same year different month", []
    {
        EXPECT( human_date(1709251200, 1705276800) == "March 1" );
    }},

    { "human_date: same year end of year", []
    {
        EXPECT( human_date(1735603200, 1705276800) == "December 31" );
    }},

    { "human_date: previous year", []
    {
        EXPECT( human_date(1672531200, 1705276800) == "January 1, 2023" );
    }},

    { "human_date: next year", []
    {
        EXPECT( human_date(1736121600, 1705276800) == "January 6, 2025" );
    }},

    // ── date_range ────────────────────────────────────────────────────────────

    { "date_range: same day", []
    {
        EXPECT( date_range(1705276800, 1705276800) == "January 15, 2024" );
    }},

    { "date_range: same day different times", []
    {
        EXPECT( date_range(1705276800, 1705320000) == "January 15, 2024" );
    }},

    { "date_range: consecutive days same month", []
    {
        EXPECT( date_range(1705276800, 1705363200) == "January 15\xe2\x80\x93" "16, 2024" );
    }},

    { "date_range: same month range", []
    {
        EXPECT( date_range(1705276800, 1705881600) == "January 15\xe2\x80\x93" "22, 2024" );
    }},

    { "date_range: same year different months", []
    {
        EXPECT( date_range(1705276800, 1707955200) == "January 15 \xe2\x80\x93 February 15, 2024" );
    }},

    { "date_range: different years", []
    {
        EXPECT( date_range(1703721600, 1705276800) == "December 28, 2023 \xe2\x80\x93 January 15, 2024" );
    }},

    { "date_range: full year span", []
    {
        EXPECT( date_range(1704067200, 1735603200) == "January 1 \xe2\x80\x93 December 31, 2024" );
    }},

    { "date_range: swapped inputs - should auto-correct", []
    {
        EXPECT( date_range(1705881600, 1705276800) == "January 15\xe2\x80\x93" "22, 2024" );
    }},

    { "date_range: multi-year span", []
    {
        EXPECT( date_range(1672531200, 1735689600) == "January 1, 2023 \xe2\x80\x93 January 1, 2025" );
    }},
};

int main()
{
    return lest::run( specification );
}
