#pragma once
#include <queue>
#include <mutex>
#include <string>

namespace globals {
    inline std::queue<std::string> script_queue;
    inline std::mutex queue_mtx;
}