#include "trees/tree.h"
#include <iostream>
#include "linked_list/queue.h"
#include "linked_list/stack.h"
#include <stdbool.h>

Tree::Tree() : root(nullptr), count(0) {}

void Tree::inorderTraversal() const {
    inorderDFS(root.get());
    std::cout << std::endl;
    inorderBFS(root.get());
    std::cout << std::endl;
}

void Tree::preorderTraversal() const {
    preorderDFS(root.get());
    std::cout << std::endl;
    preorderBFS(root.get());
    std::cout << std::endl;
}

void Tree::postorderTraversal() const {
    postorderDFS(root.get());
    std::cout << std::endl;
    postorderBFS(root.get());
    std::cout << std::endl;
    postorderBFS_oneStack(root.get());
    std::cout << std::endl;

}

// Recursive inorder traversal
void Tree::inorderDFS(const Node* node) const {
    if (!node) return;
    inorderDFS(node->left.get());
    std::cout << node->data << " ";
    inorderDFS(node->right.get());
}

// Recursive preorder traversal
void Tree::preorderDFS(const Node* node) const {
    if (!node) return;
    std::cout << node->data << " ";
    preorderDFS(node->left.get());
    preorderDFS(node->right.get());
}

// Recursive postorder traversal
void Tree::postorderDFS(const Node* node) const {
    if (!node) return;
    postorderDFS(node->left.get());
    postorderDFS(node->right.get());
    std::cout << node->data << " ";
}

// Levelorder traversal
void Tree::levelorderTraversal() const {
    levelorderBFS(root.get());
    std::cout << std::endl;
}

void Tree::miscBFSTraversal() const {
    std::cout << "Reverse level order Traversal" << std::endl;
    reverselevelorderBFS(root.get());
    std::cout << std::endl;
    std::cout << "zig zag level order Traversal" << std::endl;
    spirallevelorderBFS_QueueStack(root.get());
    std::cout << std::endl;
    spirallevelorderBFS_TwoStacks(root.get());
    std::cout << std::endl;
    
}

void Tree::build_depth(int n) {
    root = buildDFS(1,n);
}

std::unique_ptr<Node> Tree::buildDFS(int index, int n) {
    if (index > n)
        return nullptr;
    count = n;
    auto node = std::make_unique<Node>(index);
    node->left = buildDFS(2*index, n);
    node->right = buildDFS(2*index+1, n);
    return node; // move returned automatically (RVO)
}

void Tree::build_breadth(int n) {
    root = buildBFS(n);
}

std::unique_ptr<Node> Tree::buildBFS(int n) {
    if (n <= 0 ) return nullptr;
    count = n;
    auto localroot = std::make_unique<Node>(1);
    Queue<Node*> q(n);
    q.enqueue(localroot.get());
    int i = 2;
    while (i <= n && !q.isEmpty())
    {
        auto node = q.dequeue();
        if (i <= n) {
            node->left = std::make_unique<Node>(i++);
            q.enqueue(node->left.get());
        }
        if (i <= n) {
            node->right = std::make_unique<Node>(i++);
            q.enqueue(node->right.get());
        }
    }
    return localroot;
}

void Tree::levelorderBFS(const Node* node) const {
    if (!node) return;
    Queue<const Node*> q(count);
    q.enqueue(root.get());
    while (!q.isEmpty()) {
        const Node *curr = q.dequeue();
        std::cout << curr->data << " ";
        if (curr->left) { 
            q.enqueue(curr->left.get());
        }
        if (curr->right) {
            q.enqueue(curr->right.get());
        }
    }
}

void Tree::inorderBFS(const Node* node) const
{
    if (!node) return;
    Stack<Node*> s;
    Node *curr = const_cast<Node*>(node);
    while (curr != nullptr || !s.isEmpty()) {
        while (curr != nullptr) {
            s.push(curr);
            curr = curr->left.get();
        }
    
        curr = s.top();
        s.pop();
        std::cout << curr->data << " ";
        curr = curr->right.get();   
    } 
}

