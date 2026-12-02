struct UnionFind {
    vector<int> parent, rank;
    explicit UnionFind(int n) : parent(vector<int>(n)), rank(vector<int>(n, 1)) {
        iota(parent.begin(), parent.end(), 0);
    }
    int find(int node) {
        if(node == parent[node]) return node;
        return parent[node] = find(parent[node]);
    }
    bool unite(int node1, int node2) {
        int p1 = find(node1);
        int p2 = find(node2);
        if(p1 == p2) return false; // Same parent
        if(rank[p1] >= rank[p2]) {
            // Append p2 under p1
            parent[p2] = p1;
            rank[p1] += rank[p2];
        }else {
            parent[p1] = p2;
            rank[p2] += rank[p1];
        }
        return true;
    }
};

class Solution {
public:
    string smallestStringWithSwaps(string s, vector<vector<int>>& pairs) {
        int N = s.size();
        UnionFind uf(N);

        string res(N, 'z');

        for (auto &p:pairs) {
            uf.unite(p[0], p[1]);
        }

        unordered_map<int, vector<char>> hmap;
        for (int i=0; i<N; i++) {
            int parent = uf.find(i);
            hmap[parent].push_back(s[i]);
        }
        
        for (auto &[k, v]:hmap) {
            sort(begin(v), end(v), greater<>());
        }

        for (int i=0; i<N; i++) {
            char curr = hmap[uf.find(i)].back();
            hmap[uf.find(i)].pop_back();
            res[i] = curr;
        }

        return res;
    }
};