#pragma once

#include <type_traits>

#include "heap_array.hpp"

namespace ds {
    /**
     * Standard fenwick tree data structure.
     */
    template <class type>
    struct fenwick {
        static_assert(std::is_arithmetic_v<type>);

        private:
        heap_array<type> arr;
        int _size;

        public:
        fenwick(int size): _size(size), arr(size+1) {}

        int size() const {return _size;}
        void update(int i, type dval) {
            while (i <= _size) {
                arr[i] += dval;
                i += (i&-i);
            }
        }
        type query(int i) const {
            type val = 0;
            while (i > 0) {
                val += arr[i];
                i -= (i&-i);
            }
            return val;
        }
    };
}