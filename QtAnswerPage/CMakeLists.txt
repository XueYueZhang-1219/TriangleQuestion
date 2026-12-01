cmake_minimum_required(VERSION 3.21)
project(QtAnswerPage LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets)
qt_standard_project_setup()

set(question_model "${CMAKE_CURRENT_SOURCE_DIR}/../Experiment6_FileStreams")

qt_add_executable(QtAnswerPage WIN32
    main.cpp
    answerwindow.h
    answerwindow.cpp
    answerwindow.ui
    "${question_model}/QuestionBank.cpp"
    "${question_model}/ShapeQuestion.cpp"
)
target_include_directories(QtAnswerPage PRIVATE "${question_model}")
target_link_libraries(QtAnswerPage PRIVATE Qt6::Widgets)

if(MSVC)
    target_compile_options(QtAnswerPage PRIVATE /utf-8)
endif()