void Tree::preorderBFS(const Node* node) const
{
    if (!node) return;
    Stack<Node*> s;
    Node *curr = const_cast<Node*>(node);
    s.push(curr);
    while ( !s.isEmpty()) {
            curr = s.top();
            s.pop();
            std::cout << curr->data << " ";
            if (curr->right) s.push(curr->right.get());
            if (curr->left) s.push(curr->left.get());
    }
}

void Tree::postorderBFS(const Node* node) const
{
    if (!node) return;
    Stack<Node*> s1, s2;
    Node *curr = const_cast<Node*>(node);
    s1.push(curr);
    while (!s1.isEmpty()) {
            curr = s1.top();
            s1.pop();
            s2.push(curr);
            if (curr->left) s1.push(curr->left.get());
            if (curr->right) s1.push(curr->right.get());
    }
    while (!s2.isEmpty()) {
        curr = s2.top();
        s2.pop();
        std::cout << curr->data << " ";
    }
}

void Tree::postorderBFS_oneStack(const Node* node) const
{
    if (!node) return;
    Stack<Node*> s;
    Node *curr = const_cast<Node*>(node);
    Node *lastVisited = nullptr;
    while (curr != nullptr || !s.isEmpty()) {
        if (curr != nullptr) {
            s.push(curr);
            curr = curr->left.get();
        }else {
            Node* peek = s.top();
            if (lastVisited != peek->right.get() && peek->right != nullptr) {
                curr = peek->right.get();
            }
            else
            {
                std::cout << peek->data << " ";
                lastVisited = peek;
                s.pop();
            }
        }
    }
}

void Tree::reverselevelorderBFS(const Node* node) const {
    if (!node) return;
    Queue<const Node*> q(count);
    Stack<const Node*> s;
    const Node* curr;
    q.enqueue(root.get());
    while (!q.isEmpty()) {
        curr = q.dequeue();
        s.push(curr);
        if (curr->right) {
            q.enqueue(curr->right.get());
        }
        if (curr->left) {
            q.enqueue(curr->left.get());
        }
    }
    while (!s.isEmpty()) {
        curr = s.top();
        s.pop(); 
        std::cout << curr->data << " ";
    }
}

void Tree::spirallevelorderBFS_QueueStack(const Node* node) const {
    if (!node) return;
    bool leftToRight = true;
    Queue<const Node*> q(count);
    const Node* curr;
    q.enqueue(root.get());

    while (!q.isEmpty()) {
        int size = q.size();

        std::vector<int> level(size);
        for (int i = 0; i < size; ++i) {
            curr = q.dequeue();
            int index = leftToRight ? i : (size - 1 - i);
            level[index] = curr->data;
            if (curr->left) q.enqueue(curr->left.get());
            if (curr->right) q.enqueue(curr->right.get());
        }
        // print current level
        for (int val : level)
            std::cout << val << " ";
        
        // flip direction
        leftToRight = !leftToRight;
    }
}

void Tree::spirallevelorderBFS_TwoStacks(const Node* node) const {
    if (!node) return;
    Stack<const Node*> s1;
    Stack<const Node*> s2;
    const Node* curr = nullptr;
    s1.push (root.get());
    while (!s1.isEmpty() || !s2.isEmpty()) {
        while (!s1.isEmpty()) {
            curr = s1.top(); s1.pop();
            std::cout << curr->data << " ";
            if (curr->left) s2.push(curr->left.get());
            if (curr->right) s2.push(curr->right.get());
        }
        while (!s2.isEmpty()) {
            curr = s2.top(); s2.pop();
            std::cout << curr->data << " ";
            if (curr->right) s1.push(curr->right.get());
            if (curr->left) s1.push(curr->left.get());
        }
    }
}

void Tree::printLeftBoundary(const Node* node) const {
    if (!node) return;
    const Node* curr = node;
    if (curr->left) {
        std::cout << curr->data << " ";
        printLeftBoundary(curr->left.get());
    }else if (curr->right) {
        std::cout << curr->data << " ";
        printLeftBoundary(curr->right.get());
    }
}

void Tree::printRightBoundary(const Node* node) const {
    if (!node) return;
    const Node* curr = node;
    if (curr->right) {
        printLeftBoundary(curr->right.get());
        std::cout << curr->data << " ";
    }else if (curr->left) {
        printLeftBoundary(curr->left.get());
        std::cout << curr->data << " ";
    }
}

