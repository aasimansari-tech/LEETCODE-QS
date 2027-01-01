class SummaryRanges {
public:
    SummaryRanges() {}

    void addNum(int value) {
        auto it = intervals_.upper_bound(value);
        bool mergeLeft = false;
        if (it != intervals_.begin()) {
            auto prevIt = prev(it);
            if (prevIt->second >= value) {
                return;
            }
            if (prevIt->second + 1 == value) {
                mergeLeft = true;
            }
        }
        bool mergeRight = (it != intervals_.end() && it->first == value + 1);

        if (mergeLeft && mergeRight) {
            prev(it)->second = it->second;
            intervals_.erase(it);
        } else if (mergeLeft) {
            prev(it)->second = value;
        } else if (mergeRight) {
            int rightEnd = it->second;
            intervals_.erase(it);
            intervals_[value] = rightEnd;
        } else {
            intervals_[value] = value;
        }
    }

    vector<vector<int>> getIntervals() {
        vector<vector<int>> res;
        res.reserve(intervals_.size());
        for (const auto& [start, end] : intervals_) {
            res.push_back({start, end});
        }
        return res;
    }

private:
    map<int, int> intervals_;
};
