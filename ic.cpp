#include <iostream>
#include <chrono>
#include <iomanip>
#include <ctime>
#include <thread>
#include <cstdlib>
using namespace std;

void showTime(string city, int offset) {
    // Get current time (UTC)
    auto now = chrono::system_clock::now();
    time_t t = chrono::system_clock::to_time_t(now);

    // Convert to UTC
    tm utc_tm = *gmtime(&t);

    // Add offset (in hours)
    utc_tm.tm_hour += offset;

    // Adjust for overflow/underflow
    mktime(&utc_tm);

    cout << setw(12) << left << city << " : "
         << put_time(&utc_tm, "%Y-%m-%d %H:%M:%S") << endl;
}

int main() {
    while (true) {
        // Clear screen (works on Windows & Linux/Mac)
        #ifdef _WIN32
            system("cls");
        #else
            system("clear");
        #endif

        cout << "======= International Clock =======" << endl;

        // Show different time zones
        showTime("UTC", 0);
        showTime("New York", -4);     // UTC-4
        showTime("London", 0);        // UTC
        showTime("Paris", 1);         // UTC+1
        showTime("Dubai", 4);         // UTC+4
        showTime("Dhaka", 6);         // UTC+6
        showTime("Tokyo", 9);         // UTC+9
        showTime("Sydney", 10);       // UTC+10

        cout << "==================================" << endl;

        // Wait 1 second before refreshing
        this_thread::sleep_for(chrono::seconds(1));
    }
    return 0;
}
