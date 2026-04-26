find_package(GTest CONFIG REQUIRED)

include(GoogleTest)

# wrapper smoke tests（仅验证 abyssal 自己的契约，不重复测 spdlog 行为）
add_executable(unit_tests
    unit/test_log_level.cpp
    unit/test_logger_config.cpp
    unit/test_init_shutdown.cpp
)
target_link_libraries(unit_tests PRIVATE abyssal GTest::gtest GTest::gtest_main)
target_include_directories(unit_tests PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
gtest_discover_tests(unit_tests
    PROPERTIES LABELS "unit"
    DISCOVERY_TIMEOUT 30
)
