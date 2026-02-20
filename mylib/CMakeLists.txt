add_library(mylib logger.cpp)
target_include_directories(mylib PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_compile_features(mylib PUBLIC cxx_std_17)
target_link_libraries(mylib PUBLIC spdlog::spdlog)
