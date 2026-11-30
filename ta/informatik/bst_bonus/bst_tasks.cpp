// Übernommen von der Vorlesung Datenstrukturen und Algorithmen FS 2026, ETH Zürich
#include <cassert>

#include "bst.h"

// POST: Inserts new_key into the tree, if not already present.
//       Returns true iff new_key was inserted.
//       Maintains the binary search-tree invariant.
bool Node::insert(int new_key) {
    return false; // TODO: Replace with your solution
}

// POST: Prints the tree's keys in preorder traversal to out.
void Node::print_preorder(std::ostream& out) const {
  out << key << " ";
  if (this->left != nullptr) this->left-> print_preorder(out);
  if (this->right!= nullptr) this->right->print_preorder(out);
}

// POST: Returns true iff the tree contains search_key.
bool Node::contains(int search_key) const {
    return false; // TODO: Replace with your solution}
}

// PRE:  this->key != remove_key, i.e. remove_key may be contained in this node's
//       subtrees, but not in this node directly.
// POST: If this tree contained remove_key, then the corresponding node was 
//       removed, replaced by its symmetric successor, and true is returned.
//       Otherwise, nothing was changed, and false is returned.
//       Maintains the binary search-tree invariant.
bool Node::remove(int remove_key) {
  assert(this->key != remove_key);
  return false; // TODO: Replace with your solution
}
