cmake_minimum_required(VERSION 3.25)

project(Ib.C.Api.Client
    VERSION 0.1.0
    DESCRIPTION "Ib.C.Api.Client static library"
    LANGUAGES CXX
)

add_library(Ib.C.Api.Client STATIC)
add_library(Ib.C.Api.Client::Ib.C.Api.Client ALIAS Ib.C.Api.Client)

target_sources(Ib.C.Api.Client
    PRIVATE
        src/Client.cpp
)

target_include_directories(Ib.C.Api.Client
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
)

target_compile_features(Ib.C.Api.Client PUBLIC cxx_std_23)

set_target_properties(Ib.C.Api.Client PROPERTIES
    CXX_STANDARD_REQUIRED ON
    CXX_EXTENSIONS OFF
)
