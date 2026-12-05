#pragma once

#include "hmi/HmiIpcTypes.hpp"
#include <queue>

namespace ac {
class HmiEventQueue {
public:
    void enqueue(ControlRequest request);
    bool dequeue(ControlRequest& request);
    bool empty() const noexcept;

private:
    std::queue<ControlRequest> queue_;
};
}