void Tree::printLeaves(const Node* node) const {
    if (!node) return;
    printLeaves(node->left.get());
    if (!node->left && !node->right)
        std::cout << node->data << " ";
    printLeaves(node->right.get());
}

void Tree::printBoundary() const {

    std::cout << "Print Boundary" << std::endl;
    std::cout << root->data << " ";  // Step 1: Root

    // Step 2: Left boundary
    printLeftBoundary(root->left.get());
    
    // Step 3: All leaves
    printLeaves(root->left.get());
    printLeaves(root->right.get());
    
    // Step 4: Right boundary (in reverse)
    printRightBoundary(root->right.get());
    std::cout << std:: endl;
}

void Tree::heightOfTree()
{
    std::cout << "heightR is " << heightOfNodeR(root.get()) << std::endl;
    std::cout << "heightI is " << heightOfNodeI(root.get()) << std::endl;
}

int Tree::heightOfNodeR(const Node* node) const
{
    if (!node) return 0;
    int leftH = heightOfNodeR(node->left.get());
    int rightH = heightOfNodeR(node->right.get());
    return 1 + std::max(leftH, rightH);
}

int Tree::heightOfNodeI(const Node* root) const {
    if (!root) return -1;
    Queue<const Node*> q(count);
    q.enqueue(root);
    int height = 0;

    while (!q.isEmpty()) {
        int levelSize = q.size();
        while (levelSize--) {
            const Node* node = q.dequeue();
            if (node->left) q.enqueue(node->left.get());
            if (node->right) q.enqueue(node->right.get());
        }
        height++;
    }
    return height;
}

int Tree::depthOfNodeR(const Node* root, int x, int level) const
{
    if (!root)
        return -1; // node not found

    if (root->data == x)
        return level;

    int left = depthOfNodeR(root->left.get(), x, level + 1);
    if (left != -1)
        return left;

    return depthOfNodeR(root->right.get(), x, level + 1);
}

int Tree::depthOfNodeI(const Node* root, int target) const {
    if (!root) return -1;

    Queue<const Node*> q(100);
    q.enqueue(root);
    int depth = 0;

    while (!q.isEmpty()) {
        int levelSize = q.size();  // all nodes at current level

        for (int i = 0; i < levelSize; ++i) {
            const Node* node = q.dequeue();

            if (node->data == target)
                return depth; // Found target node

            if (node->left)
                q.enqueue(node->left.get());
            if (node->right)
                q.enqueue(node->right.get());
        }
        depth++; // move to next level
    }

    return -1; // Node not found
}

void Tree::depthOfTree()
{
    std::cout << "depthR is " << depthOfNodeR(root.get(), 31, 0) << std::endl;
    std::cout << "depthI is " << depthOfNodeI(root.get(), 31) << std::endl;
}

int Tree::getMaxWidth(const Node* root) const {
    if (!root) return 0;

    Queue<const Node*> q(count);
    q.enqueue(root);
    int maxWidth = 0;

    while (!q.isEmpty()) {
        int count = q.size();
        maxWidth = std::max(maxWidth, count);

        while (count--) {
            const Node* temp = q.dequeue();

            if (temp->left) q.enqueue(temp->left.get());
            if (temp->right) q.enqueue(temp->right.get());
        }
    }
    return maxWidth;
}


void Tree::widthOfTree()
{
    std::cout << "Width of Tree Interactive " << getMaxWidth(root.get()) << std::endl;
}

int Tree::heightDiameter(const Node* root, int& diameter) const{
    if (!root) return 0;

    int leftHeight = heightDiameter(root->left.get(), diameter);
    int rightHeight = heightDiameter(root->right.get(), diameter);

    // Update the diameter at each node
    diameter = std::max(diameter, leftHeight + rightHeight + 1);

    return 1 + std::max(leftHeight, rightHeight);
}

int Tree::getDiameter(const Node* root) const {
    int diameter = 0;
    heightDiameter(root, diameter);
    return diameter;
}

void Tree::diameterOfTree()
{
     std::cout << "Diameter of Tree " << getDiameter(root.get()) << std::endl;
}

void Tree::properties()
{
     heightOfTree();
     depthOfTree();
     diameterOfTree();
     widthOfTree();
}
