#include "algorithms.hpp"

int main(int argc, char** argv) {
    if (argc < 2) {
        cerr << "Usage: " << argv[0] << " --test | --bench\n";
        return 1;
    }
    string mode = argv[1];
    if (mode == "--test")  return run_tests();
    if (mode == "--bench") { run_benchmark("data/results.csv"); return 0; }
    cerr << "Unknown mode: " << mode << "\n";
    return 1;
}