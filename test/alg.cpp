#include <cassert>
#include <iomanip>
#include <iostream>

#include "test.hpp"
#include "rng.hpp"
#include "../alg/algorithm.hpp"

using namespace std;

vector<Test> tests = {
    {"radix_sort_test_unsigned", []() {
        using type = uint32_t;
        int n = 100;
        vector<type> arr(n);
        for (type& x: arr) {
            x = gen32();
        }
        vector<type> arr2 = arr;
        alg::radix_sort(arr.data(), arr.data()+n);
        sort(arr2.begin(), arr2.end());
        assert(arr == arr2);
    }},
    {"radix_sort_test_signed", []() {
        using type = int32_t;
        int n = 100;
        vector<type> arr(n);
        for (type& x: arr) {
            x = gen32();
        }
        vector<type> arr2 = arr;
        alg::radix_sort(arr.data(), arr.data()+n);
        sort(arr2.begin(), arr2.end());
        assert(arr == arr2);
    }}
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(NULL);
    cout << setprecision(15);

    for (const Test& test: tests) {
        test.run();
    }

    return 0;
}