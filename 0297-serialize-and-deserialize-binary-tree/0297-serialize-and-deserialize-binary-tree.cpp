class Codec {
public:
    string serialize(TreeNode* root) {
        string out;
        serializeDfs(root, out);
        return out;
    }

    TreeNode* deserialize(string data) {
        int pos = 0;
        return deserializeDfs(data, pos);
    }

private:
    void serializeDfs(TreeNode* node, string& out) {
        if (!node) {
            out += "#,";
            return;
        }
        out += to_string(node->val) + ",";
        serializeDfs(node->left, out);
        serializeDfs(node->right, out);
    }

    TreeNode* deserializeDfs(const string& data, int& pos) {
        int comma = data.find(',', pos);
        string token = data.substr(pos, comma - pos);
        pos = comma + 1;
        if (token == "#") {
            return nullptr;
        }
        TreeNode* node = new TreeNode(stoi(token));
        node->left = deserializeDfs(data, pos);
        node->right = deserializeDfs(data, pos);
        return node;
    }
};
