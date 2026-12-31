class Solution {
public:
    vector<string> findItinerary(vector<vector<string>>& tickets) {
        unordered_map<string, vector<string>> adj;
        for (const auto& t : tickets) {
            adj[t[0]].push_back(t[1]);
        }
        for (auto& [src, dests] : adj) {
            sort(dests.rbegin(), dests.rend());
        }

        vector<string> st = {"JFK"};
        vector<string> route;
        route.reserve(tickets.size() + 1);
        while (!st.empty()) {
            auto it = adj.find(st.back());
            if (it != adj.end() && !it->second.empty()) {
                string next = move(it->second.back());
                it->second.pop_back();
                st.push_back(move(next));
            } else {
                route.push_back(move(st.back()));
                st.pop_back();
            }
        }
        reverse(route.begin(), route.end());
        return route;
    }
};
