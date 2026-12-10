add_executable(ofk_tests test_kit.c)
target_link_libraries(ofk_tests PRIVATE thermal_indicator ofk_host_io)
add_test(NAME ofk_contracts COMMAND ofk_tests)
add_test(NAME ofk_host_demo COMMAND ofk_demo)
