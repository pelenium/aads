#include <iostream>
#include <vector>

using std::cin;
using std::cout;
using std::vector;

struct Node {
  int value;
  int height;

  Node* left;
  Node* right;

  Node(int value) {
    this->value = value;
    height = 1;
    left = nullptr;
    right = nullptr;
  }

  int GetBalance() const {
    int l = this->left != nullptr ? left->height : 0;
    int r = this->right != nullptr ? right->height : 0;

    return r - l;
  }

  void UpdateHeight() {
    int l = this->left != nullptr ? left->height : 0;
    int r = this->right != nullptr ? right->height : 0;
    this->height = l >= r ? (l + 1) : (r + 1);
  }
};

struct AVL {
  // vector<Node> nodes = {};
  Node* root = nullptr;

  static Node* RRotate(Node* z) {
    Node* y = z->left;
    Node* b = y->right;

    z->left = b;
    y->right = z;

    z->UpdateHeight();
    y->UpdateHeight();

    return y;
  }

  static Node* LRotate(Node* z) {
    Node* y = z->right;
    Node* b = y->left;

    z->right = b;
    y->left = z;

    z->UpdateHeight();
    y->UpdateHeight();

    return y;
  }

  static Node* Rebalance(Node* n) {
    n->UpdateHeight();

    int balance = n->GetBalance();

    if (balance == -2) {
      if (n->left->GetBalance() > 0) {
        n->left = LRotate(n->left);
      }
      return RRotate(n);
    }
    if (balance == 2) {
      if (n->right->GetBalance() < 0) {
        n->right = RRotate(n->right);
      }
      return LRotate(n);
    }

    return n;
  }

  Node* Add(Node* n, int value) {
    if (n == nullptr) {
      return new Node(value);
    }

    if (value < n->value) {
      n->left = Add(n->left, value);
    } else if (value > n->value) {
      n->right = Add(n->right, value);
    }

    return Rebalance(n);
  }

  static int LowerBound(Node* n, int value) {
    int ans = -1;

    while (n != nullptr) {
      if (n->value >= value) {
        ans = n->value;
        n = n->left;
      } else {
        n = n->right;
      }
    }

    return ans;
  }

  static void Clear(Node* n) {
    if (n == nullptr) {
      return;
    }

    Clear(n->left);
    Clear(n->right);

    delete n;
  }
};

const long long cMod = 1e9;

int main() {
  int n;
  cin >> n;

  AVL tree;
  long long y = 0;
  for (int i = 0; i < n; i++) {
    char c;
    cin >> c;
    if (c == '+') {
      long long x;
      cin >> x;
      tree.root = tree.Add(tree.root, static_cast<int>((x + y) % cMod));
      y = 0;
    } else {
      long long x;
      cin >> x;
      y = AVL::LowerBound(tree.root, x);
      cout << y << '\n';
    }
  }

  AVL::Clear(tree.root);
}