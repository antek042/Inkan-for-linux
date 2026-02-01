# Testy dla InkanForLinux
add_executable(
  device_test
  device_test.cpp
  ../src/device.cpp
)

target_include_directories(device_test PRIVATE ../inc)

target_link_libraries(
  device_test
  GTest::gtest_main
)

add_custom_command(TARGET device_test POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
    ${CMAKE_CURRENT_SOURCE_DIR}/device_test_get_files_files
    ${CMAKE_CURRENT_BINARY_DIR}/device_test_get_files_files
    ${CMAKE_CURRENT_SOURCE_DIR}/device_test_copy_files
    ${CMAKE_CURRENT_BINARY_DIR}/device_test_copy_files
    COMMENT "Copying test data files"
)

include(GoogleTest)
gtest_discover_tests(device_test)
