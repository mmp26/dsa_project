#include "trees/tree.h"
#include <iostream>
#include <vector>
#include <thread>
#include <boost/algorithm/string.hpp>

#include "linked_list/linked_list.h"

#define DFS_SIZE 7
#define BFS_SIZE 31

using namespace std;

void worker(const string &msg) {
    cout << "Thread: " << msg << endl;
}

int main() {
    cout << "=== Linked List Test Setup ===" << endl;
    ll_test_function();

    cout << "=== DSA Project ===" << endl;

    // STL example
    vector<int> nums = {1, 2, 3, 4};
    for (int n : nums)
        cout << n << " ";
    cout << endl;

    // Boost example
    string text = "hello cpp world";
    boost::to_upper(text);
    cout << "Boost upper: " << text << endl;

    // Thread example
    thread t1(worker, "Working with threads...");
    t1.join();

    // Tree example
    cout << "DFS Tree" << endl;
    Tree dfs_t;
    dfs_t.build_depth(DFS_SIZE);
    cout << "Inorder Traversal" << endl;
    dfs_t.inorderTraversal();
    cout << "Preorder Traversal" << endl;
    dfs_t.preorderTraversal();
    cout << "Postorder Traversal" << endl;
    dfs_t.postorderTraversal();

    cout << "BFS Tree" << endl;
    Tree bfs_t;
    bfs_t.build_breadth(BFS_SIZE);
    bfs_t.levelorderTraversal(); 
    bfs_t.miscBFSTraversal();
    
    bfs_t.printBoundary();
    bfs_t.properties();
    return 0;
}

