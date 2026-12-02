class Solution {
public:

    vector<int> parent;

    // Find function
    int find(int x) {
        if (parent[x] == x)
            return x;

        return parent[x] = find(parent[x]);
    }

    // Union function
    void unite(int a, int b) {

        int x = find(a);
        int y = find(b);

        if (x != y) {
            parent[x] = y;
        }
    }

    string smallestStringWithSwaps(string s,
                  vector<vector<int>>& pairs) {

        int n = s.size();

        parent.resize(n);

        // Initially every index is its own parent
        for (int i = 0; i < n; i++) {
            parent[i] = i;
        }

        // Connect all given pairs
        for (auto p : pairs) {
            unite(p[0], p[1]);
        }

        // Store indices according to their groups
        unordered_map<int, vector<int>> mp;

        for (int i = 0; i < n; i++) {
            int root = find(i);
            mp[root].push_back(i);
        }

        // Sort characters of every group
        for (auto &it : mp) {

            vector<int> indices = it.second;

            string chars = "";

            for (int idx : indices) {
                chars += s[idx];
            }

            sort(chars.begin(), chars.end());

            // Put sorted characters at sorted indices
            for (int i = 0; i < indices.size(); i++) {
                s[indices[i]] = chars[i];
            }
        }

        return s;
    }
};