add_library(abyssal logger.cpp)
target_include_directories(abyssal PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_compile_features(abyssal PUBLIC cxx_std_17)
target_link_libraries(abyssal PUBLIC spdlog::spdlog)
