cmake_minimum_required(VERSION 3.25)

project(Ib.C.Api.Client
    VERSION 0.1.0
    DESCRIPTION "Ib.C.Api.Client static library"
    LANGUAGES CXX
)

find_package(Protobuf REQUIRED)

set(PROTO_SOURCE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/proto")
set(PROTO_GENERATED_DIR "${CMAKE_CURRENT_BINARY_DIR}/generated/proto")

file(GLOB PROTO_FILES CONFIGURE_DEPENDS "${PROTO_SOURCE_DIR}/*.proto")
if(NOT PROTO_FILES)
    message(FATAL_ERROR "No .proto files found in ${PROTO_SOURCE_DIR}")
endif()

set(PROTO_GENERATED_SOURCES)
set(PROTO_GENERATED_HEADERS)
foreach(proto_file IN LISTS PROTO_FILES)
    get_filename_component(proto_name "${proto_file}" NAME_WE)
    set(cc_file "${PROTO_GENERATED_DIR}/${proto_name}.pb.cc")
    set(h_file "${PROTO_GENERATED_DIR}/${proto_name}.pb.h")

    add_custom_command(
        OUTPUT "${cc_file}" "${h_file}"
        COMMAND "${CMAKE_COMMAND}" -E make_directory "${PROTO_GENERATED_DIR}"
        COMMAND protobuf::protoc
            --cpp_out="${PROTO_GENERATED_DIR}"
            -I "${PROTO_SOURCE_DIR}"
            "${proto_file}"
        DEPENDS "${proto_file}"
        COMMENT "Generating C++ for ${proto_name}.proto"
        VERBATIM
    )

    list(APPEND PROTO_GENERATED_SOURCES "${cc_file}")
    list(APPEND PROTO_GENERATED_HEADERS "${h_file}")
endforeach()

add_library(Ib.C.Api.Client STATIC)
add_library(Ib.C.Api.Client::Ib.C.Api.Client ALIAS Ib.C.Api.Client)

target_sources(Ib.C.Api.Client
    PRIVATE
        src/Client.cpp
        ${PROTO_GENERATED_SOURCES}
        ${PROTO_GENERATED_HEADERS}
)

target_include_directories(Ib.C.Api.Client
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
        $<BUILD_INTERFACE:${PROTO_GENERATED_DIR}>
)

target_link_libraries(Ib.C.Api.Client PUBLIC protobuf::libprotobuf)

target_compile_features(Ib.C.Api.Client PUBLIC cxx_std_23)

set_target_properties(Ib.C.Api.Client PROPERTIES
    CXX_STANDARD_REQUIRED ON
    CXX_EXTENSIONS OFF
)
