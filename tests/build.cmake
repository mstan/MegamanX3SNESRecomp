include(${SNESRECOMP_ROOT}/runner/cmake/mmx_state_tests.cmake)
snesrecomp_target_mmx_state_tests(MegaManX3SNESRecomp ${CMAKE_CURRENT_SOURCE_DIR}/src/main.c)
if(TARGET mmx_state_tests)
    target_compile_definitions(mmx_state_tests PRIVATE
        MMX_SHARED_STATE_TEST="${SNESRECOMP_ROOT}/runner/tests/mmx_state_runtime.c")
    get_target_property(_state_sources mmx_state_tests SOURCES)
    list(REMOVE_ITEM _state_sources "${SNESRECOMP_RUNNER_ROOT}/tests/mmx_state_runtime.c")
    list(APPEND _state_sources tests/mmx_state_runtime.c)
    set_property(TARGET mmx_state_tests PROPERTY SOURCES "${_state_sources}")
endif()



if(BUILD_TESTING)
    add_executable(x3_coop_test tests/x3_coop_test.c src/x3_coop.c)
    target_include_directories(x3_coop_test PRIVATE src)
    add_test(NAME x3_coop_contract COMMAND x3_coop_test)
    find_package(Python3 QUIET COMPONENTS Interpreter)
    if(Python3_Interpreter_FOUND)
        add_test(NAME x3_coop_generation_hooks
            COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/test_coop_hooks.py")
    endif()
    add_subdirectory(${SNESRECOMP_ROOT}/runner/tests/diagnostics diagnostic-writer-tests)
endif()
