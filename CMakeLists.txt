cmake_minimum_required(VERSION 3.25)

# Production code is C only; C++ is enabled just for the unit tests (see below).
project(motor_ctrl VERSION 0.1.0 DESCRIPTION "Golden Path sample component" LANGUAGES C)

option(MOTOR_CTRL_BUILD_TESTS "Build the unit tests" ${PROJECT_IS_TOP_LEVEL})
option(MOTOR_CTRL_WARNINGS_AS_ERRORS "Treat compiler warnings as errors" OFF)

add_library(motor_ctrl STATIC src/motor_ctrl.c)
add_library(motor_ctrl::motor_ctrl ALIAS motor_ctrl)
target_include_directories(motor_ctrl PUBLIC $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>)
target_compile_features(motor_ctrl PUBLIC c_std_11)
set_target_properties(motor_ctrl PROPERTIES C_EXTENSIONS OFF)
target_compile_options(motor_ctrl PRIVATE
  $<$<C_COMPILER_ID:GNU,Clang>:-Wall -Wextra -Wpedantic -Wconversion -Wshadow>
  $<$<BOOL:${MOTOR_CTRL_WARNINGS_AS_ERRORS}>:-Werror>
)

if(MOTOR_CTRL_BUILD_TESTS)
  enable_language(CXX)
  enable_testing()
  add_subdirectory(tests)
endif()
