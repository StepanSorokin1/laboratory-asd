#include "algorithms.hpp"
#include <random>
#include <string>

static bool has_common_naive(const vec& a, const vec& b) {
    for (ll x : a)
        for (ll y : b)
            if (x == y) return true;
    return false;
}


static int g_checks = 0;
static int g_errors = 0;

static void check_fixed(const string& case_name,
                        const vec& a, const vec& b, bool expected) {
    bool got_naive = has_common_naive(a, b);
    ++g_checks;
    if (got_naive != expected) {
        ++g_errors;
        cout << "FAIL case=\"" << case_name << "\" algorithm=naive"
             << " expected=" << (expected  ? "true" : "false")
             << " got="      << (got_naive ? "true" : "false") << "\n";
    }
    for (int k = 0; k < ALGO_COUNT; ++k) {
        bool got = ALGOS[k].fn(a, b);
        ++g_checks;
        if (got != expected) {
            ++g_errors;
            cout << "FAIL case=\"" << case_name << "\""
                 << " algorithm=" << ALGOS[k].name
                 << " expected="  << (expected ? "true" : "false")
                 << " got="       << (got      ? "true" : "false") << "\n";
        }
    }
}

static void check_random_case(const string& case_name,
                              const vec& a, const vec& b) {
    bool expected = has_common_naive(a, b);
    for (int k = 0; k < ALGO_COUNT; ++k) {
        bool got = ALGOS[k].fn(a, b);
        ++g_checks;
        if (got != expected) {
            ++g_errors;
            cout << "FAIL case=\"" << case_name << "\""
                 << " algorithm=" << ALGOS[k].name
                 << " expected="  << (expected ? "true" : "false")
                 << " got="       << (got      ? "true" : "false") << "\n";
        }
    }
}

static void check_random(int iters) {
    mt19937 rng(42);

    uniform_int_distribution<int> size_dist(0, 30);
    uniform_int_distribution<int> val_dist(-50, 50);

    for (int t = 0; t < iters; ++t) {
        int m = size_dist(rng);
        int n = size_dist(rng);

        vec a(m), b(n);
        for (auto& x : a) x = val_dist(rng);
        for (auto& y : b) y = val_dist(rng);
        sort(a.begin(), a.end());
        sort(b.begin(), b.end());

        check_random_case("random#" + to_string(t), a, b);
    }
}

int run_tests() {
    g_checks = 0;
    g_errors = 0;

    cout << "=== Fixed cases ===\n";

    check_fixed("empty/empty",          {},                 {},                 false);
    check_fixed("empty/[1,2,3]",        {},                 {1, 2, 3},          false);
    check_fixed("[1,2,3]/empty",        {1, 2, 3},          {},                 false);

    check_fixed("[1,2,3]/[3,4,5]",      {1, 2, 3},          {3, 4, 5},          true);
    check_fixed("[2,4,6]/[3,5,7]",      {2, 4, 6},          {3, 5, 7},          false);

    check_fixed("common_at_start",      {1, 2, 3, 4, 5},    {1},                true);
    check_fixed("common_at_middle",     {1, 2, 3, 4, 5},    {3},                true);
    check_fixed("common_at_end",        {1, 2, 3, 4, 5},    {5},                true);
    check_fixed("common_only_first",    {1},                {1, 2, 3},          true);

    check_fixed("dups_common",          {1, 1, 1},          {1},                true);
    check_fixed("dups_no_common",       {2, 2, 2},          {1, 3},             false);
    check_fixed("dups_many_common",     {1, 1, 2, 2, 3, 3}, {2, 2, 4, 4},       true);

    check_fixed("negatives_common",     {-5, -3, -1},       {-4, -3, 0},        true);
    check_fixed("negatives_no_common",  {-5, -3, -1},       {-6, -4, -2},       false);
    check_fixed("negatives_zero",       {-1, 0, 1},         {0},                true);

    check_fixed("nested_a_in_b",        {1, 2, 3, 4, 5},    {2, 4},             true);
    check_fixed("nested_b_in_a",        {2, 4},             {1, 2, 3, 4, 5},    true);
    check_fixed("identical",            {1, 2, 3},          {1, 2, 3},          true);

    check_fixed("interleaved_no_common",{1, 3, 5},          {2, 4, 6},          false);
    check_fixed("gaps_no_common",       {1, 2, 3, 10, 20},  {15, 25, 35},       false);

    check_fixed("single_not_equal",     {1},                {2},                false);
    check_fixed("single_equal",         {0},                {0},                true);

    check_fixed("a_below_b",            {1, 2, 3},          {10, 20, 30},       false);
    check_fixed("a_above_b",            {10, 20, 30},       {1, 2, 3},          false);

    cout << "=== Random cases ===\n";
    check_random(1000);

    cout << "\nChecks: " << g_checks
         << ", errors: " << g_errors << "\n";

    if (g_errors == 0) {
        cout << "ALL TESTS PASSED\n";
        return 0;
    }
    cout << "TESTS FAILED\n";
    return 1;
}