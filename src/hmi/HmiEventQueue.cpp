#include "hmi/HmiEventQueue.hpp"

namespace ac {
void HmiEventQueue::enqueue(ControlRequest request) {
    queue_.push(request);
}

bool HmiEventQueue::dequeue(ControlRequest& request) {
    if (queue_.empty()) {
        return false;
    }
    request = queue_.front();
    queue_.pop();
    return true;
}

bool HmiEventQueue::empty() const noexcept {
    return queue_.empty();
}
}
