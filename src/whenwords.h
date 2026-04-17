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
 *
 * C++ implementation of the whenwords specification v0.1.0
 * Original library: https://github.com/dbreunig/whenwords
 * Source repository: https://github.com/artemkin/z85  (code style reference)
 */

#pragma once

#include <string>
#include <stdexcept>

namespace whenwords {

/**
 * @brief Options for duration formatting.
 */
struct DurationOptions
{
    bool compact  = false;  /**< If true, use compact notation: "2h 34m" */
    int  max_units = 2;     /**< Maximum number of units to display (default 2) */
};

/**
 * @brief Returns a human-readable relative time string.
 *
 * @param timestamp  Unix timestamp (seconds) of the event
 * @param reference  Unix timestamp (seconds) of "now"
 * @return           String such as "3 hours ago" or "in 5 minutes"
 */
std::string timeago(long long timestamp, long long reference);

/**
 * @brief Formats a duration given in seconds.
 *
 * @param seconds  Non-negative number of seconds
 * @param opts     Formatting options (compact style, max units)
 * @return         String such as "1 hour, 30 minutes" or "1h 30m"
 * @throws std::invalid_argument if seconds is negative
 */
std::string duration(double seconds, DurationOptions opts = DurationOptions{});

/**
 * @brief Parses a human-written duration string into seconds.
 *
 * Accepts compact ("2h30m"), verbose ("2 hours 30 minutes"), decimal ("2.5h"),
 * colon notation ("2:30"), and mixed forms.
 *
 * @param input  Duration string
 * @return       Total seconds as a double
 * @throws std::invalid_argument on empty input, unrecognised format, or negative value
 */
double parse_duration(const std::string& input);

/**
 * @brief Returns a contextual date string relative to a reference date.
 *
 * @param timestamp  Unix timestamp of the date to describe
 * @param reference  Unix timestamp of "today"
 * @return           "Today", "Yesterday", "Last Friday", "March 5", etc.
 */
std::string human_date(long long timestamp, long long reference);

/**
 * @brief Formats a date range with smart abbreviation.
 *
 * @param start  Start Unix timestamp
 * @param end    End Unix timestamp (swapped with start if end < start)
 * @return       "March 5–7, 2024", "January 1 – March 31, 2024", etc.
 */
std::string date_range(long long start, long long end);

} // namespace whenwords
