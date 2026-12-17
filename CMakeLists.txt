cmake_minimum_required(VERSION 3.16)
project(CsvTable LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 17)

add_executable(CsvTable CsvTable.cpp CsvTableImpl.cpp)
set_property(DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR} PROPERTY VS_STARTUP_PROJECT CsvTable)
set_target_properties(CsvTable PROPERTIES VS_DEBUGGER_WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}")

add_executable(test_csv test_csv.cpp CsvTableImpl.cpp)

foreach(tgt IN ITEMS CsvTable test_csv)
    if(MSVC)
        target_compile_options(${tgt} PRIVATE /W4 /utf-8)
    else()
        target_compile_options(${tgt} PRIVATE -Wall -Wextra)
    endif()
endforeach()

enable_testing()
add_test(NAME test_normal COMMAND test_csv normal WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}")
add_test(NAME test_empty COMMAND test_csv empty WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}")
add_test(NAME test_bad_row COMMAND test_csv bad_row WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}")
add_test(NAME test_missing_file COMMAND test_csv missing_file WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}")
add_test(NAME test_column_index COMMAND test_csv column_index WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}")
