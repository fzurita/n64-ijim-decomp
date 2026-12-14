# Pure host substrate unit tests for the static recompilation runtime.
# No retail ROM or copyrighted guest code required (test_loader runs automatically
# when ../decomp/build/ijim_game.elf has been built).

set(IJIM_ELF_PATH "${CMAKE_SOURCE_DIR}/../decomp/build/ijim_game.elf"
    CACHE FILEPATH "Path to decomp-built ijim_game.elf (optional for test_loader)")

add_executable(test_mem test_mem.c)
target_link_libraries(test_mem PRIVATE ijim_substrate)
add_test(NAME substrate_mem COMMAND test_mem)

add_executable(test_os test_os.c)
target_link_libraries(test_os PRIVATE ijim_substrate)
add_test(NAME substrate_os COMMAND test_os)

add_executable(test_ai_si test_ai_si.c)
target_link_libraries(test_ai_si PRIVATE ijim_substrate)
add_test(NAME substrate_ai_si COMMAND test_ai_si)

add_executable(test_task_intf test_task_intf.c)
target_link_libraries(test_task_intf PRIVATE ijim_substrate)
add_test(NAME substrate_task_intf COMMAND test_task_intf)

add_executable(test_si_padport test_si_padport.c)
target_link_libraries(test_si_padport PRIVATE ijim_substrate)
add_test(NAME si_padport COMMAND test_si_padport)

add_executable(test_si_fidelity_cr458 test_si_fidelity_cr458.c)
target_link_libraries(test_si_fidelity_cr458 PRIVATE ijim_substrate)
add_test(NAME si_fidelity COMMAND test_si_fidelity_cr458)

add_executable(test_si_padstick test_si_padstick.c)
target_link_libraries(test_si_padstick PRIVATE ijim_substrate m)
add_test(NAME si_padstick COMMAND test_si_padstick)

add_executable(test_boot_tvtype test_boot_tvtype.c)
target_link_libraries(test_boot_tvtype PRIVATE ijim_firmware ijim_substrate)
add_test(NAME boot_tvtype COMMAND test_boot_tvtype)

add_executable(test_ckpt test_ckpt.c ${CMAKE_SOURCE_DIR}/src/app/ijim_ckpt.c)
target_link_libraries(test_ckpt PRIVATE
    ijim_exec_core ijim_substrate ijim_os_sched ijim_os_green
    ijim_devwin ijim_rspexec m)
target_include_directories(test_ckpt PRIVATE ${CMAKE_SOURCE_DIR}/src)
add_test(NAME ckpt_roundtrip COMMAND test_ckpt)

if(EXISTS "${IJIM_ELF_PATH}")
    add_executable(test_loader test_loader.c)
    target_link_libraries(test_loader PRIVATE ijim_substrate)
    target_compile_definitions(test_loader PRIVATE IJIM_V2_ELF_PATH="${IJIM_ELF_PATH}")
    add_test(NAME elf_loader COMMAND test_loader)
endif()
