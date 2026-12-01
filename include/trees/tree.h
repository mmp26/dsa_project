#ifndef TREE_H
#define TREE_H

#include <iostream>

struct Node {
    int data;
    std::unique_ptr<Node> left;
    std::unique_ptr<Node> right;
    Node(int val) : data(val) {}
};

class Tree {
public:
    Tree();
    void inorderTraversal() const;
    void preorderTraversal() const;
    void postorderTraversal() const;
    void levelorderTraversal() const;
    void miscBFSTraversal() const;
    void printBoundary() const;
    void build_depth(int n);
    void build_breadth(int n);
    void heightOfTree();
    void depthOfTree();
    void widthOfTree();
    void diameterOfTree();
    void properties();
private:
    std::unique_ptr<Node> root;
    int count;
    std::unique_ptr<Node> buildDFS(int index, int n);
    std::unique_ptr<Node> buildBFS(int n);
    void inorderDFS(const Node* node) const;
    void preorderDFS(const Node* node) const;
    void postorderDFS(const Node* node) const;
    void levelorderBFS(const Node* node) const;
    void inorderBFS(const Node* node) const;
    void preorderBFS(const Node* node) const;
    void postorderBFS(const Node* node) const;
    void postorderBFS_oneStack(const Node* node) const;
    void reverselevelorderBFS(const Node* node) const;
    void spirallevelorderBFS_QueueStack(const Node* node) const;
    void spirallevelorderBFS_TwoStacks(const Node* root) const;
    void printLeftBoundary(const Node* node) const;
    void printRightBoundary(const Node* node) const;
    void printLeaves(const Node* node) const;
    int heightOfNodeR(const Node* node) const;
    int heightOfNodeI(const Node* node) const;
    int depthOfNodeR(const Node* node, int x, int level = 0) const;
    int depthOfNodeI(const Node* root, int x) const;
    int getMaxWidth(const Node* root) const;
    int heightDiameter(const Node* root, int& diameter) const;
    int getDiameter(const Node* root) const;
    
};

#endif

