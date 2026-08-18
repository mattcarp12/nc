/*
    Consistent hashing interface:
    - string get_node(string key)
    - void add_node(string node)
    - void remove_node(string node)
*/

#include <algorithm>
#include <cstddef>
#include <functional>
#include <map>
#include <string>
#include <vector>
using namespace std;

class ModuloHasher {
private:
    std::vector<std::string> nodes;
    std::hash<std::string> hasher_;

public:
    std::string get_node(const std::string& key)
    {
        size_t hash = hasher_(key);
        return nodes[hash % nodes.size()];
    }

    void add_node(const std::string& node)
    {
        if (std::find(nodes.begin(), nodes.end(), node) == nodes.end()) {
            nodes.push_back(node);
        }
    }

    void remove_node(const std::string& node)
    {
        auto it = std::find(nodes.begin(), nodes.end(), node);
        if (it != nodes.end()) {
            nodes.erase(it);
        }
    }
};

class ConsistentHasher {
private:
    std::hash<std::string> hasher;
    std::map<size_t, std::string> nodes;
    int vnodes { 100 };

public:
    void add_node(const std::string& node)
    {
        nodes[hasher(node)] = node;
        for (int i = 0; i < vnodes; i++) {
            nodes[hasher(node + "#" + std::to_string(i))] = node;
        }
    }

    void remove_node(const std::string& node)
    {
        nodes.erase(hasher(node));
        for (int i = 0; i < vnodes; i++) {
            nodes.erase(hasher(node + "#" + std::to_string(i)));
        }
    }

    std::string get_node(const std::string& key)
    {
        // hash the key
        size_t key_hash = hasher(key);

        // lookup lower bound in map
        auto it = nodes.lower_bound(key_hash);

        // wrap around
        if (it == nodes.end())
            it = nodes.begin();

        return it->second;
    }
};

/*
    OPTIMIZATIONS:
    - Use try_emplace() so it doesn't overwrite in case of a hash collision
    - When deleting, check that the map value == node, in case of hash collisions
*/