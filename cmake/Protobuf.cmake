if(NOT Protobuf_FOUND)
    message(STATUS "Building Protobuf from source")

    include(FetchContent)

    FetchContent_Declare(
        protobuf
        GIT_REPOSITORY https://github.com/protocolbuffers/protobuf.git
        GIT_TAG v21.12
        GIT_SHALLOW TRUE
    )

    FetchContent_MakeAvailable(protobuf)
    set(Protobuf_INCLUDE_DIR ${protobuf_SOURCE_DIR}/src)
    set(Protobuf_LIBRARIES protobuf::libprotobuf protobuf::libprotoc)
    set(Protobuf_PROTOC_EXECUTABLE $<TARGET_FILE:protoc>)

    find_package(Protobuf)
endif()

function(add_proto_library target_name proto_file)
    get_filename_component(ABS_FILE ${proto_file} ABSOLUTE)
    get_filename_component(FILE_WE ${proto_file} NAME_WE)

    set(PROTOC_GEN_RPC ${CMAKE_BINARY_DIR}/protoc_gen_rpc)
    set(HEADER ${CMAKE_CURRENT_BINARY_DIR}/${FILE_WE}.pb.h)
    set(SRC ${CMAKE_CURRENT_BINARY_DIR}/${FILE_WE}.pb.cc)

    add_custom_command(
        OUTPUT ${HEADER} ${SRC}
        COMMAND ${Protobuf_PROTOC_EXECUTABLE}
        ARGS --cpp_out=${CMAKE_CURRENT_BINARY_DIR}
             --rpc_out=${CMAKE_CURRENT_BINARY_DIR}
             --plugin=protoc-gen-rpc=${PROTOC_GEN_RPC}
             --proto_path=${CMAKE_CURRENT_SOURCE_DIR}
             ${ABS_FILE}
        DEPENDS ${ABS_FILE} ${Protobuf_PROTOC_EXECUTABLE} ${PROTOC_GEN_RPC}
        VERBATIM
    )

    add_library(${target_name} ${SRC})
    target_link_libraries(${target_name} PUBLIC cactus)
    target_include_directories(${target_name} SYSTEM PUBLIC ${CMAKE_BINARY_DIR}/tools)
    target_include_directories(${target_name} SYSTEM PUBLIC ${Protobuf_INCLUDE_DIRS})
endfunction()
