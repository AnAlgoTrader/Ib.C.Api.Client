cmake_minimum_required(VERSION 3.25)

project(Ib.C.Api.Root
    VERSION 0.1.0
    DESCRIPTION "IBKR API rewrite workspace"
    LANGUAGES CXX
)

option(IBKR_BUILD_EXAMPLES "Build example executables" ON)

add_subdirectory(library)

if(IBKR_BUILD_EXAMPLES)
    add_subdirectory(examples)
endif()
