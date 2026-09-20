#pragma once

#include <cassert>
#include <cstddef>

namespace ds {
    /**
     * Static size version of std::vector that uses less memory.
     */
    template <class type>
    struct heap_array {
        private:
        size_t _size;
        type* arr;

        public:
        heap_array(): _size(0), arr(NULL) {}
        heap_array(size_t size, const type& val = type()): _size(size) {
            arr = new type[size];
            for (int i = 0; i < size; i++) {arr[i] = val;}
        }
        ~heap_array() {
            delete[] arr;
        }

        int size() const {return _size;}
        bool empty() const {return _size == 0;}
        
        type& operator [](size_t i) {return arr[i];}
        const type& operator [](size_t i) const {return arr[i];}
        type& at(size_t i) {assert(i < _size); return arr[i];}
        const type& at(size_t i) const {assert(i < _size); return arr[i];}

        type* begin() {return arr;}
        const type* begin() const {return arr;}
        type* end() {return arr + _size;}
        const type* end() const {return arr + _size;}

        void fill(const type& val) {
            for (int i = 0; i < _size; i++) {arr[i] = val;}
        }
        void reset(size_t size, const type& val = type()) {
            delete[] arr;
            arr = new type[size];
            fill(val);
            _size = size;
        }

        heap_array(const heap_array& other): _size(other._size) {
            arr = new type[other._size];
            for (int i = 0; i < other._size; i++) {arr[i] = other.arr[i];}
        }
        heap_array& operator =(const heap_array& other) {
            if (this == &other) {return *this;}
            delete[] arr;
            _size = other._size;
            arr = new type[other._size];
            for (int i = 0; i < other._size; i++) {arr[i] = other.arr[i];}
            return *this;
        }
        heap_array(heap_array&& other) noexcept: _size(other._size), arr(other.arr) {
            other._size = 0;
            other.arr = NULL;
        }
        heap_array& operator =(heap_array&& other) noexcept {
            if (this == &other) {return *this;}
            delete[] arr;
            _size = other._size;
            arr = other.arr;
            other._size = 0;
            other.arr = NULL;
            return *this;
        }
    };
}