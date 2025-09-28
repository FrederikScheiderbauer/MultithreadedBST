#ifndef MULTITHREADEDBST
#define MULTITHREADEDBST

#include <mutex>
#include <optional>
#include <vector>
#include <utility>
#include "../headers/threadManager.h"
#include "../headers/BSTNode.h"
#include <memory>
#include <iostream>



class MultiThreadedBST {
    public:
        MultiThreadedBST(int workerCount);
        ~MultiThreadedBST();
        //static std::unique_ptr<std::optional<int>> searchResults;
        //static std::unique_ptr<int> searchKeys;
        void bulkInsert(std::vector<std::pair<int,int>>); // parameter: vector of key-value pairs
        std::vector<std::optional<int>> bulkSearch(std::vector<int>); // parameter: vector of keys | output: vector of optional ofvalues
    private:
        std::unique_ptr<BSTNode> root = nullptr;
        std::unique_ptr<ThreadManager> tmng;
        std::mutex BSTmutex;
        std::vector<std::optional<int>> results;
        void search(int key, int index);


};

struct SearchTask: public Task {
    SearchTask(BSTNode* root,int* keys,std::vector<std::optional<int>>& results, int size,std::atomic_int& index) : root(root),keys(keys),results(results),index(index),size(size) {};
    ~SearchTask() {}
    void run(int threadIndex, int threadCount) {
        int newIndex = index.fetch_add(1);
        while(newIndex < size) {
            //std::cout << "Hello from  Thread:" << threadIndex << "with atomic Index" << newIndex << std::endl;
            int key = keys[newIndex];
            BSTNode* curNode = root;
            bool foundOne = false;
            while(curNode != nullptr) {
                if(curNode->key == key) {
                    //std::cout << "found Key" << key << "with Value" << curNode->value << std::endl;
                    //found it!
                    //put Value into resultvector
                    results[newIndex] = curNode->value;// = curNode->value;
                    foundOne = true;
                    //if(results[newIndex] == curNode->value ) { 
                        //std::cout << results[newIndex].value() << std::endl;
                    //}
                    break;
                }
                if(key < curNode->key) {
                    curNode = curNode->left;
                } else {
                    curNode =  curNode->right;
                }
            }
            if(!foundOne) {
                results[newIndex] = 0;
            }
            
            newIndex = index.fetch_add(1);
        }
    }
    BSTNode* root;
    int* keys;
    std::vector<std::optional<int>>& results;
    std::atomic_int& index;
    int size;
};
struct InsertTask: public Task {
    InsertTask(BSTNode* root,std::pair<int,int>* keyVal,std::atomic_int& index, int size) : root(root),keyVal(keyVal), index(index),size(size) {};
    ~InsertTask() {}
    void run(int threadIndex, int threadCount) {
        
        int newIndex = index.fetch_add(1);
        

        while(newIndex < size) {
            BSTNode* curNode = root;
            std::pair<int,int>* newKeyVal = keyVal+newIndex;
            while(true) {
                if(curNode->Nodemutex.try_lock()) {
                    if(curNode->key == newKeyVal->first) {
                        curNode->value = newKeyVal->second;
                        curNode->Nodemutex.unlock();
                        break;
                    } else {
                        if(newKeyVal->first < curNode->key) {
                            if(curNode->left == nullptr) {
                                curNode->left = new BSTNode(newKeyVal->first,newKeyVal->second);
                                curNode->Nodemutex.unlock();
                                break;
                            } else {
                                BSTNode* nextNode = curNode->left;
                                curNode->Nodemutex.unlock();
                                curNode= nextNode;
                            }
                        } else {
                            if(curNode->right == nullptr) {
                                curNode->right = new BSTNode(newKeyVal->first,newKeyVal->second);
                                curNode->Nodemutex.unlock();
                                break;
                            } else {
                                BSTNode* nextNode = curNode->right;
                                curNode->Nodemutex.unlock();
                                curNode= nextNode;
                            }
                        }
                    }
                }
            }
            newIndex = index.fetch_add(1);
        }

    }
    std::pair<int,int>* keyVal;
    int size;
    std::atomic_int& index;
    BSTNode* root;
};

#endif