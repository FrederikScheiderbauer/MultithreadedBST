#ifndef THREADMANAGER
#define THREADMANAGER

#include <memory>
#include <vector>
#include <thread>
#include <mutex>
#include <condition_variable>
#include "../headers/BSTNode.h"

struct Task {
    virtual void run(int threadIndex, int threadCount) = 0;
};

struct ThreadManager {
private:
    std::vector<std::jthread> workers;
    std::vector<Task *> currentTask;
    std::mutex mutex;
    std::condition_variable cv;
    std::condition_variable workCompleted;
    bool isRunning = false;


    void ThreadBase(int index) {
        while (true) {
            {
                std::unique_lock lock(mutex);
                cv.wait(lock, [this, index]() {
                    return currentTask[index] != nullptr || !isRunning;
                });
                if (!isRunning) {
                    return;
                }
            }

            currentTask[index]->run(index, int(currentTask.size()));
            {
                std::unique_lock lock(mutex);
                currentTask[index] = nullptr;
            }

            workCompleted.notify_one();
        }
    }
    bool unlockedAllThreadsDone() const {
        for (int c = 0; c < int(currentTask.size()); c++) {
            if (currentTask[c]) {
                return false;
            }
        }
        return true;
    }
public:

    ThreadManager(int workerCount) : currentTask(workerCount, nullptr) {
        isRunning = true;
        // currentTask = std::vector<int>(size, element);
        // currentTask.resize(workerCount, nullptr);
        // currentTask.reserve(workerCount);
        for (int c = 0; c < workerCount; c++) {
            // currentTask.push_back(nullptr);
            workers.push_back(std::jthread(&ThreadManager::ThreadBase, this, c));
        }
    }
    void stop() {
        {
            std::unique_lock lock(mutex);
            isRunning = false;
        }
        cv.notify_all();
        workers.clear();
    }

    void runThreadsNoWait(Task &task) {
        {
            std::lock_guard lock(mutex);
            for (int c = 0; c < currentTask.size(); c++) {
                currentTask[c] = &task;
            }
        }
        
        cv.notify_all();
    }

    void runTask(Task &task) {
        runThreadsNoWait(task);
        if (!unlockedAllThreadsDone()) { // maybe not needed, possibly wrong
            std::unique_lock lock(mutex);
            // if (!unlockedAllThreadsDone()) { // not needed for sure
            workCompleted.wait(lock, [this] () {
                return unlockedAllThreadsDone();
            });
            //}
        }
    }
};

#endif