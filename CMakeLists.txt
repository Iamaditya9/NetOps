cmake_minimum_required(VERSION 3.16)
project(NetOps VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(netops_core STATIC
    src/Device.cpp
    src/Router.cpp
    src/Server.cpp
    src/Workstation.cpp
    src/Alert.cpp
    src/Incident.cpp
    src/Logger.cpp
    src/MonitoringEngine.cpp
    src/FileStore.cpp
    src/NetworkManager.cpp
)

target_include_directories(netops_core PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)

add_executable(netops src/main.cpp)
target_link_libraries(netops PRIVATE netops_core)

enable_testing()
add_executable(netops_tests tests/test_netops.cpp)
target_link_libraries(netops_tests PRIVATE netops_core)
add_test(NAME NetOpsUnitTests COMMAND netops_tests)
if(MINGW)
    target_link_options(netops PRIVATE -static -static-libgcc -static-libstdc++)
    target_link_options(netops_tests PRIVATE -static -static-libgcc -static-libstdc++)
endif()
