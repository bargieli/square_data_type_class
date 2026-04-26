cmake_minimum_required(VERSION 3.11.0)
project(kwadrat VERSION 0.1.0)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED True)

include(FetchContent)
FetchContent_Declare( 
   googletest
   GIT_REPOSITORY      https://github.com/google/googletest.git
   GIT_TAG main
)
FetchContent_MakeAvailable(googletest)

set(FRACTION_LIB_SOURCES KwadratLib/Kwadrat.cpp KwadratLib/Kwadrat.h)
set(FRACTION_APP_SOURCES KwadratApp/main.cpp)
set(FRACTION_TESTS_SOURCES KwadratTest/KwadratTest.cpp)

add_executable(kwadratApp ${FRACTION_APP_SOURCES} ${FRACTION_LIB_SOURCES})

add_executable(kwadratTest ${FRACTION_TESTS_SOURCES} ${FRACTION_LIB_SOURCES})
target_link_libraries(kwadratTest GTest::gtest_main)
