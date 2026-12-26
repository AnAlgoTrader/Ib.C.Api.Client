cmake_minimum_required(VERSION 3.20)

project(Ib.Cpp.Api.Client LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_POSITION_INDEPENDENT_CODE ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# ---------------------------------------------------------------------------
# Protobuf
# ---------------------------------------------------------------------------
# Support both CONFIG-based (modern protobuf) and MODULE-based CMake packages.
find_package(Protobuf CONFIG QUIET)
if(NOT Protobuf_FOUND)
find_package(Protobuf MODULE QUIET)
endif()
if(NOT Protobuf_FOUND)
find_package(Protobuf REQUIRED)
endif()

if(TARGET protobuf::protoc)
set(IBKR_PROTOC_EXECUTABLE protobuf::protoc)
elseif(DEFINED Protobuf_PROTOC_EXECUTABLE)
set(IBKR_PROTOC_EXECUTABLE "${Protobuf_PROTOC_EXECUTABLE}")
else()
message(FATAL_ERROR "protoc executable not found. Install protobuf compiler tools.")
endif()

# ---------------------------------------------------------------------------
# Proto definitions (IBKR/provided schema lives in ../proto)
# ---------------------------------------------------------------------------
get_filename_component(IBKR_PROTO_DIR "${CMAKE_CURRENT_SOURCE_DIR}/../proto" ABSOLUTE)
file(GLOB IBKR_PROTO_FILES CONFIGURE_DEPENDS "${IBKR_PROTO_DIR}/*.proto")

if(NOT IBKR_PROTO_FILES)
message(FATAL_ERROR "No .proto files found in ${IBKR_PROTO_DIR}")
endif()

set(IBKR_PROTO_GENERATED_DIR "${CMAKE_CURRENT_BINARY_DIR}/proto")
file(MAKE_DIRECTORY "${IBKR_PROTO_GENERATED_DIR}")

set(IBKR_PROTO_SRCS)
set(IBKR_PROTO_HDRS)
foreach(proto_file IN LISTS IBKR_PROTO_FILES)
get_filename_component(proto_name "${proto_file}" NAME_WE)
list(APPEND IBKR_PROTO_SRCS "${IBKR_PROTO_GENERATED_DIR}/${proto_name}.pb.cc")
list(APPEND IBKR_PROTO_HDRS "${IBKR_PROTO_GENERATED_DIR}/${proto_name}.pb.h")
endforeach()

add_custom_command(
OUTPUT ${IBKR_PROTO_SRCS} ${IBKR_PROTO_HDRS}
COMMAND ${CMAKE_COMMAND} -E make_directory "${IBKR_PROTO_GENERATED_DIR}"
COMMAND ${IBKR_PROTOC_EXECUTABLE}
--cpp_out=${IBKR_PROTO_GENERATED_DIR}
-I ${IBKR_PROTO_DIR}
${IBKR_PROTO_FILES}
DEPENDS ${IBKR_PROTO_FILES}
COMMENT "Generating C++ sources from IBKR proto definitions"
VERBATIM
)

add_custom_target(ibkr_proto_generate DEPENDS ${IBKR_PROTO_SRCS} ${IBKR_PROTO_HDRS})

set_source_files_properties(${IBKR_PROTO_SRCS} ${IBKR_PROTO_HDRS} PROPERTIES GENERATED TRUE)

# Generated protobuf C++ bindings (built as part of the Ib.Cpp.Api.Client library build)
add_library(ibkr_proto STATIC ${IBKR_PROTO_SRCS} ${IBKR_PROTO_HDRS})
add_library(Ib.Cpp.Api.Client::proto ALIAS ibkr_proto)
add_dependencies(ibkr_proto ibkr_proto_generate)

target_include_directories(ibkr_proto
PUBLIC
"${IBKR_PROTO_GENERATED_DIR}"
)

if(TARGET protobuf::libprotobuf)
target_link_libraries(ibkr_proto PUBLIC protobuf::libprotobuf)
elseif(TARGET Protobuf::libprotobuf)
target_link_libraries(ibkr_proto PUBLIC Protobuf::libprotobuf)
else()
target_link_libraries(ibkr_proto PUBLIC ${Protobuf_LIBRARIES})
target_include_directories(ibkr_proto PUBLIC ${Protobuf_INCLUDE_DIRS})
endif()

# On some platforms protobuf requires threads.
find_package(Threads QUIET)
if(TARGET Threads::Threads)
target_link_libraries(ibkr_proto PUBLIC Threads::Threads)
endif()

# ---------------------------------------------------------------------------
# Client library (protobuf-only, organized by business domain)
# ---------------------------------------------------------------------------
add_library(ib_client STATIC
    src/IbClient.cpp
    src/core/MessageDispatcher.cpp
    src/core/MessageFramer.cpp
    src/core/ObserverRegistry.cpp
    src/core/SocketTransport.cpp
    src/session/SessionMessageDecoder.cpp
    src/session/SessionService.cpp
)
add_library(Ib.Cpp.Api.Client::client ALIAS ib_client)

target_include_directories(ib_client
    PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/include"
)
target_link_libraries(ib_client PUBLIC Ib.Cpp.Api.Client::proto)

# Convenience aggregate target for the project name.
add_custom_target(Ib.Cpp.Api.Client ALL DEPENDS ib_client)

# Example showing observer registration and connect/startApi.
add_executable(ib_connect_example examples/ConnectExample.cpp)
target_link_libraries(ib_connect_example PRIVATE ib_client)

message(STATUS "IBKR proto dir: ${IBKR_PROTO_DIR}")
list(LENGTH IBKR_PROTO_FILES IBKR_PROTO_COUNT)
message(STATUS "IBKR proto count: ${IBKR_PROTO_COUNT}")