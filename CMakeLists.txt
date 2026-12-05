cmake_minimum_required(VERSION 3.16)
project(AcControlModule LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include(cmake/GoogleTest.cmake)

enable_testing()
add_library(ac_control
    src/ac/ValueValidation.cpp
    src/ac/RequestArbiter.cpp
    src/ac/Statechart.cpp
    src/ac/TemperatureControl.cpp
    src/ac/FanControl.cpp
    src/ac/RecirculationControl.cpp
    src/ac/CompressorWatchdog.cpp
    src/ac/FaultDegradation.cpp
    src/ac/DtcState.cpp
    src/ac/IndependentFaultHandling.cpp
    src/hmi/HmiEventQueue.cpp
    src/hmi/HmiIpcAdapter.cpp
    src/autosar/nvm/InMemoryNvmPreferenceService.cpp
    src/autosar/nvm/NvmPreferenceRestore.cpp
    src/autosar/dcm/InMemoryDtcService.cpp
    src/autosar/can/CompressorFeedbackAdapter.cpp
    src/autosar/can/CompressorCommandAdapter.cpp
    src/autosar/dcm/DtcReporter.cpp
)
target_include_directories(ac_control PUBLIC src)

add_executable(ac_control_tests
    tests/unit/ac/TemperatureControlTest.cpp
    tests/unit/ac/FanControlTest.cpp
    tests/unit/ac/RecirculationControlTest.cpp
    tests/unit/ac/CompressorWatchdogTest.cpp
    tests/unit/ac/AcControlTest.cpp
    tests/unit/ac/NvmPreferenceTest.cpp
    tests/unit/ac/RequestPriorityTest.cpp
    tests/unit/hmi/HmiIpcContractTest.cpp
)
target_link_libraries(ac_control_tests PRIVATE ac_control GTest::gtest_main)
add_test(NAME ac_control_tests COMMAND ac_control_tests)
