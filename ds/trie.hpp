#pragma once

#include "empty.hpp"
#include "trie_base.hpp"

namespace ds {
    /**
     * Standard prefix tree data structure.
     * Defaults to a 256 bit radix.
     */
    using trie = trie_base<empty_t>;

    /**
     * Variant of ds::trie that allows custom configuration
     * of the radix and character mappings.
     */
    template <class trie_config>
    using sp_trie = trie_base<empty_t, trie_config>;
}