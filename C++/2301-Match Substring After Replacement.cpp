class Solution {
public:
    bool matchReplacement(string s, string sub, vector<vector<char>>& mappings) {
        int N = s.size(), subLen = sub.size();

        unordered_map<char, unordered_set<char>> hmap;

        for (auto &m:mappings) {
            hmap[m[0]].insert(m[1]);
        }

        // check each substring
        for (int start=0; start+subLen-1 < N; start++) {
            bool matched = true;
            int subIdx = 0;
            for (int j=start; j<=start+subLen-1; j++) {
                if (s[j] == sub[subIdx] || s[j] != sub[subIdx] && hmap[sub[subIdx]].contains(s[j])) {
                    subIdx++;
                } else {
                    matched = false;
                    break;
                }
            }
            if (matched) return true;
        }

        return false;
    }
};