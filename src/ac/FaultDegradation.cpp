#include "ac/FaultDegradation.hpp"

namespace ac {
void FaultDegradation::enter(Statechart& statechart) noexcept {
    statechart.enterFaultDegraded();
}
}
