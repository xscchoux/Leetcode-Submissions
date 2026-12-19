class Solution {
public:
    bool isPrefixString(string s, vector<string>& words) {
        int sIdx = 0, N = s.size();
        for (auto &w:words) {
            for (int i=0; i<w.size(); i++) {
                if (sIdx == N) return false;
                if (w[i] != s[sIdx]) return false;
                sIdx++;
            }
            if (sIdx == N) return true;
        }

        return false;
    }
};