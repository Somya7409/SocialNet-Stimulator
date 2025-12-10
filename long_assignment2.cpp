#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <sstream>
#include <queue>

using namespace std;

//Helper function To convert string to lowercase.

char toLower(char c) {
    return (c >= 'A' && c <= 'Z') ? c - 'A' + 'a' : c;
}
string toLowerCase(const string &s) {

    string result;
    for (char c : s) result += toLower(c);
    return result;
}

// Manual merge sort (for strings and recommendations) 
void merge(vector<string> &arr, int l, int m, int r) {

    int n1 = m - l + 1, n2 = r - m;

    vector<string> L(n1), R(n2);

    for (int i = 0; i < n1; ++i) L[i] = arr[l + i];
    for (int j = 0; j < n2; ++j) R[j] = arr[m + 1 + j];

    int i = 0, j = 0, k = l;

    while (i < n1 && j < n2) arr[k++] = (L[i] <= R[j]) ? L[i++] : R[j++];
    while (i < n1) arr[k++] = L[i++];
    while (j < n2) arr[k++] = R[j++];
}

void mergeSort(vector<string> &arr, int l, int r) {
    if (l < r) {
        int m = l + (r - l) / 2;
        mergeSort(arr, l, m);
        mergeSort(arr, m + 1, r);
        merge(arr, l, m, r);
    }
}

// Recommendation sorting (by mutuals desc, then name asc)

void mergeRec(vector<pair<string, int>> &arr, int l, int m, int r) {

    int n1 = m - l + 1, n2 = r - m;

    vector<pair<string, int>> L(n1), R(n2);

    for (int i = 0; i < n1; ++i) L[i] = arr[l + i];
    for (int j = 0; j < n2; ++j) R[j] = arr[m + 1 + j];

    int i = 0, j = 0, k = l;

    while (i < n1 && j < n2) {
        if (L[i].second > R[j].second || (L[i].second == R[j].second && L[i].first < R[j].first))
            arr[k++] = L[i++];

        else
            arr[k++] = R[j++];
    }

    while (i < n1) arr[k++] = L[i++];
    while (j < n2) arr[k++] = R[j++];
}
void mergeSortRec(vector<pair<string, int>> &arr, int l, int r) {
    if (l < r) {
        int m = l + (r - l) / 2;

        mergeSortRec(arr, l, m);
        mergeSortRec(arr, m + 1, r);
        mergeRec(arr, l, m, r);
    }
}

// AVL Tree for posts (Primary key = timestamp)
struct PostNode {

    long long timestamp;
    string lowercase_content;
    string original_content;
    PostNode *left, *right;
    int height;

    PostNode(long long time, const string &content_low, const string &original) {

        timestamp = time;
        lowercase_content = content_low;
        original_content = original;
        left = nullptr;
        right = nullptr;
        height = 1;

    }
};
int height(PostNode *node) { return node ? node->height : 0; }

int getBalance(PostNode *node) { return node ? height(node->left) - height(node->right) : 0; }

PostNode *rightRotate(PostNode *y) {

    PostNode *x = y->left;
    PostNode *T2 = x->right;

    x->right = y;
    y->left = T2;

    y->height = 1 + max(height(y->left), height(y->right));
    x->height = 1 + max(height(x->left), height(x->right));

    return x;
}
PostNode *leftRotate(PostNode *x) {

    PostNode *y = x->right;
    PostNode *T2 = y->left;

    y->left = x;
    x->right = T2;

    x->height = 1 + max(height(x->left), height(x->right));
    y->height = 1 + max(height(y->left), height(y->right));

    return y;
}

class AVLTree {
    PostNode *root;
    long long timestampCounter;

