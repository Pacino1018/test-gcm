#include <gtest/gtest.h>
#include "ac/DtcState.hpp"
#include "autosar/dcm/InMemoryDtcService.hpp"

using namespace ac;

TEST(DtcStateTest, ActivatesCompressorFeedbackDtc) {
    DiagnosticState state =
        DtcState::compressorFeedbackLost(500);
    InMemoryDtcService service;
    service.setActive(state);

    EXPECT_TRUE(service.isActive("C100_COMPR_FEEDBACK_LOST"));
}

TEST(DtcStateTest, ClearsDtcOnlyAfterRecoveryConfirmation) {
    DiagnosticState state =
        DtcState::compressorFeedbackLost(500);
    InMemoryDtcService service;
    service.setActive(state);
    DtcState::confirmRecovery(state);
    service.clear(state.dtc_id.c_str());

    EXPECT_FALSE(service.isActive("C100_COMPR_FEEDBACK_LOST"));
}
