/*
// Definition for a Node.
class Node {
public:
    int val;
    vector<Node*> neighbors;
    Node() {
        val = 0;
        neighbors = vector<Node*>();
    }
    Node(int _val) {
        val = _val;
        neighbors = vector<Node*>();
    }
    Node(int _val, vector<Node*> _neighbors) {
        val = _val;
        neighbors = _neighbors;
    }
};
*/

class Solution {
public:
    // 1    2         3
    // [2] [1][3]    [2]

    unordered_map<Node*, Node*>visited;
    Node* cloneGraph(Node* node) {
        if(!node)
            return nullptr;
        if(visited.count(node)){
            return visited[node];
        }
        Node* root = new Node(node->val);
        visited[node] = root;
        for(auto nei : node->neighbors){
            root->neighbors.push_back(cloneGraph(nei));
        }
        return root;
    }
};
