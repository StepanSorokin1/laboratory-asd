#pragma once
#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

typedef long long ll;
typedef vector<ll> vec;

bool has_common_two_pointers   (const vec& a, const vec& b);
bool has_common_binary_search  (const vec& a, const vec& b);
bool has_common_exponential    (const vec& a, const vec& b);
bool has_common_double_binary  (const vec& a, const vec& b);

int  run_tests();
void run_benchmark(const string& out_csv);

struct AlgoEntry {
    const char* name;
    bool (*fn)(const vec&, const vec&);
};

inline const AlgoEntry ALGOS[] = {
    {"two_pointers",  has_common_two_pointers},
    {"binary_search", has_common_binary_search},
    {"exponential",   has_common_exponential},
    {"double_binary", has_common_double_binary},
};
inline const int ALGO_COUNT = (int)(sizeof(ALGOS) / sizeof(ALGOS[0]));