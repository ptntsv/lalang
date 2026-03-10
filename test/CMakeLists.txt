include(FetchContent)
FetchContent_Declare(
  googletest
  URL https://github.com/google/googletest/archive/03597a01ee50ed33e9dfd640b249b4be3799d395.zip
)
FetchContent_MakeAvailable(googletest)
enable_testing()

add_executable(
  lexer_test
  lexer_test.cpp
)

add_executable(
  parser_test
  parser_test.cpp
)

target_link_libraries(
  lexer_test
  lexer
  GTest::gtest_main
)

target_link_libraries(
  parser_test
  parser
  lexer
  GTest::gtest_main
)

include(GoogleTest)
gtest_discover_tests(lexer_test)
gtest_discover_tests(parser_test)
