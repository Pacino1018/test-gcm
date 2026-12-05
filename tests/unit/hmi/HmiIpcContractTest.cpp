#include <gtest/gtest.h>
#include "hmi/HmiIpcAdapter.hpp"
#include "hmi/HmiEventQueue.hpp"

using namespace ac;

TEST(HmiIpcContractTest, QueuesAndDequeuesSequenceCorrelatedRequests) {
    HmiEventQueue queue;
    ControlRequest request;
    request.sequence_id = 42;
    request.control_type = ControlType::Temperature;
    request.requested_value = 24;

    queue.enqueue(request);
    ControlRequest received;
    EXPECT_TRUE(queue.dequeue(received));
    EXPECT_EQ(42U, received.sequence_id);
}

TEST(HmiIpcContractTest, PendingStatusTimesOutAfterDeadline) {
    ControlConfirmation confirmation;
    confirmation.status = ConfirmationStatus::Pending;
    EXPECT_FALSE(HmiIpcAdapter::isTimeout(confirmation, 499, 500));
    EXPECT_FALSE(HmiIpcAdapter::isTimeout(confirmation, 500, 500));
    EXPECT_TRUE(HmiIpcAdapter::isTimeout(confirmation, 501, 500));
}

TEST(HmiIpcContractTest, PublishesCorrelatedRequestAndStateNotifications) {
    ControlConfirmation confirmation;
    confirmation.sequence_id = 77;
    confirmation.status = ConfirmationStatus::Confirmed;
    confirmation.confirmed_value = 24;

    HmiRequestStatus request_status =
        HmiIpcAdapter::makeRequestStatus(confirmation);
    EXPECT_EQ(77U, request_status.confirmation.sequence_id);
    EXPECT_EQ(ConfirmationStatus::Confirmed,
              request_status.confirmation.status);

    AirConditioningState state;
    state.fan_control_available = false;
    HmiStateChanged changed = HmiIpcAdapter::makeStateChanged(state);
    EXPECT_FALSE(changed.state.fan_control_available);
}
