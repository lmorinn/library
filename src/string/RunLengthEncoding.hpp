#pragma once
#include <bits/stdc++.h>
#include <cassert>

/**
 * @brief Run Length Encoding
 */
inline std::vector<std::pair<char, int>> RunLengthEncoding(const std::string& s) {
    std::vector<std::pair<char, int>> res;
    for(int i = 0; i < (int)s.size(); ++i) {
        if(i == 0 || res.back().first != s[i]) {
            res.emplace_back(s[i], 1);
        } else {
            res.back().second++;
        }
    }
    return res;
}
