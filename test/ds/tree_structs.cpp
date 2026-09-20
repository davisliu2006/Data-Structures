#include <cassert>
#include <iomanip>
#include <iostream>
#include <vector>

#include "../test.hpp"
#include "../rng.hpp"
#include "../../ds/avl_tree.hpp"
#include "../../ds/binary_search_tree.hpp"
#include "../../ds/trie.hpp"

using namespace std;

struct trie_config_alphanum {
    static constexpr int range = 26;
    static uint8_t mapper(uint8_t x) {
        if ('a' <= x && x <= 'z') {
            return x - 'a';
        } else {
            assert(false);
            return 0;
        }
    }
};

vector<Test> tests = {
    {"trie_test", []() {
        ds::trie tr;
        ds::trie::node* nd1;
        ds::trie::node* nd2;
        assert(!tr.find("abcd"));
        tr.insert("abd");
        nd1 = tr.insert("abcd");
        tr.insert("abcde");
        assert((nd2 = tr.find("abcd")) && nd2->leaf && nd2 == nd1);
        assert((nd1 = tr.find("abc")) && !nd1->leaf);
        assert(!tr.find("abcdf"));
        assert(tr.find("d", 1, nd1) == nd2);
        tr.erase(nd2);
        assert((nd1 = tr.find("abcd")) && !nd1->leaf);
        assert((nd2 = tr.find("abcde")) && nd2->leaf);
        tr.prune(nd1);
        assert(!tr.find("abcde") && !tr.find("abcd"));
        assert(tr.find("abc") && tr.find("abd"));
    }},
    {"sp_trie_test", []() {
        ds::sp_trie<trie_config_alphanum> tr;
        ds::sp_trie<trie_config_alphanum>::node* nd1;
        ds::sp_trie<trie_config_alphanum>::node* nd2;
        assert(!tr.find("abcd"));
        tr.insert("abd");
        nd1 = tr.insert("abcd");
        tr.insert("abcde");
        assert((nd2 = tr.find("abcd")) && nd2->leaf && nd2 == nd1);
        assert((nd1 = tr.find("abc")) && !nd1->leaf);
        assert(!tr.find("abcdf"));
        assert(tr.find("d", 1, nd1) == nd2);
        tr.erase(nd2);
        assert((nd1 = tr.find("abcd")) && !nd1->leaf);
        assert((nd2 = tr.find("abcde")) && nd2->leaf);
        tr.prune(nd1);
        assert(!tr.find("abcde") && !tr.find("abcd"));
        assert(tr.find("abc") && tr.find("abd"));
    }},
    {"bst_test", []() {
        ds::binary_search_tree<int> bst;
        decltype(bst)::node* nd;
        assert(!bst.find(0));
        bst.insert(0);
        bst.insert(-2);
        bst.insert(2);
        bst.insert(-1);
        bst.insert(1);
        bst.insert(-3);
        assert((nd = bst.find(-2)) && nd->size == 3 && nd == bst.index(1));
        assert((nd = bst.find(2)) && nd->size == 2 && nd == bst.index(5));
        assert((nd = bst.find(-1)) && nd->size == 1 && nd == bst.index(2));
        assert((nd = bst.find(1)) && nd->size == 1 && nd == bst.index(4));
        assert((nd = bst.find(-3)) && nd->size == 1 && nd == bst.index(0));
        assert((nd = bst.find(0)) && nd->size == 6 && nd == bst.index(3));
        bst.erase(nd);
        assert(!bst.find(0));
        assert((nd = bst.find(-2)) && nd->size == 2 && nd == bst.index(1));
        assert((nd = bst.find(2)) && nd->size == 2 && nd == bst.index(4));
        assert((nd = bst.find(1)) && nd->size == 1 && nd == bst.index(3));
        assert((nd = bst.find(-3)) && nd->size == 1 && nd == bst.index(0));
        assert((nd = bst.find(-1)) && nd->size == 5 && nd == bst.index(2));
        bst.insert(-1);
        assert(nd->size == 5);
    }},
    {"bst_iterator_test", []() {
        ds::binary_search_tree<int> bst;
        decltype(bst)::node* nd;
        bst.insert(0);
        bst.insert(-2);
        bst.insert(2);
        bst.insert(-1);
        bst.insert(1);
        bst.insert(-3);
        nd = bst.first_node();
        assert(nd->val == -3);
        assert((nd = nd->next())->val == -2);
        assert((nd = nd->next())->val == -1);
        assert((nd = nd->next())->val == 0);
        assert((nd = nd->next())->val == 1);
        assert((nd = nd->next())->val == 2 && nd == bst.last_node());
        decltype(bst) bst2 = bst;
        nd = bst2.first_node();
        assert(nd->val == -3);
        assert((nd = nd->next())->val == -2);
        assert((nd = nd->next())->val == -1);
        assert((nd = nd->next())->val == 0);
        assert((nd = nd->next())->val == 1);
        assert((nd = nd->next())->val == 2 && nd == bst2.last_node());
    }},
    {"avl_tree_test", []() {
        ds::avl_tree<int> bst;
        decltype(bst)::node* nd;
        nd = bst.insert(0);
        bst.insert(1);
        bst.insert(2);
        bst.insert(-2);
        bst.insert(-1);
        assert((nd = bst.find(1)) && nd->size == 5);
        assert((nd = bst.find(-1)) && nd->size == 3);
        assert((nd = bst.find(-2)) && nd->size == 1);
        assert((nd = bst.find(0)) && nd->size == 1);
        assert((nd = bst.find(2)) && nd->size == 1);
        bst.erase(nd);
        assert((nd = bst.find(-1)) && nd->size == 4);
        assert((nd = bst.find(-2)) && nd->size == 1);
        assert((nd = bst.find(1)) && nd->size == 2);
        assert((nd = bst.find(0)) && nd->size == 1);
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