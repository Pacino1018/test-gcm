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
    src/autosar/can/BcmRecirculationAdapter.cpp
    src/autosar/nvm/NvmPreferenceBlock.cpp
    src/autosar/ac_swc/RteAcService.cpp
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
    tests/unit/ac/FaultDegradationTest.cpp
    tests/unit/ac/DtcStateTest.cpp
    tests/unit/ac/IndependentFaultTest.cpp
    tests/unit/ac/BcmRecirculationTest.cpp
    tests/unit/ac/BoundaryOperationTest.cpp
)
target_link_libraries(ac_control_tests PRIVATE ac_control GTest::gtest_main)
add_test(NAME ac_control_tests COMMAND ac_control_tests)

find_program(MISRA_ANALYZER NAMES clang-tidy clang-tidy.exe)
if(MISRA_ANALYZER)
    add_custom_target(misra_cpp2023
        COMMAND ${MISRA_ANALYZER} -p build src/ac/*.cpp src/autosar/*.cpp src/hmi/*.cpp
        WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}
        COMMENT "Run MISRA C++ 2023-oriented clang-tidy analysis"
    )
else()
    add_custom_target(misra_cpp2023
        COMMAND ${CMAKE_COMMAND} -E echo "clang-tidy is unavailable"
        COMMENT "MISRA analyzer unavailable"
    )
endif()
