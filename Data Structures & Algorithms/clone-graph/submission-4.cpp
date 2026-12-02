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
    Node* cloneGraph(Node* node) {
        if(!node)
            return nullptr;
        queue<Node*>q;
        unordered_map<Node*, Node*>visited;
        q.push(node);

        Node* newNode = new Node(node->val);
        visited[node] = newNode;

        while(!q.empty()){
            Node* tmp = q.front();
            q.pop();

            for(auto nei : tmp->neighbors){
                if(!visited.count(nei)){
                    visited[nei] = new Node(nei->val);
                    q.push(nei);
                }
                
                visited[tmp]->neighbors.push_back(visited[nei]);
            }
        }
        return newNode;
    }
};
