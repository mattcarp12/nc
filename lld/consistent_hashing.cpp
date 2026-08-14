/*
    Consistent hashing interface:
    - string get_node(string key)
    - void add_node(string node)
    - void remove_node(string node)
*/

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <map>
#include <string>
#include <vector>
using namespace std;

class ModuloHasher {
private:
    vector<string> nodes;
    hash<string> hasher;

public:
    void add_node(const string& node)
    {
        if (find(nodes.begin(), nodes.end(), node) == nodes.end()) {
            nodes.push_back(node);
        }
    }

    void remove_node(const string& node)
    {
        auto it = find(nodes.begin(), nodes.end(), node);
        if (it != nodes.end()) {
            nodes.erase(it);
        }
    }

    string get_node(const string& key)
    {
        size_t hash_val = hasher(key);
        return nodes[hash_val % nodes.size()];
    }
};

class ConsistentHasher {
private:
    map<size_t, string> nodeMap;
    hash<string> hasher;
    uint16_t vnodes = 100;

public:
    void add_node(const string& node)
    {
        nodeMap[hasher(node)] = node;
        for (uint16_t i = 0; i < vnodes; ++i) {
            nodeMap[hasher(node + "#" + to_string(i))] = node;
        }
    }

    void remove_node(const string& node)
    {
        nodeMap.erase(hasher(node));
        for (uint16_t i = 0; i < vnodes; ++i) {
            nodeMap.erase(hasher(node + "#" + to_string(i)));
        }
    }

    string get_node(const string& key)
    {
        if (nodeMap.empty())
            return "";

        size_t key_hash = hasher(key);
        auto it = nodeMap.lower_bound(key_hash);
        if (it == nodeMap.end()) {
            it = nodeMap.begin();
        }

        return it->second;
    }
};

/*
    OPTIMIZATIONS:
    - Use try_emplace() so it doesn't overwrite in case of a hash collision
    - When deleting, check that the map value == node, in case of hash collisions
*/