    PostNode *insertNode(PostNode *node, long long ts, const string &lowercase_content, const string &orig) {

        if (!node) {
            return new PostNode(ts, lowercase_content, orig);
        }
        
        if (ts < node->timestamp) {
            node->left = insertNode(node->left, ts, lowercase_content, orig);
        }
        else if (ts > node->timestamp){ 
            node->right = insertNode(node->right, ts, lowercase_content, orig);
        }
        else return node;

        node->height = 1 + max(height(node->left), height(node->right));

        int balance = getBalance(node);

        if (balance > 1 && ts < node->left->timestamp) return rightRotate(node);

        if (balance < -1 && ts > node->right->timestamp) return leftRotate(node);

        if (balance > 1 && ts > node->left->timestamp) {
            node->left = leftRotate(node->left);
            return rightRotate(node);
        }
        if (balance < -1 && ts < node->right->timestamp) {
            node->right = rightRotate(node->right);
            return leftRotate(node);
        }
        return node;
    }
    void inorder(PostNode *node, vector<string> &result) {
        if (!node) return;
        
        inorder(node->left, result);
        result.push_back(node->original_content);
        inorder(node->right, result);
    }

public:
    AVLTree() : root(nullptr), timestampCounter(0) {}
    void insert(const string &content) {
        string lowered = toLowerCase(content);
        root = insertNode(root, ++timestampCounter, lowered, content);
    }
    vector<string> getPosts() {
        vector<string> res;
        inorder(root, res);
        return res;
    }
};


class User {
public:
    string username;
    vector<string> friends;
    AVLTree posts;
    User() {}
    User(string name) : username(name) {}
};

class Graph {
    map<string, User> users;

    bool contains(const vector<string> &v, const string &target) {
        for (auto &x : v)
            if (toLowerCase(x) == toLowerCase(target)) return true;
        return false;
    }

public:
    
    bool addUser(const string &name) {
        if (name.empty()) { cout << "ERROR: Missing username for ADD_USER." << endl; return false; }
        string lname = toLowerCase(name);

        if (users.count(lname)) {
            cout << "ERROR: User '" << name << "' already exists." << endl;
            return false;
        }
        users[lname] = User(name);
        cout << "USER ADDED" << endl;
        return true;
    }

    
    bool addFriend(const string &a, const string &b) {

        if (a.empty() || b.empty()) { cout << "ERROR: Missing parameters for ADD_FRIEND." << endl; return false; }
        string la = toLowerCase(a), lb = toLowerCase(b);

        if (!users.count(la) || !users.count(lb)) {
            cout << "ERROR: Cannot add friendship between non-existent users." << endl;
            return false;
        }
        if (la == lb) {
            cout << "ERROR: User cannot befriend themselves." << endl;
            return false;
        }
        if (contains(users[la].friends, users[lb].username)) {
            cout << "ERROR: Users '" << a << "' and '" << b << "' are already friends." << endl;
            return false;
        }

        users[la].friends.push_back(users[lb].username);
        users[lb].friends.push_back(users[la].username);
        cout << "FRIEND ADDED" << endl;
        return true;
    }

    
    bool addPost(const string &name, const string &content) {

        if (name.empty()) { cout << "ERROR: Missing username for ADD_POST." << endl; return false; }
        string lname = toLowerCase(name);

        if (!users.count(lname)) {
            cout << "ERROR: User '" << name << "' does not exist." << endl;
            return false;
        }
        if (content.empty()) {
            cout << "ERROR: Empty post content not allowed." << endl;
            return false;
        }
        users[lname].posts.insert(content);
        cout << "POST ADDED" << endl;
        return true;
    }

    void outputPosts(const string &name) {
        string lname = toLowerCase(name);

        if (!users.count(lname)) {
            cout << "ERROR: User '" << name << "' does not exist." << endl;
            return;
        }
        vector<string> posts = users[lname].posts.getPosts();
        if (posts.empty()) {
            cout << "ERROR: User '" << name << "' has no posts." << endl;
            return;
        }
        // reversing for recent first.
        int total_posts = posts.size();
        for (int i = 0; i < total_posts / 2; ++i) {
            string temp = posts[i];
            posts[i] = posts[total_posts - i - 1];
            posts[total_posts - i - 1] = temp;
        }
        for (auto &p : posts) cout << p << endl;
    }

    void listFriends(const string &name) {

        string lname = toLowerCase(name);

        if (!users.count(lname)) {
            cout << "ERROR: User '" << name << "' does not exist." << endl;
            return;
        }
        vector<string> friendlist = users[lname].friends;
        if (friendlist.empty()) {
            cout << "ERROR: User '" << name << "' has no friends." << endl;
            return;
        }
        mergeSort(friendlist, 0, friendlist.size() - 1);
        for (auto &f : friendlist) cout << f << endl;
    }

