#include "SmartTime.h"

String SmartTime::twoDigits(int value)
{
    if (value < 10) return "0" + String(value);
    return String(value);
}

// constructor
SmartTime::SmartTime(long _gmtOffsetSec, int _daylightOffsetSec, String _server1, String _server2)
{
    gmtOffsetSec = _gmtOffsetSec;
    daylightOffsetSec = _daylightOffsetSec;
    server1 = _server1;
    server2 = _server2;
}

void SmartTime::sync()
{
    configTime(gmtOffsetSec, daylightOffsetSec, server1, server2);
}

time_t SmartTime::now()
{
    return time(nullptr);
}

String SmartTime::getFormattedTime(const String& format)
{
    time_t now = this->now();
    struct tm timeinfo;
    localtime_r(&now, &timeinfo);

    String out = format;

    out.replace("yyyy", String(1900 + timeinfo.tm_year));
    out.replace("yy", String((1900 + timeinfo.tm_year) % 100));

    out.replace("MM", twoDigits(timeinfo.tm_mon + 1));
    out.replace("dd", twoDigits(timeinfo.tm_mday));

    out.replace("hh", twoDigits(timeinfo.tm_hour));
    out.replace("mm", twoDigits(timeinfo.tm_min));
    out.replace("ss", twoDigits(timeinfo.tm_sec));

    return out;
}
