// Übernommen von der Vorlesung Datenstrukturen und Algorithmen FS 2026, ETH Zürich
#include "bst.h"

#include <cassert>
#include <iostream>
#include <string>

// This file contains the implementation of several Node member functions,
// and all BST member functions. You don't necessarily need to look at
// the BST members.
// The remaining implementation (your tasks) are in file bst_tasks.cpp.

// -------------- member functions struct Node --------------

// Primary Node constructor
Node::Node(int key, Node* left, Node* right) : key(key), left(left), right(right) {}

// Auxilliary constructor, for convenience
Node::Node(int key) : Node(key, nullptr, nullptr) {}

// Pretty-prints the tree rooted at this node.
// You don't need to understand this code, but feel free to study it nonetheless.
void Node::pretty(std::ostream& out,
                  int level,
                  std::string& prefix,
                  const std::string& location) const {
  if (left != nullptr) {
    std::string suffix = location == "right" ? "  │ " : "    ";
    prefix.append(suffix);
    left->pretty(out, level + 1, prefix, "left");
    prefix.erase(std::ssize(prefix) - std::ssize(suffix));
  }

  out << prefix;
  if (location == "root") {
    out << "  ── ";
  } else if (location == "left") {
    out << "  ┌─ ";
  } else {
    out << "  └─ ";
  }

  out << key << '\n';

  if (right != nullptr) {
    std::string suffix = location == "left" ? "  │ " : "    ";
    prefix.append(suffix);
    right->pretty(out, level + 1, prefix, "right");
    prefix.erase(std::ssize(prefix) - std::ssize(suffix));
  }
}

// PRE:  root != nullptr
// POST: If the given root has only one child, its only child is returned
//       Otherwise the symmetric successor is determined, removed from its context
//       i.e. from the subtree of root where the symmetric successor was found
//       and the symmetric successor then is configured to replace the given root
// note that the name of the function is misleading and will be changed in future iterations
// of this course.
Node* Node::symmetric_successor(Node* root) {
  assert(root != nullptr);

  // If there's at most one child node, it must be the symmetric successor,
  // and we're done right away.
  if (root->left == nullptr) {
    return root->right;
  }
  if (root->right == nullptr) {
    return root->left;
  }

  // Otherwise, the symmetric successor must be the left-most element of
  // root's right subtree. We use curr to descend down the tree, and parent
  // will have parent->left == curr (if parent != nullptr). parent is needed
  // for removing the eventually found symmetric successor from its context.
  Node* curr = root->right;
  Node* parent = nullptr;

  // Descend leftwards. After the loop, curr is the symmetric successor.
  while (curr->left != nullptr) {
    parent = curr;
    curr = curr->left;
  }

  // Remove the symmetric successor from its context, if necessary.
  if (parent != nullptr) {
    parent->left = curr->right;
    curr->right = root->right;
  }

  curr->left = root->left;
  return curr;
}

// Destructor. All transitive children are recursively deleted.
Node::~Node() {
  delete left;
  delete right;
}

// -------------- member functions class BST --------------

// Constructor, creates an empty binary search tree
BST::BST() : root(nullptr) {}

// Returns true iff the BST contains the given key.
bool BST::contains(int key) const { return root == nullptr ? false : root->contains(key); }

// Returns true iff the given key was inserted into the BST.
bool BST::insert(int key) {
  if (root == nullptr) {
    root = new Node(key);
    return true;
  } else {
    return root->insert(key);
  }
}

// Returns true iff the given key was removed from the BST.
bool BST::remove(int key) {
  if (root == nullptr) {
    return false;
  } else if (root->key == key) {
    Node* old_root = root;
    root = Node::symmetric_successor(root);
    old_root->left = nullptr;
    old_root->right = nullptr;
    delete old_root;
    return true;
  } else {
    return root->remove(key);
  }
}

// Prints the preorder-traversal of the BST to out.
void BST::print_preorder(std::ostream& out) const {
  if (root != nullptr) {
    root->print_preorder(out);
    out << '\n';
  }
}

// Pretty-prints a graphical representation of the BST to out.
void BST::pretty(std::ostream& out) const {
  if (root == nullptr) {
    std::cout << "<empty tree>\n";
  } else {
    std::string prefix = "";
    root->pretty(out, 0, prefix, "root");
  }
}

// Clears the BST, i.e. resets it to empty.
void BST::clear() {
  delete root;
  root = nullptr;
}

// Deconstructor
BST::~BST() { clear(); }
