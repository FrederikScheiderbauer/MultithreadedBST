#ifndef BSTNODE
#define BSTNODE

#include <memory>
#include <mutex>
class BSTNode {
    public:
        BSTNode(int key, int value) : key(key),value(value),left(nullptr),right(nullptr) {};
        ~BSTNode() { delete left; delete right;};
        BSTNode* left;
        BSTNode* right;
        int key;
        int value;
        std::mutex Nodemutex;
    private:


};

#endif