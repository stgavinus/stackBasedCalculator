add_library(core
    Character_Stack.cpp
    Double_Stack.cpp
    infixToPostfix.cpp
    postfixEvaluator.cpp
)

target_include_directories(core PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

if(MSVC)
    target_compile_options(core PRIVATE /W4)
else()
    target_compile_options(core PRIVATE -Wall -Wextra)
endif()