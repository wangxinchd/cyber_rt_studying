cmake_minimum_required(VERSION 3.5.1)


project(class11_01_test_reflection)

set(CMAKE_CXX_STANDARD 14)
include_directories(${CMAKE_SOURCE_DIR})

set(PROTO_DIR ${CMAKE_SOURCE_DIR}/examples/class11_protobuf_reflection/class11_01_test_reflection/proto)

file(GLOB PROTO_FILES "${PROTO_DIR}/*.proto")

set(PROTO_SRCS "")
set(PROTO_HDRS "")

foreach(proto ${PROTO_FILES})
    get_filename_component(name ${proto} NAME_WE)

    set(cc_file "${PROTO_DIR}/${name}.pb.cc")
    set(h_file  "${PROTO_DIR}/${name}.pb.h")

    list(APPEND PROTO_SRCS ${cc_file})
    list(APPEND PROTO_HDRS ${h_file})

    add_custom_command(
        OUTPUT ${cc_file} ${h_file}
        COMMAND ${CMAKE_SOURCE_DIR}/env/bin/protoc
                -I=${PROTO_DIR}
                --cpp_out=${PROTO_DIR}
                --python_out=${PROTO_DIR}
                ${proto}
        DEPENDS ${proto}
        COMMENT "Generating ${name}.pb.cc"
    )
endforeach()


set(INSTALL_PATH ${CMAKE_SOURCE_DIR}/../install)
include_directories(${Protobuf_INCLUDE_DIRS})
add_executable(class11_01_test_reflection class11_01_test_reflection.cc ${PROTO_SRCS})
target_link_libraries(class11_01_test_reflection protobuf)
install(TARGETS class11_01_test_reflection
    ARCHIVE DESTINATION ${INSTALL_PATH}/examples/class11_protobuf_reflection/class11_01_test_reflection/lib
    LIBRARY DESTINATION ${INSTALL_PATH}/examples/class11_protobuf_reflection/class11_01_test_reflection/lib
    RUNTIME DESTINATION ${INSTALL_PATH}/examples/class11_protobuf_reflection/class11_01_test_reflection/bin
)