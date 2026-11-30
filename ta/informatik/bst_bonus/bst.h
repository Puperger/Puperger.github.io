// Übernommen von der Vorlesung Datenstrukturen und Algorithmen FS 2026, ETH Zürich
#pragma once

#include <iostream>
#include <string>

struct Node {
  int key;      // Key, i.e. value stored in this node
  Node* left;   // Left child, i.e. root of left subtree
  Node* right;  // Right child, i.e. root of right subtree

  Node(int key, Node* left, Node* right);
  Node(int key);

  bool contains(int search_key) const;

  bool insert(int new_key);

  bool remove(int remove_key);

  void print_preorder(std::ostream& out) const;

  void pretty(std::ostream& out, int level, std::string& prefix, const std::string& location) const;

  static Node* symmetric_successor(Node* root);

  ~Node();
};

class BST {
  Node* root;

 public:
  BST();

  bool contains(int key) const;

  bool insert(int key);

  bool remove(int key);

  void print_preorder(std::ostream& out) const;

  void pretty(std::ostream& out) const;

  void clear();

  ~BST();
};
