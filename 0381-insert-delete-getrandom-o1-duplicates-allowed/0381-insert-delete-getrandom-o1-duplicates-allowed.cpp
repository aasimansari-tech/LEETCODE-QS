class RandomizedCollection {
public:
    RandomizedCollection() {}

    bool insert(int val) {
        bool isNew = indices_[val].empty();
        indices_[val].insert(static_cast<int>(vals_.size()));
        vals_.push_back(val);
        return isNew;
    }

    bool remove(int val) {
        auto it = indices_.find(val);
        if (it == indices_.end() || it->second.empty()) {
            return false;
        }
        int idx = *it->second.begin();
        it->second.erase(idx);

        int lastIdx = static_cast<int>(vals_.size()) - 1;
        if (idx != lastIdx) {
            int lastVal = vals_[lastIdx];
            vals_[idx] = lastVal;
            indices_[lastVal].erase(lastIdx);
            indices_[lastVal].insert(idx);
        }
        vals_.pop_back();
        return true;
    }

    int getRandom() {
        return vals_[rand() % vals_.size()];
    }

private:
    vector<int> vals_;
    unordered_map<int, unordered_set<int>> indices_;
};
