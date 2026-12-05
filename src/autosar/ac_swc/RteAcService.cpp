#include "RteAcPorts.hpp"

namespace ac {
void publishAcState(const RteAcPorts::StatePort publish,
                    const AirConditioningState& state) {
    if (publish != nullptr) {
        publish(state);
    }
}
}
