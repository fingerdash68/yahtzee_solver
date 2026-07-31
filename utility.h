#pragma once
#include <vector>
#include <algorithm>
#include <iostream>
#include <chrono>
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