class LFUCache {
public:
    LFUCache(int capacity) : capacity_(capacity), minFreq_(0) {}

    int get(int key) {
        auto it = keyToVal_.find(key);
        if (it == keyToVal_.end()) {
            return -1;
        }
        touch(key);
        return it->second.first;
    }

    void put(int key, int value) {
        if (capacity_ <= 0) {
            return;
        }
        auto it = keyToVal_.find(key);
        if (it != keyToVal_.end()) {
            it->second.first = value;
            touch(key);
            return;
        }
        if (static_cast<int>(keyToVal_.size()) == capacity_) {
            int evictKey = freqToKeys_[minFreq_].back();
            freqToKeys_[minFreq_].pop_back();
            if (freqToKeys_[minFreq_].empty()) {
                freqToKeys_.erase(minFreq_);
            }
            keyToIter_.erase(evictKey);
            keyToVal_.erase(evictKey);
        }
        keyToVal_[key] = {value, 1};
        freqToKeys_[1].push_front(key);
        keyToIter_[key] = freqToKeys_[1].begin();
        minFreq_ = 1;
    }

private:
    void touch(int key) {
        int freq = keyToVal_[key].second;
        keyToVal_[key].second = freq + 1;
        freqToKeys_[freq].erase(keyToIter_[key]);
        if (freqToKeys_[freq].empty()) {
            freqToKeys_.erase(freq);
            if (minFreq_ == freq) {
                ++minFreq_;
            }
        }
        freqToKeys_[freq + 1].push_front(key);
        keyToIter_[key] = freqToKeys_[freq + 1].begin();
    }

    int capacity_;
    int minFreq_;
    unordered_map<int, pair<int, int>> keyToVal_;
    unordered_map<int, list<int>> freqToKeys_;
    unordered_map<int, list<int>::iterator> keyToIter_;
};
