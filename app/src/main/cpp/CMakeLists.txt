cmake_minimum_required(VERSION 3.22.1)

project("security-validator")

add_library(
        security-validator
        SHARED
        native-validator.cpp)

find_library(
        log-lib
        log)

target_link_libraries(
        security-validator
        ${log-lib})