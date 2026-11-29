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
    vector<bool> friendRequests(int n, vector<vector<int>>& restrictions, vector<vector<int>>& requests) {
        UnionFind uf(n);
        vector<bool> res;

        for (const auto &r:requests) {
            int u = r[0], v = r[1];
            int pu = uf.find(u), pv = uf.find(v);
            bool found = false;
            for (const auto &r:restrictions) {
                if ((pu == uf.find(r[0]) && pv == uf.find(r[1])) || (pv == uf.find(r[0]) && pu == uf.find(r[1]))) {
                    found = true;
                    break;
                }
            }
            if (!found) {
                res.push_back(true);
                uf.unite(u, v);
            } else {
                res.push_back(false);
            }
        }
        return res;
    }
};