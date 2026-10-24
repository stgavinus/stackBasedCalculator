include(FetchContent)

# doctest: a single-header C++ testing library, downloaded at configure time.
set(DOCTEST_WITH_TESTS OFF CACHE BOOL "" FORCE)
set(DOCTEST_WITH_MAIN_IN_STATIC_LIB OFF CACHE BOOL "" FORCE)
FetchContent_Declare(
    doctest
    GIT_REPOSITORY https://github.com/doctest/doctest.git
    GIT_TAG        v2.5.3
)
FetchContent_MakeAvailable(doctest)

add_executable(stack_tests StackTests.cpp)
target_link_libraries(stack_tests PRIVATE core doctest::doctest)
add_test(NAME stack_tests COMMAND stack_tests)

add_executable(converter_tests ConverterTests.cpp)
target_link_libraries(converter_tests PRIVATE core doctest::doctest)
add_test(NAME converter_tests COMMAND converter_tests)

# Enable once postfixEvaluator.h / .cpp are implemented:
# add_executable(evaluator_tests EvaluatorTests.cpp)
# target_link_libraries(evaluator_tests PRIVATE core doctest::doctest)
# add_test(NAME evaluator_tests COMMAND evaluator_tests)
