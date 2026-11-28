#include "algorithms.hpp"

bool has_common_two_pointers(const vec& a, const vec& b) {
    size_t i = 0, j = 0;
    while (i < a.size() and j < b.size()) {
        if (a[i] == b[j]) return true;
        if (a[i] < b[j]) ++i;
        else             ++j;
    }
    return false;
}


bool has_common_binary_search(const vec& a, const vec& b) {
    const vec& small = (a.size() <= b.size()) ? a : b;
    const vec& large = (a.size() <= b.size()) ? b : a;
    for (ll x : small) {
        if (binary_search(large.begin(), large.end(), x)) return true;
    }
    return false;
}


namespace {

size_t exp_lower_bound(const vec& arr, size_t start, ll target) {
    const size_t n = arr.size();
    size_t d = 1;
    while (start + d < n and arr[start + d] < target) d *= 2;

    size_t lo = start + d / 2 + 1;
    size_t hi = min(start + d, n - 1);
    if (lo > hi) return n;

    size_t left = lo, right = hi + 1;
    while (left < right) {
        size_t mid = left + (right - left) / 2;
        if (arr[mid] < target) left = mid + 1;
        else                   right = mid;
    }
    return left;
}

}  

bool has_common_exponential(const vec& a, const vec& b) {
    size_t i = 0, j = 0;
    while (i < a.size() and j < b.size()) {
        if (a[i] == b[j]) return true;
        if (a[i] < b[j]) i = exp_lower_bound(a, i, b[j]);
        else             j = exp_lower_bound(b, j, a[i]);
    }
    return false;
}


namespace {

bool dbl_bin_rec(const vec& a, size_t a_lo, size_t a_hi,
                 const vec& b, size_t b_lo, size_t b_hi) {
    if (a_lo >= a_hi or b_lo >= b_hi) return false;

    size_t a_mid = a_lo + (a_hi - a_lo) / 2;
    auto it = lower_bound(b.begin() + b_lo, b.begin() + b_hi, a[a_mid]);
    size_t b_pos = static_cast<size_t>(it - b.begin());
    if (b_pos < b_hi and b[b_pos] == a[a_mid]) return true;

    if (dbl_bin_rec(a, a_lo, a_mid, b, b_lo, b_pos)) return true;
    if (dbl_bin_rec(a, a_mid + 1, a_hi, b, b_pos, b_hi)) return true;
    return false;
}

}


bool has_common_double_binary(const vec& a, const vec& b) {
    if (a.size() <= b.size()) return dbl_bin_rec(a, 0, a.size(), b, 0, b.size());
    return dbl_bin_rec(b, 0, b.size(), a, 0, a.size());
}