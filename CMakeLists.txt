cmake_minimum_required(VERSION 3.22)
project(MSFS_controller)

set(CMAKE_CXX_STANDARD 23)

# Google Test setup
include(FetchContent)
FetchContent_Declare(
    googletest
    URL https://github.com/google/googletest/archive/refs/tags/v1.14.0.zip
)
# For Windows: Prevent overriding the parent project's compiler/linker settings
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)
enable_testing()

# SimConnect SDK paths
set(SIMCONNECT_SDK_PATH "C:/MSFS 2024 SDK/SimConnect SDK")
set(SIMCONNECT_INCLUDE_DIR "${SIMCONNECT_SDK_PATH}/include")
set(SIMCONNECT_LIB_DIR "${SIMCONNECT_SDK_PATH}/lib")

# Include directories
include_directories("${SIMCONNECT_INCLUDE_DIR}")

# Add all source files
add_executable(MSFS_controller
    SimConnectClient.cpp
    SimConnectClient.h
    HeadingReader.cpp
    HeadingReader.h
    AutopilotController.cpp
    AutopilotController.h
    GameClient.h
    NewMain.cpp
    serial/Serial.h
    serial/SerialUpdatesSender.h
    serial/SerialCommandDiff.h
    serial/CommandProcessor.h
    tcp/TcpServer.h
    autopilot/AutopilotManager.h
    autopilot/DependencyResolver.h
    autopilot/MSFSDependencyResolver.h
    autopilot/FakeDependencyResolver.h
    autopilot/rw/AutopilotReader.h
    autopilot/rw/AutopilotWriter.h
    autopilot/rw/AutopilotWriteField.h
    autopilot/rw/AutopilotValues.h
    autopilot/rw/AircractNameProvider.h
    autopilot/rw/InputEventsProvider.h
    autopilot/rw/MSFSAutopilotReader.h
    autopilot/rw/MSFSAutopilotWriter.h
    autopilot/rw/MSFSAircraftNameProvider.h
    autopilot/rw/MSFSInputEventsProvider.h
    autopilot/rw/FakeAircraftNameProvider.h
    autopilot/rw/FakeAutopilotReader.h
    autopilot/rw/FakeAutopilotWriter.h
    autopilot/rw/FakeInputEventsProvider.h
    autopilot/sdk/DoubleValue.h
    autopilot/sdk/SdkConnectionMutex.h
    autopilot/sdk/SdkReadConnection.h
    autopilot/sdk/SdkWriteConnection.h
    aircrafts/AutopilotWriter737.h
    aircrafts/VisionJetWriter.h
    aircrafts/AirbusWriter.h
    aircrafts/Airbus320Writer.h
)

target_include_directories(MSFS_controller PRIVATE "${SIMCONNECT_INCLUDE_DIR}")

# Link against SimConnect and Windows libraries
target_link_libraries(MSFS_controller
    ${SIMCONNECT_LIB_DIR}/SimConnect.lib
    shlwapi
    user32
    Ws2_32
)

if(MINGW)
    target_link_options(MSFS_controller PRIVATE -static-libgcc -static-libstdc++ -Wl,-Bstatic -lwinpthread -Wl,-Bdynamic)
endif()

# Copy SimConnect.dll and MinGW runtime dlls to output directory after build
add_custom_command(TARGET MSFS_controller POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
    "${SIMCONNECT_LIB_DIR}/SimConnect.dll"
    $<TARGET_FILE_DIR:MSFS_controller>
)

if(MINGW)
    get_filename_component(MINGW_BIN_DIR "${CMAKE_CXX_COMPILER}" DIRECTORY)
    if(EXISTS "${MINGW_BIN_DIR}/libwinpthread-1.dll")
        add_custom_command(TARGET MSFS_controller POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_if_different
            "${MINGW_BIN_DIR}/libwinpthread-1.dll"
            $<TARGET_FILE_DIR:MSFS_controller>
        )
    endif()
endif()

# Tests
add_executable(SerialCommandDiffTest
    tests/SerialCommandDiffTest.cpp
    serial/SerialCommandDiff.h
)
target_link_libraries(SerialCommandDiffTest GTest::gtest_main)

include(GoogleTest)
gtest_discover_tests(SerialCommandDiffTest DISCOVERY_MODE PRE_TEST)
