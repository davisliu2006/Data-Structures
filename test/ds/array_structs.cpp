#include <cassert>
#include <iomanip>
#include <iostream>
#include <vector>

#include "../test.hpp"
#include "../rng.hpp"
#include "../../ds/deque.hpp"
#include "../../ds/fenwick.hpp"
#include "../../ds/segtree.hpp"

using namespace std;

vector<Test> tests = {
    {"fenwick_test", []() {
        int n = 100;
        int q = 50;
        vector<int64_t> arr(n+1);
        ds::fenwick<int64_t> fw(n);
        for (int i = 1; i <= n; i++) {
            arr[i] = randint(-100, 100);
            fw.update(i, arr[i]);
        }
        while (q--) {
            int upd = randint(0, 1);
            if (upd) {
                int i = randint(1, n);
                int v = randint(-100, 100);
                arr[i] += v;
                fw.update(i, v);
            } else {
                int r = randint(1, n);
                int64_t expected = 0;
                for (int i = 1; i <= r; i++) {expected += arr[i];}
                assert(expected == fw.query(r));
            }
        }
    }},
    {"segtree_test", []() {
        int n = 100;
        int q = 50;
        vector<int64_t> arr(n);
        for (int64_t& x: arr) {
            x = randlong(-100, 100);
        }
        ds::segtree<int64_t> st(n, [](int64_t x, int64_t y) {
            return x+y;
        });
        st.build(arr);
        while (q--) {
            int upd = randint(0, 1);
            if (upd) {
                int i = randint(0, n-1);
                int64_t v = randint(0, 100);
                arr[i] = v;
                st.update(i, v);
            } else {
                int l = randint(0, n-1);
                int r = randint(0, n-1);
                if (l > r) {swap(l, r);}
                int64_t expected = 0;
                for (int i = l; i <= r; i++) {expected += arr[i];}
                assert(expected == st.query(l, r));
            }
        }
    }},
    {"deque_test", []() {
        ds::contig_deque<int> d(2);
        d.push_back(1); d.push_back(2);
        assert(d.front() == 1 && d.back() == 2 && d.size() == 2 && d.capacity() == 2);
        d.push_front(-1); d.push_front(-2);
        assert(d.front() == -2 && d.back() == 2 && d.size() == 4 && d.capacity() == 4);
        d.push_front(0); d.push_back(0);
        assert(d.front() == 0 && d.back() == 0 && d.size() == 6 && d.capacity() == 8);
        d.pop_back(); d.pop_front();
        assert(d.front() == -2 && d.back() == 2 && d.size() == 4 && d.capacity() == 8);
        d.push_front(-3); d.push_back(3);
        assert(d.front() == -3 && d.back() == 3 && d.size() == 6 && d.capacity() == 8);
        assert(d[0] == -3 && d[1] == -2 && d[2] == -1 && d[3] == 1 && d[4] == 2 && d[5] == 3);
        ds::contig_deque<int> d2 = d;
        assert(d == d2);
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