class Solution {
public:
    Node* connect(Node* root) {
        if (!root) {
            return nullptr;
        }
        Node* levelStart = root;
        while (levelStart->left != nullptr) {
            Node* cur = levelStart;
            while (cur != nullptr) {
                cur->left->next = cur->right;
                if (cur->next != nullptr) {
                    cur->right->next = cur->next->left;
                }
                cur = cur->next;
            }
            levelStart = levelStart->left;
        }
        return root;
    }
};
