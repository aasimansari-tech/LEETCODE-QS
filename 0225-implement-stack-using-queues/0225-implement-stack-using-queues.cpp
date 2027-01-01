class MyStack {
public:
    MyStack() {}

    void push(int x) {
        int sz = q_.size();
        q_.push(x);
        for (int i = 0; i < sz; ++i) {
            q_.push(q_.front());
            q_.pop();
        }
    }

    int pop() {
        int val = q_.front();
        q_.pop();
        return val;
    }

    int top() {
        return q_.front();
    }

    bool empty() {
        return q_.empty();
    }

private:
    queue<int> q_;
};
