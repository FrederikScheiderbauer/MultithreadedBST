#include "../headers/multithreadedBST.h"
#include <algorithm>
#include <iostream>
#include "../headers/threadManager.h"
#include <cstdlib>


struct Task1: public Task {
    void run(int threadIndex, int threadCount) {
        std::cout<<"hello from Thread:" << threadIndex <<std::endl;
    }
};
int numElements = 1000000;
int maxNum = numElements*2;

int genNum() {
    return std::rand() % maxNum;
}

int main() { 
    MultiThreadedBST* mbst = new MultiThreadedBST(4);

    std::vector<std::pair<int,int>> insertElements;
    
    for(int i = 0;i < numElements;i++) {
        insertElements.push_back(std::pair(std::rand() % maxNum,std::rand() % maxNum));
    }
    std::vector<int> keys(numElements);
    std::generate(keys.begin(),keys.end(),genNum);

    mbst->bulkInsert(insertElements);
    auto results = mbst->bulkSearch(keys);
    delete mbst;
    std::cout << "finished"<< std::endl;
    return 0;
}