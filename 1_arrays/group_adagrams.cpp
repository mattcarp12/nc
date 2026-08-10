#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

using namespace std;

string key(const string& str)
{
    string res_str = string(26, 0);
    for (char c : str) {
        res_str[c - 'a']++;
    }
    return res_str;
}

vector<vector<string>> groupAnagrams(vector<string>& strs)
{

    unordered_map<string, vector<string>> map;
    for (const auto& str : strs) {
        map[key(str)].push_back(str);
    }
    vector<vector<string>> res_vec;
    res_vec.reserve(map.size());
    for (auto& [_, val] : map) {
        res_vec.push_back(std::move(val));
    }
    return res_vec;
}
