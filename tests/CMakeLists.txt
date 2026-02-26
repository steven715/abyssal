find_package(GTest CONFIG REQUIRED)

include(GoogleTest)

# 单元测试
add_executable(unit_tests
    unit/test_log_level.cpp
    unit/test_logger_config.cpp
    unit/test_init_shutdown.cpp
    unit/test_log_functions.cpp
    unit/test_log_level_control.cpp
    unit/test_log_fmt.cpp
)
target_link_libraries(unit_tests PRIVATE mylib GTest::gtest GTest::gtest_main)
target_include_directories(unit_tests PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
gtest_discover_tests(unit_tests
    PROPERTIES LABELS "unit"
    DISCOVERY_TIMEOUT 30
)

# 集成测试
add_executable(integration_tests
    integration/test_async_logging.cpp
    integration/test_sync_logging.cpp
    integration/test_file_rotation.cpp
    integration/test_multithread.cpp
    integration/test_console_output.cpp
)
target_link_libraries(integration_tests PRIVATE mylib GTest::gtest GTest::gtest_main)
target_include_directories(integration_tests PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
gtest_discover_tests(integration_tests
    PROPERTIES LABELS "integration"
    DISCOVERY_TIMEOUT 30
)

# 边界测试
add_executable(edge_tests
    edge/test_edge_cases.cpp
)
target_link_libraries(edge_tests PRIVATE mylib GTest::gtest GTest::gtest_main)
target_include_directories(edge_tests PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
gtest_discover_tests(edge_tests
    PROPERTIES LABELS "edge"
    DISCOVERY_TIMEOUT 30
)
