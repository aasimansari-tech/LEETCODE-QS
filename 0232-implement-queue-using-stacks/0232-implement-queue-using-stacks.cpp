class MyQueue {
public:
    MyQueue() {}

    void push(int x) {
        inStack_.push_back(x);
    }

    int pop() {
        moveIfNeeded();
        int val = outStack_.back();
        outStack_.pop_back();
        return val;
    }

    int peek() {
        moveIfNeeded();
        return outStack_.back();
    }

    bool empty() {
        return inStack_.empty() && outStack_.empty();
    }

private:
    void moveIfNeeded() {
        if (outStack_.empty()) {
            while (!inStack_.empty()) {
                outStack_.push_back(inStack_.back());
                inStack_.pop_back();
            }
        }
    }

    vector<int> inStack_;
    vector<int> outStack_;
};
