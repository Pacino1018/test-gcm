#pragma once

#include "autosar/dcm/DtcService.hpp"
#include <set>
#include <string>

namespace ac {
class InMemoryDtcService final : public DtcService {
public:
    void setActive(const DiagnosticState& state) noexcept override;
    void clear(const char* dtc_id) noexcept override;
    bool isActive(const char* dtc_id) const noexcept;

private:
    std::set<std::string> active_;
};
}
