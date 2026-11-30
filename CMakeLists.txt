cmake_minimum_required(VERSION 3.16)
project(QuantumShield VERSION 0.1.0 LANGUAGES CXX)

add_library(quantumshield STATIC src/verify.cpp)
target_include_directories(quantumshield PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/include")
target_compile_features(quantumshield PUBLIC cxx_std_20)
set_target_properties(quantumshield PROPERTIES CXX_EXTENSIONS OFF)

include(CTest)
if(BUILD_TESTING)
    add_executable(quantumshield_verify_tests tests/verify_tests.cpp)
    target_link_libraries(quantumshield_verify_tests PRIVATE quantumshield)
    add_test(NAME quantumshield.verify_contract COMMAND quantumshield_verify_tests)
endif()
