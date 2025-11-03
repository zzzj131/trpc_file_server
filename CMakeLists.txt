# Version 
cmake_minimum_required(VERSION 3.14)

#---------------------------------------------------------------------------------------
# Necessary compile env setting
#---------------------------------------------------------------------------------------
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# (1) Set TRPC root path
set(TRPC_ROOT_PATH ${CMAKE_CURRENT_SOURCE_DIR}/../trpc-cpp)

# (2) Load config and utils
include(${TRPC_ROOT_PATH}/cmake/config/trpc_config.cmake)
include(${TRPC_ROOT_PATH}/cmake/tools/trpc_utils.cmake)

#---------------------------------------------------------------------------------------
# Project Definition
#---------------------------------------------------------------------------------------
project(file_server)

# (3) Add headers and libs paths
include_directories(
  ${INCLUDE_PATHS}
  ${CMAKE_CURRENT_BINARY_DIR}
  ${TRPC_ROOT_PATH}/trpc/util/http
  ${CURL_INCLUDE_DIRS}
)
link_directories(${LIBRARY_PATHS} ${TRPC_ROOT_PATH}/build/lib)

# (4) Set project dependency libs
find_package(CURL REQUIRED)
set(LIBRARY trpc ${LIBS_BASIC} ${CURL_LIBRARIES})

# Set the paths of protoc and trpc_cpp_plugin
set(PB_PROTOC ${TRPC_ROOT_PATH}/build/bin/protoc)
set(TRPC_CPP_PLUGIN ${TRPC_ROOT_PATH}/build/bin/trpc_cpp_plugin)

# Generate TRPC Protocol files
COMPILE_PROTO(OUT_PB_SRCS "${TRPC_ROOT_PATH}/trpc/trpc.proto" ${PB_PROTOC} ${TRPC_ROOT_PATH})
TRPC_COMPILE_PROTO(OUT_TRPC_PB_SRCS "${TRPC_ROOT_PATH}/trpc/trpc.proto" ${PB_PROTOC} ${TRPC_CPP_PLUGIN} ${TRPC_ROOT_PATH})

# Create the file server target
add_executable(file_server
  file_service.cc
  file_service.h
  main.cc
  ${OUT_PB_SRCS}
  ${OUT_TRPC_PB_SRCS}
)

# Link against libraries
target_link_libraries(file_server ${LIBRARY})