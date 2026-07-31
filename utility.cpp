#include "utility.h"

long long int get_ms()
{
    return duration_cast<milliseconds>(system_clock::now().time_since_epoch()).count();
}

void debug_tabs(int depth)
{
    for (int i = 0; i < depth; i++) cout << "|  ";
}

int bitset_to_int(const std::string& bits)
{
    int value = 0;
    for (char c : bits)
        value = (value << 1) | (c == '1');
    return value;
}