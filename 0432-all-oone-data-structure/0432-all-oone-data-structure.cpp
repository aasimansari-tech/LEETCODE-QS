class AllOne {
public:
    AllOne() {}

    void inc(string key) {
        auto mapIt = keyToBucket_.find(key);
        if (mapIt == keyToBucket_.end()) {
            if (buckets_.empty() || buckets_.front().count != 1) {
                buckets_.push_front({1, {}});
            }
            buckets_.front().keys.insert(key);
            keyToBucket_[key] = buckets_.begin();
            return;
        }
        auto cur = mapIt->second;
        auto nextIt = next(cur);
        int targetCount = cur->count + 1;
        if (nextIt == buckets_.end() || nextIt->count != targetCount) {
            nextIt = buckets_.insert(nextIt, {targetCount, {}});
        }
        nextIt->keys.insert(key);
        keyToBucket_[key] = nextIt;
        cur->keys.erase(key);
        if (cur->keys.empty()) {
            buckets_.erase(cur);
        }
    }

    void dec(string key) {
        auto cur = keyToBucket_[key];
        if (cur->count == 1) {
            keyToBucket_.erase(key);
        } else {
            int targetCount = cur->count - 1;
            list<Bucket>::iterator prevIt;
            if (cur == buckets_.begin() || prev(cur)->count != targetCount) {
                prevIt = buckets_.insert(cur, {targetCount, {}});
            } else {
                prevIt = prev(cur);
            }
            prevIt->keys.insert(key);
            keyToBucket_[key] = prevIt;
        }
        cur->keys.erase(key);
        if (cur->keys.empty()) {
            buckets_.erase(cur);
        }
    }

    string getMaxKey() {
        return buckets_.empty() ? "" : *buckets_.back().keys.begin();
    }

    string getMinKey() {
        return buckets_.empty() ? "" : *buckets_.front().keys.begin();
    }

private:
    struct Bucket {
        int count;
        unordered_set<string> keys;
    };

    list<Bucket> buckets_;
    unordered_map<string, list<Bucket>::iterator> keyToBucket_;
};
