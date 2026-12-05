#pragma once

#include "ac/dto/ControlRequest.hpp"

namespace ac {
class RequestArbiter {
public:
    const ControlRequest* arbitrate(const ControlRequest& temperature,
                                    const ControlRequest& fan) noexcept;
};
}
