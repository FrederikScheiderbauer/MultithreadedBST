#include "../headers/multithreadedBST.h"
#include <memory>

MultiThreadedBST::MultiThreadedBST(int workerCount) {
    const auto nThreads = std::thread::hardware_concurrency();
    if(nThreads < workerCount) {
        std::cout <<"Only a maximum of " << nThreads << " Threads available" << std::endl;
    }
    int threadCount = std::min((int)nThreads,workerCount); 
    tmng = std::make_unique<ThreadManager>(threadCount);
}

MultiThreadedBST::~MultiThreadedBST() {
    tmng->stop();
}

void MultiThreadedBST::bulkInsert(std::vector<std::pair<int,int>> elements) {
    //check if BST is empty, create rootNode if so

    if(root == nullptr) {
        root = std::make_unique<BSTNode>(elements[0].first,elements[0].second);
    }
    std::atomic_int  indexCounter = 1;
    InsertTask insert(root.get(),&elements[0],indexCounter,elements.size());
    tmng->runTask(insert);
    //std::cout << indexCounter << std::endl;
    //Once a root node is guaranteed we
}


std::vector<std::optional<int>> MultiThreadedBST::bulkSearch(std::vector<int> keys) {  
    results.resize(keys.size(),false);
    std::atomic_int  indexCounter = 0;
    SearchTask search(root.get(),&keys[0],results,keys.size(),indexCounter);
    tmng->runTask(search);
    return results;
}