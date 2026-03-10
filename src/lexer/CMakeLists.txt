set(SRC_LIST lexer.cpp)
add_library(lexer ${SRC_LIST})
target_link_libraries(lexer GTest::gtest_main)
