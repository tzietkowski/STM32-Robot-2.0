include(FetchContent)
FetchContent_Declare(unity
    GIT_REPOSITORY https://github.com/ThrowTheSwitch/Unity.git
    GIT_TAG v2.6.1
    GIT_SHALLOW TRUE)
FetchContent_Declare(googletest
    GIT_REPOSITORY https://github.com/google/googletest.git
    GIT_TAG v1.17.0
    GIT_SHALLOW TRUE)
set(INSTALL_GTEST OFF)
FetchContent_MakeAvailable(unity googletest)

add_executable(unity_smoke unity_smoke.c)
target_link_libraries(unity_smoke PRIVATE unity::framework robot_logic)
add_test(NAME unity.smoke COMMAND unity_smoke)

add_executable(cpp_smoke cpp_smoke.cpp)
target_link_libraries(cpp_smoke PRIVATE GTest::gmock_main robot_logic)
include(GoogleTest)
gtest_discover_tests(cpp_smoke)
set(motor_driver_dir "${PROJECT_SOURCE_DIR}/firmware/drivers/motor")
set(encoder_dir "${PROJECT_SOURCE_DIR}/firmware/drivers/encoder")
add_executable(test_motor_driver test_motor_driver.cpp test_interrupt_uart.cpp "${motor_driver_dir}/motor_driver.cpp" "${encoder_dir}/encoder.cpp")
target_include_directories(test_motor_driver PRIVATE "${encoder_dir}")
target_include_directories(test_motor_driver PRIVATE fake_hal "${motor_driver_dir}" "${PROJECT_SOURCE_DIR}/firmware/app")
target_link_libraries(test_motor_driver PRIVATE GTest::gtest_main)
gtest_discover_tests(test_motor_driver)
add_executable(test_motor test_motor.c)
target_link_libraries(test_motor PRIVATE unity::framework robot_logic)
add_test(NAME unity.motor COMMAND test_motor)



option(ROBOT_ENABLE_ASSERTION_PROBE "Register an intentionally failing Unity test" OFF)
if(ROBOT_ENABLE_ASSERTION_PROBE)
    add_test(NAME unity.assertion_probe COMMAND unity_smoke --fail)
endif()
