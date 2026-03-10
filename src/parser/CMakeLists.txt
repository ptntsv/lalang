file(GLOB NODES_LIST CONFIGURE_DEPENDS "nodes/*.cpp")
set(SRC_LIST parser.cpp)
add_library(parser ${SRC_LIST} ${NODES_LIST})
target_link_libraries(parser GTest::gtest_main)
