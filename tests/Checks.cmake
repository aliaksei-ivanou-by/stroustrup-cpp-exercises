if(ENABLE_SANITIZERS AND NOT CMAKE_SYSTEM_NAME STREQUAL "Linux")
    message(FATAL_ERROR "Sanitizer tests require Linux")
endif()

foreach(id IN ITEMS 02_01 03_02 03_04 03_05 03_06 03_08 04_13 04_14 08_00_01_use
        09_00_01 11_02 17_02 17_08 18_08_1 18_08_2 18_08_3 18_10_1 18_10_2
        19_16 24_00_02 25_00_04 27_00_01_cat 27_00_02_my_strcpy 27_00_04_print_char
        27_01 27_14 27_15_16)
    set(target task_${id})
    if(TARGET ${target})
        if(ENABLE_SANITIZERS)
            target_compile_options(${target} PRIVATE -fsanitize=address,undefined
                -fno-sanitize-recover=all -fno-omit-frame-pointer)
            target_link_options(${target} PRIVATE -fsanitize=address,undefined)
        endif()
        add_test(NAME ${target} COMMAND Python3::Interpreter
            "${CMAKE_CURRENT_LIST_DIR}/examples.py" ${id} "$<TARGET_FILE:${target}>")
        set_tests_properties(${target} PROPERTIES TIMEOUT 20)
    endif()
endforeach()

if(TARGET graph_demo)
    add_test(NAME graph_startup COMMAND graph_demo --smoke-test)
    set_tests_properties(graph_startup PROPERTIES TIMEOUT 15 LABELS gui)
endif()

if(TARGET task_25_00_02)
    add_test(NAME shape_references COMMAND task_25_00_02 --smoke-test)
    set_tests_properties(shape_references PROPERTIES TIMEOUT 15 LABELS gui)
endif()
