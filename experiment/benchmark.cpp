#include "algorithms.hpp"
#include <chrono>
#include <fstream>
#include <filesystem>

static const ll SENTINEL = 1000000000000000LL;

static vec make_evens(size_t n) {
    vec v; v.reserve(n);
    for (size_t i = 0; i < n; ++i) v.push_back(2LL * (ll)i);
    return v;
}

static vec make_odds(size_t n) {
    vec v; v.reserve(n);
    for (size_t i = 0; i < n; ++i) v.push_back(2LL * (ll)i + 1);
    return v;
}

static void make_data(const string& scenario, size_t M, size_t N, vec& a, vec& b) {
    a = make_evens(M);
    b = make_odds(N);
    if (scenario == "common_at_end") {
        a.push_back(SENTINEL);
        b.push_back(SENTINEL);
    }
}

static long long time_once(bool (*fn)(const vec&, const vec&),
                           const vec& a, const vec& b) {
    auto t0 = chrono::high_resolution_clock::now();
    bool r  = fn(a, b);
    auto t1 = chrono::high_resolution_clock::now();
    (void)r;
    return chrono::duration_cast<chrono::nanoseconds>(t1 - t0).count();
}

static long long bench(bool (*fn)(const vec&, const vec&),
                       const vec& a, const vec& b,
                       int min_repeats, long long target_total_ns,
                       int max_repeats, int& repeats_used) {
    fn(a, b);

    long long best  = LLONG_MAX;
    long long total = 0;
    int count = 0;
    while (count < max_repeats) {
        long long t = time_once(fn, a, b);
        if (t < best) best = t;
        total += t;
        ++count;
        if (count >= min_repeats and total >= target_total_ns) break;
    }
    repeats_used = count;
    return best;
}

void run_benchmark(const string& out_csv) {
    filesystem::create_directories("data");

    ofstream out(out_csv);
    if (!out) {
        cerr << "ERROR: cannot open " << out_csv << " for writing\n";
        return;
    }
    out << "algorithm,M,N,scenario,repeats,time_ns\n";

    const string scenarios[] = { "no_common", "common_at_end" };

    struct Pair { size_t M, N; };
    vector<Pair> pairs;
    for (size_t m : { 100UL, 1000UL, 10000UL, 100000UL, 1000000UL })
        pairs.push_back({m, m});
    for (size_t m : { 100UL, 1000UL, 10000UL, 100000UL })
        pairs.push_back({m, m * 10});
    for (size_t m : { 100UL, 1000UL, 10000UL })
        pairs.push_back({m, m * 100});

    int total_rows = 0;
    for (const auto& pr : pairs) {
        for (const string& scenario : scenarios) {
            vec a, b;
            make_data(scenario, pr.M, pr.N, a, b);

            bool expected = (scenario == "common_at_end");
            for (int k = 0; k < ALGO_COUNT; ++k) {
                bool got = ALGOS[k].fn(a, b);
                if (got != expected) {
                    cerr << "WARNING: " << ALGOS[k].name
                         << " on " << scenario
                         << " (M=" << a.size() << ", N=" << b.size()
                         << ") returned " << (got ? "true" : "false")
                         << ", expected " << (expected ? "true" : "false")
                         << "\n";
                }
            }

            for (int k = 0; k < ALGO_COUNT; ++k) {
                int repeats = 0;
                long long best_ns = bench(
                    ALGOS[k].fn, a, b, 5, 10'000'000LL, 1000,
                    repeats);

                out << ALGOS[k].name << ","
                    << a.size() << ","
                    << b.size() << ","
                    << scenario << ","
                    << repeats << ","
                    << best_ns << "\n";
                ++total_rows;
            }

            cout << "scenario=" << scenario
                 << " M=" << pr.M << " N=" << pr.N
                 << " done\n";
        }
    }

    cout << "\nWrote " << total_rows << " rows to " << out_csv << "\n";
}