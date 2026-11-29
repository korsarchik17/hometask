# Каждая сортировка тестируется в отдельном exe-файле
set(SORT_NAMES
    bubble_sort_classic
    bubble_sort_no_swapped_opt
    bubble_sort_bound_opt
    shaker_sort
    shaker_sort_bound_opt
    odd_even_sort
    comb_sort
    selection_sort
    insertion_sort
    insertion_sort_binary
    shell_sort
    quick_sort_median3
    merge_sort
    heap_sort
)

foreach(name IN LISTS SORT_NAMES)
    set(SOURCES test_${name}.cpp test_utils.hpp)

    add_executable(test_${name} ${SOURCES})

    target_link_libraries(test_${name}
        gtest
        ${SORT_LIB}
    )

    add_test(NAME test_${name} COMMAND test_${name})
endforeach()