    void suggestFriends(const string &name, int N) {

        string lname = toLowerCase(name);

        if (!users.count(lname)) {
            cout << "ERROR: User '" << name << "' does not exist." << endl;
            return;
        }
        if (N <= 0) { cout << "ERROR: Invalid number of suggestions." << endl; return; }

        map<string, int> mutualCount;
        auto &myFriends = users[lname].friends;
        for (auto &f : myFriends) {
            string lf = toLowerCase(f);

            if (!users.count(lf)) continue;

            for (auto &ff : users[lf].friends) {
                string lff = toLowerCase(ff);

                if (lff != lname && !contains(myFriends, users[lff].username))
                    mutualCount[users[lff].username]++;
            }
        }

        if (mutualCount.empty()) {
            cout << "ERROR: No friend suggestions available for '" << name << "'." << endl;
            return;
        }

        vector<pair<string, int>> rec(mutualCount.begin(), mutualCount.end());
        mergeSortRec(rec, 0, rec.size() - 1);

        int printed = 0;

        for (auto &p : rec) {
            if (printed++ >= N) break;
            cout << p.first << " (" << p.second << " mutuals)" << endl;
        }
    }

    void degreesOfSeparation(const string &a, const string &b) {
        string la = toLowerCase(a);
        string lb = toLowerCase(b);

        if (!users.count(la) || !users.count(lb)) {
            cout << "DEGREE OF SEPARATION: One or both users do not exist." << endl;
            return;
        }
        if (la == lb) { cout << "0" << endl; return; }

        map<string, int> dist;
        queue<string> q;
        q.push(la);
        dist[la] = 0;
        while (!q.empty()) {
            string u = q.front(); q.pop();
            for (auto &f : users[u].friends) {
                string lf = toLowerCase(f);
                if (!dist.count(lf)) {
                    dist[lf] = dist[u] + 1;
                    q.push(lf);
                    if (lf == lb) {
                        cout << "DEGREE OF SEPARATION: " << dist[lf] << endl;
                        return;
                    }
                }
            }
        }
        cout << "DEGREES OF SEPARATION:-1 (No connection found between '" << a << "' and '" << b << "'.)" << endl;
    }
};

int main() {

    Graph network_graph;
    string line;

    while (getline(cin, line)) {
        if (line.empty()) continue;
        stringstream ss(line);
        string cmd; ss >> cmd;

        if (cmd == "EXIT") {
            cout << "EXIT DONE" << endl;
            break;
        } 
        else if (cmd == "ADD_USER") {
            string u; ss >> u;
            network_graph.addUser(u);                
        }
        else if (cmd == "ADD_FRIEND") {
            string a, b; ss >> a >> b;
            network_graph.addFriend(a, b);          
        } 
        else if (cmd == "ADD_POST") {

            string user; ss >> user;
            size_t pos = line.find('"');

            if (pos == string::npos) { cout << "ERROR: Post content missing." << endl; continue; }
            size_t end = line.find_last_of('"');

            if (end <= pos) { cout << "ERROR: Invalid post format." << endl; continue; }
            string content = line.substr(pos + 1, end - pos - 1);
            network_graph.addPost(user, content);
                 
        } 
        else if (cmd == "OUTPUT_POSTS") {
            string u; ss >> u; network_graph.outputPosts(u);

        } 
        else if (cmd == "LIST_FRIENDS") {
            string u; ss >> u; network_graph.listFriends(u);

        } 
        else if (cmd == "SUGGEST_FRIENDS") {
            string u; int N;
            if (!(ss >> u >> N)) { cout << "ERROR: Missing parameters for SUGGEST_FRIENDS." << endl; continue; }
            cout << "FRIEND SUGGESTIONS FOR " << u << ":" << endl;
            network_graph.suggestFriends(u, N);
        } 
        else if (cmd == "DEGREES_OF_SEPARATION") {
            string a, b; ss >> a >> b;
            if (a.empty() || b.empty()) { cout << "ERROR: Missing users for DEGREES_OF_SEPARATION." << endl; continue; }
            network_graph.degreesOfSeparation(a, b);
        } 
        else {
            cout << "ERROR: Invalid command '" << cmd << "'." << endl;
        }
    }
    return 0;
}

