#pragma once

#include "ac/dto/DiagnosticState.hpp"

namespace ac {
class DtcService {
public:
    virtual ~DtcService() = default;
    virtual void setActive(const DiagnosticState& state) noexcept = 0;
    virtual void clear(const char* dtc_id) noexcept = 0;
};
}
