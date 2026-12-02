#include <iostream>
#include <vector>

// Smallest String With Swaps

class DSU
{
    vector<int> parent, rank;

public:
    DSU(int n) : parent(n), rank(n, 0)
    {
        iota(parent.begin(), parent.end(), 0);
    }

    int find(int x)
    {
        if (parent[x] != x)
            parent[x] = find(parent[x]); // Path compression
        return parent[x];
    }

    void unite(int x, int y)
    {
        int rx = find(x), ry = find(y);
        if (rx == ry)
            return;
        if (rank[rx] < rank[ry])
            swap(rx, ry);
        parent[ry] = rx;
        if (rank[rx] == rank[ry])
            rank[rx]++;
    }
};

string smallestStringWithSwaps(string s, vector<vector<int>> &pairs)
{
    int n = s.size();
    DSU dsu(n);

    // 1. Union all swappable index pairs
    for (const auto &p : pairs)
    {
        dsu.unite(p[0], p[1]);
    }

    // 2. Group indices by their connected component root
    unordered_map<int, vector<int>> components;
    for (int i = 0; i < n; ++i)
    {
        components[dsu.find(i)].push_back(i);
    }

    // 3. Sort characters within each component and place them back
    for (auto &[root, indices] : components)
    {
        string chars;
        chars.reserve(indices.size());
        for (int idx : indices)
        {
            chars.push_back(s[idx]);
        }

        sort(chars.begin(), chars.end());

        // `indices` is already sorted because we iterated i from 0 to n-1
        for (int i = 0; i < indices.size(); ++i)
        {
            s[indices[i]] = chars[i];
        }
    }

    return s;
}
