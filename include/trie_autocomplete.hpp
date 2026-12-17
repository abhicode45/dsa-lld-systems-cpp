#ifndef TRIE_AUTOCOMPLETE_HPP
#define TRIE_AUTOCOMPLETE_HPP

#include <algorithm>
#include <cstddef>
#include <memory>
#include <queue>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace systems {

class TrieAutocomplete {
public:
    struct Suggestion {
        std::string term;
        int frequency;
    };

    TrieAutocomplete() : root_(new Node()) {}

    // Insert or increment term frequency: O(L) where L is term length
    void insert(const std::string& term, int frequency = 1) {
        Node* curr = root_.get();
        for (std::size_t i = 0; i < term.size(); ++i) {
            char ch = term[i];
            if (curr->children.find(ch) == curr->children.end()) {
                curr->children[ch] = std::unique_ptr<Node>(new Node());
            }
            curr = curr->children[ch].get();
        }
        curr->is_end = true;
        curr->frequency += frequency;
    }

    // Return top-K highest frequency completions for prefix
    std::vector<Suggestion> suggest(const std::string& prefix, std::size_t k) const {
        if (k == 0) {
            return std::vector<Suggestion>();
        }
        const Node* curr = root_.get();
        for (std::size_t i = 0; i < prefix.size(); ++i) {
            auto it = curr->children.find(prefix[i]);
            if (it == curr->children.end()) {
                return std::vector<Suggestion>();
            }
            curr = it->second.get();
        }

        std::vector<Suggestion> all_matches;
        std::string buffer = prefix;
        collect(curr, buffer, all_matches);

        std::sort(all_matches.begin(), all_matches.end(),
                  [](const Suggestion& a, const Suggestion& b) {
                      if (a.frequency != b.frequency) {
                          return a.frequency > b.frequency;
                      }
                      return a.term < b.term;
                  });
        if (all_matches.size() > k) {
            all_matches.resize(k);
        }
        return all_matches;
    }

private:
    struct Node {
        bool is_end;
        int frequency;
        std::unordered_map<char, std::unique_ptr<Node> > children;
        Node() : is_end(false), frequency(0) {}
    };

    std::unique_ptr<Node> root_;

    void collect(const Node* node, std::string& buffer, std::vector<Suggestion>& out) const {
        if (node->is_end) {
            out.push_back(Suggestion{buffer, node->frequency});
        }
        for (auto it = node->children.begin(); it != node->children.end(); ++it) {
            buffer.push_back(it->first);
            collect(it->second.get(), buffer, out);
            buffer.pop_back();
        }
    }
};

}  // namespace systems

#endif
