#ifndef COLORS_H
#define COLORS_H

#include <string>
using namespace std;
namespace Colors {
    const string Reset = "\033[0m";

    // Foreground colors
    const string Black = "\033[30m";
    const string Red = "\033[31m";
    const string Green = "\033[32m";
    const string Yellow = "\033[33m";
    const string Blue = "\033[34m";
    const string Magenta = "\033[35m";
    const string Cyan = "\033[36m";
    const string White = "\033[37m";

    // Bright foreground colors
    const string BrightBlack = "\033[90m";
    const string BrightRed = "\033[91m";
    const string BrightGreen = "\033[92m";
    const string BrightYellow = "\033[93m";
    const string BrightBlue = "\033[94m";
    const string BrightMagenta = "\033[95m";
    const string BrightCyan = "\033[96m";
    const string BrightWhite = "\033[97m";

    // Background colors
    const string BgBlack = "\033[40m";
    const string BgRed = "\033[41m";
    const string BgGreen = "\033[42m";
    const string BgYellow = "\033[43m";
    const string BgBlue = "\033[44m";
    const string BgMagenta = "\033[45m";
    const string BgCyan = "\033[46m";
    const string BgWhite = "\033[47m";

    // Bright background colors
    const string BgBrightBlack = "\033[100m";
    const string BgBrightRed = "\033[101m";
    const string BgBrightGreen = "\033[102m";
    const string BgBrightYellow = "\033[103m";
    const string BgBrightBlue = "\033[104m";
    const string BgBrightMagenta = "\033[105m";
    const string BgBrightCyan = "\033[106m";
    const string BgBrightWhite = "\033[107m";
}

#endif