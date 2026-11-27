#include <iostream>
#include <queue>
using namespace std;
class NodeTree {
 public:
  int data;
  NodeTree *left;
  NodeTree *right;
  NodeTree(int data) {
    this->data = data;
    this->left = NULL;
    this->right = NULL;
  }
};
class Tree {
  NodeTree *root;  // Parent Start of Tree
  NodeTree *getNodeByData(int data) {
    NodeTree *current = root;
    while (current != NULL) {
      if (data == current->data) {
        return current;
      } else if (data > current->data) {
        current = current->right;
      } else {
        current = current->left;
      }
    }
    return NULL;
  }
  NodeTree *getParent(int data) {
    NodeTree *current = getNodeByData(data);
    if (current == NULL || current == root) {
      return NULL;
    } else {
      NodeTree *parent = root;  // Counter
      while (parent != NULL) {
        if (parent->left == current || parent->right == current) {
          return parent;
        } else {
          // JUMP ==> check data ??
          if (current->data > parent->data) {
            parent = parent->right;
          } else {
            parent = parent->left;
          }
        }
      }
    }
  }

 public:
  Tree() { root = NULL; }
  NodeTree *getRoot() { return root; }
  void add(int data) {
    // Create Node
    NodeTree *newNode = new NodeTree(data);
    // Tree Empty
    if (root == NULL) {
      root = newNode;
      root->left = NULL;
      root->right = NULL;
    } else {
      // Tree Not Empty
      NodeTree *current = root;
      NodeTree *parent = NULL;
      while (current != NULL) {
        parent = current;
        if (data < current->data) {
          current = current->left;
        } else if (data == current->data) {
          delete newNode;
          return;
        } else  //(data >current->data)
        {
          current = current->right;
        }
      }
      if (parent != NULL) {
        if (data > parent->data) {
          parent->right = newNode;
        } else {
          parent->left = newNode;
        }
      }
    }
  }

  bool getNodeData(int data) {
    NodeTree *current = getNodeByData(data);
    if (current != NULL) {
      return true;
    } else {
      return false;
    }
  }
  int getParentData(int data) {
    NodeTree *current = getParent(data);
    if (current != NULL) {
      return current->data;
    } else {
      return -1;
    }
  }
  NodeTree *maxRight(int data) {
    NodeTree *current = getNodeByData(data);
    // Root
    if (current == NULL) {
      return NULL;
    }
    while (current->right != NULL) {
      current = current->right;
    }

    return current;
  }
  int maxRightData(int data) {
    NodeTree *current = maxRight(data);
    if (current == NULL) {
      return -1;
    } else {
      return current->data;
    }
  }

  void removeNode(int data) {
    NodeTree *current = getNodeByData(data);
    if (current == NULL) {
      return;
    }
    if (current == root) {
      // ROOT Only
      if (current->right == NULL && current->left == NULL) {
        root = NULL;
      } else if (current->right == NULL) {  // ROOT & leftSide
        root = root->left;

      } else if (current->left == NULL) {  // Root & Right Side
        root = root->right;
      } else {
        NodeTree *newRoot = root->left;                    // Arwa
        NodeTree *maxRightNode = maxRight(newRoot->data);  // Skills
        maxRightNode->right = root->right;                 // Team2
        root = newRoot;                                    //
      }

      // RooT Right Side &Left Side

    } else if (current->right == NULL && current->left == NULL) {
      NodeTree *parent = getParent(current->data);

      if (parent->left == current)
        parent->left = NULL;
      else
        parent->right = NULL;

    } else if (current->right == NULL || current->left == NULL) {
      NodeTree *parent = getParent(current->data);
      NodeTree *child;
      if (current->left != NULL) {
        child = current->left;
      } else {
        child = current->right;
      }

      if (parent->left == current) {
        parent->left = child;
      } else {
        parent->right = child;
      }
    } else {
      NodeTree *parent = getParent(current->data);
      NodeTree *maxRightNode = current->left;
      NodeTree *maxParent = current;

      while (maxRightNode->right != NULL) {
        maxParent = maxRightNode;
        maxRightNode = maxRightNode->right;
      }
      if (maxParent != current) {
        maxParent->right = maxRightNode->left;
        maxRightNode->left = current->left;
      }

      maxRightNode->right = current->right;

      if (parent->left == current) {
        parent->left = maxRightNode;
      } else {
        parent->right = maxRightNode;
      }
    }
    delete current;
  }
};
void DisplayLDR(NodeTree *r) {
  NodeTree *current = r;
  if (current == NULL) {
    return;
  }
  DisplayLDR(current->left);
  cout << current->data << endl;
  DisplayLDR(current->right);
}
int Height(NodeTree *r) {
  NodeTree *current = r;
  if (current == NULL) {
    return 0;
  }

  return 1 + max(Height(current->left), Height(current->right));
}
int heightQueue(NodeTree *r) {
  NodeTree *R = r;
  int height = 0;
  if (R == NULL) {
    return 0;
  }
  queue<NodeTree *> q;
  q.push(R);

  while (!q.empty()) {
    int level = q.size();
    for (int i = 0; i < level; i++) {
      NodeTree *current = q.front();
      q.pop();
      if (current->left) {
        q.push(current->left);
      }
      if (current->right) {
        q.push(current->right);
      }
    }
    height++;
  }
  return height;
}
int main() {
  Tree t;
  t.add(50);
  t.add(50);
  t.add(40);
  t.add(30);
  t.add(45);
  t.add(60);
  t.add(70);
  t.add(65);
  int parentData = t.getParentData(60);
  cout << t.getParentData(60) << endl;
  cout << t.getParentData(50) << endl;
  cout << t.getParentData(65) << endl;
  cout << t.getParentData(45) << endl;
  t.getNodeData(60) ? cout << "Found" << endl : cout << "NotFound" << endl;
  t.getNodeData(50) ? cout << "Found" << endl : cout << "NotFound" << endl;
  t.getNodeData(30) ? cout << "Found" << endl : cout << "NotFound" << endl;
  t.getNodeData(100) ? cout << "Found" << endl : cout << "NotFound" << endl;
  cout << t.maxRightData(40) << endl;
  cout << t.maxRightData(50) << endl;
  cout << t.maxRightData(30) << endl;
  t.removeNode(40);
  cout << t.getParentData(30) << endl;
  cout << "The Full BST in LDR is: " << endl;
  DisplayLDR(t.getRoot());
  cout << " The Height of this tree is : " << Height(t.getRoot()) << endl;
  cout << " The Height of this tree using Queue is : "
       << heightQueue(t.getRoot()) << endl;
  return 0;
}