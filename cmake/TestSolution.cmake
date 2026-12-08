set(COMMON_FLAGS
  "-Wall -Werror -Wextra -Wpedantic -Wno-gnu-string-literal-operator-template -Wno-c2y-extensions -fno-builtin-std-forward_like")

# if(CMAKE_CXX_COMPILER_ID STREQUAL "Clang")
#   # Workaround for https://github.com/llvm/llvm-project/issues/92315
#   string(APPEND COMMON_FLAGS " -fexperimental-new-constant-interpreter")
# endif()

function(add_shad_executable NAME)
  add_executable(${NAME} ${ARGN})
  set_target_properties(${NAME} PROPERTIES COMPILE_FLAGS
  "${COMMON_FLAGS}")
endfunction()

function(add_shad_library NAME)
  add_library(${NAME} ${ARGN})
  set_target_properties(${NAME} PROPERTIES COMPILE_FLAGS
  "${COMMON_FLAGS}")
endfunction()

function(add_shad_shared_library NAME)
  add_library(${NAME} SHARED ${ARGN})
  set_target_properties(${NAME} PROPERTIES COMPILE_FLAGS
  "${COMMON_FLAGS}")
endfunction()

function(add_catch TARGET)
  add_shad_executable(${TARGET} ${ARGN})
  target_link_libraries(${TARGET} PRIVATE Catch2::Catch2WithMain)
endfunction()
