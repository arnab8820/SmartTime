#include <Arduino.h>
#include <time.h>
#include <functional>

class SmartTime
{
    private:
        using Callback = std::function<void(time_t now)>;

        long gmtOffsetSec;
        int daylightOffsetSec;
        String server1;
        String server2;

        Callback syncCallback;

        static String twoDigits(int value);

    public:
        SmartTime(long _gmtOffsetSec,
                int _daylightOffsetSec,
                String _server1 = "pool.ntp.org",
                String _server2 = "time.nist.gov");

        void sync();
        time_t now();
        String getFormattedTime(const String& format = "%Y-%m-%d %H:%M:%S");
};