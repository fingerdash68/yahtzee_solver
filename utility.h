#pragma once
#include <vector>
#include <map>
#include <algorithm>
#include <iostream>
#include <chrono>
#include <cmath>
using namespace std;
using namespace std::chrono;

long long int get_ms();
void debug_tabs(int depth);
int bitset_to_int(const std::string& bits);

template <typename T>
ostream& operator<<(ostream &ost, const vector<T> &tab)
{
    for (T v : tab) ost << v << " ";
    return ost;
}

template <typename T, typename S>
ostream& operator<<(ostream &ost, const map<T, S> &m)
{
    for (const auto& [key, value] : m)
    {
        ost << key << " => " << value << endl;
    }
    return ost;
}

template <typename T>
ostream& operator<<(ostream &ost, const map<T, int> &m)
{
    int total = 0, sum = 0;
    for (const auto& [key, value] : m) total += value;
    for (const auto& [key, value] : m)
    {
        sum += value;
        ost << key << " => " << value << " (cum." << sum << ", " << round(1000.0*sum/total)/10.0 << "%)" << endl;
    }
    return ost;
}

template <typename T>
bool operator==(const vector<T> &A, const vector<T> &B)
{
    if (A.size() != B.size()) return false;
    for (int i = 0; i < A.size(); i++)
    {
        if (A[i] != B[i]) return false;
    }
    return true;
}

template <typename T>
bool operator<(const vector<T> &A, const vector<T> &B)
{
    for (int i = 0; i < min(A.size(), B.size()); i++)
    {
        if (A[i] != B[i]) return A[i] < B[i];
    }
    return A.size() < B.size();
}