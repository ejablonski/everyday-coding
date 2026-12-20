add_executable(
    LeetCodeSolutions
    1.two_sum/1.two_sum_tests.cpp
    9.palindrom_number/9.palindrom_number_tests.cpp
    20.valid_parentheses/20.valid_parentheses_tests.cpp
    22.generate_parentheses/22.generate_parentheses_tests.cpp
    32.longest_valid_parentheses/32.longest_valid_parentheses_tests.cpp
    41.first_missing_positive/41.first_missing_positive_tests.cpp
    60.permutation_sequence/60.permutation_sequence_tests.cpp
    83.remove_duplicates_from_sorted_list/83.remove_duplicates_from_sorted_list_tests.cpp
    84.largest_rectangle_in_histogram/84.largest_rectangle_in_histogram_tests.cpp
    118.pascals_triangle/118.pascals_triangle_tests.cpp
    138.copy_list_with_random_pointer/138.copy_list_with_random_pointer_tests.cpp
    150.evaluate_reverse_polish_notation/150.evaluate_reverse_polish_notation_tests.cpp
    204.count_primes/204.count_primes_tests.cpp
    206.reverse_linked_list/206.reverse_linked_list_tests.cpp
    232.implement_queue_using_stacks/232.implement_queue_using_stacks_tests.cpp
    263.ugly_number/263.ugly_number_tests.cpp
    301.remove_invalid_parentheses/301.remove_invalid_parentheses_tests.cpp
    328.odd_even_linked_list/328.odd_even_linked_list_tests.cpp
    373.find_k_pairs_with_smallest_sums/373.find_k_pairs_with_smallest_sums_tests.cpp
    448.find_all_numbers_disappeared_in_an_array/448.find_all_numbers_disappeared_in_an_array_tests.cpp
    459.repeated_substring_pattern/459.repeated_substring_pattern_tests.cpp
    482.license_key_formatting/482.license_key_formatting_tests.cpp
    485.max_consecutive_ones/485.max_consecutive_ones_tests.cpp
    520.detect_capital/520.detect_capital_tests.cpp
    636.exclusive_time_of_functions/636.exclusive_time_of_functions_test.cpp
    645.set_mismatch/645.set_mismatch_tests.cpp
    678.valid_parenthesis_string/678.valid_parenthesis_string_tests.cpp
    686.repeated_string_match/686.repeated_string_match_tests.cpp
    724.find_the_pivot_integer/724.find_the_pivot_integer_tests.cpp
    728.self_dividing_numbers/728.self_dividing_numbers_tests.cpp
    739.daily_temperatures/739.daily_temperatures_tests.cpp
    796.rotate_string/796.rotate_string_tests.cpp
    831.masking_personal_information/831.masking_personal_information_tests.cpp
    856.score_of_parentheses/856.score_of_parentheses_tests.cpp
    921.minimum_add_to_make_parentheses_valid/921.minimum_add_to_make_parentheses_valid_tests.cpp
    1015.smallest_integer_divisible_by_k/1015.smallest_integer_divisible_by_k_tests.cpp
    1021.remove_outermost_parentheses/1021.remove_outermost_parentheses_tests.cpp
    1046.last_stone_weight/1046.last_stone_weight_tests.cpp
    1354.construct_target_array_with_multiple_sums/1354.construct_target_array_with_multiple_sums_tests.cpp
    1365.how_many_numbers_are_smaller_than_the_current_number/1365.how_many_numbers_are_smaller_than_the_current_number_tests.cpp
    1441.build_an_array_with_stack_operations/1441.build_an_array_with_stack_operations_tests.cpp
    1470.shuffle_the_array/1470.shuffle_the_array_tests.cpp
    1475.final_prices_with_a_special_discount_in_a_shop/1475.final_prices_with_a_special_discount_in_a_shop_tests.cpp
    1502.can_make_arithmetic_progression_from_sequence/1502.can_make_arithmetic_progression_from_sequence_tests.cpp
    1541.minimum_insertions_to_balance_a_parentheses_string/1541.minimum_insertions_to_balance_a_parentheses_string_tests.cpp
    1569.number_of_ways_to_reorder_array_to_get_same_bst/1569.number_of_ways_to_reorder_array_to_get_same_bst_tests.cpp
    1700.number_of_students_unable_to_eat_lunch/1700.number_of_students_unable_to_eat_lunch_tests.cpp
    1732.find_the_highest_altitude/1732.find_the_highest_altitude_tests.cpp
    1866.number_of_ways_to_rearrange_sticks_with_k_sticks_visible/1866.number_of_ways_to_rearrange_sticks_with_k_sticks_visible_tests.cpp
    1929.concatenation_of_array/1929.concatenation_of_array_tests.cpp
    2073.time_needed_to_buy_tickets/2073.time_needed_to_buy_tickets_tests.cpp
    2089.find_target_indices_after_sorting_array/2089.find_target_indices_after_sorting_array_tests.cpp
    2333.minimum_sum_of_squared_difference/2333.minimum_sum_of_squared_difference_tests.cpp
    2778.sum_of_squares_of_special_elements/2778.sum_of_squares_of_special_elements_tests.cpp
    2897.apply_operations_on_array_to_maximize_sum_of_squares/2897.apply_operations_on_array_to_maximize_sum_of_squares_tests.cpp
    2913.subarrays_distinct_element_sum_of_squares_i/2913.subarrays_distinct_element_sum_of_squares_i_tests.cpp
    2916.subarrays_distinct_element_sum_of_squares_ii/2916.subarrays_distinct_element_sum_of_squares_ii_tests.cpp
    3551.minimum_swaps_to_sort_by_digit_sum/3551.minimum_swaps_to_sort_by_digit_sum_tests.cpp
    3723.maximize_sum_of_squares_of_digits/3723.maximize_sum_of_squares_of_digits_tests.cpp
    3727.maximum_alternating_sum_of_squares/3727.maximum_alternating_sum_of_squares_tests.cpp
    3863.minimum_operations_to_sort_a_string/3863.minimum_operations_to_sort_a_string_tests.cpp
    3886.sum_of_sortable_integers/3886.sum_of_sortable_integers_tests.cpp
    3942.minimum_operations_to_sort_a_permutation/3942.minimum_operations_to_sort_a_permutation_tests.cpp
)

target_include_directories(
    LeetCodeSolutions
    PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}
)

target_link_libraries(
    LeetCodeSolutions
    PRIVATE Catch2::Catch2WithMain everyday_coding_hardening
)

if(TARGET range-v3::range-v3)
    target_link_libraries(LeetCodeSolutions PRIVATE range-v3::range-v3)
endif()

# Suppress clang-tidy warnings generated by Catch2 macro expansions in test files
set_target_properties(LeetCodeSolutions PROPERTIES CXX_CLANG_TIDY "")

# Automatically locate and copy the ASan DLL on Windows
if(WIN32 AND CMAKE_CXX_COMPILER_ID MATCHES "Clang")
    # Ask Clang dynamically where its internal libraries are located
    execute_process(
        COMMAND ${CMAKE_CXX_COMPILER} -print-resource-dir
        OUTPUT_VARIABLE CLANG_RESOURCE_DIR
        OUTPUT_STRIP_TRAILING_WHITESPACE
    )

    # Build the path to the ASan DLL relative to the dynamic resource dir
    set(ASAN_DLL
        "${CLANG_RESOURCE_DIR}/lib/windows/clang_rt.asan_dynamic-x86_64.dll"
    )

    # Copy the DLL into the same folder as the test executable
    if(EXISTS "${ASAN_DLL}")
        add_custom_command(
            TARGET LeetCodeSolutions
            POST_BUILD
            COMMAND
                ${CMAKE_COMMAND} -E copy_if_different "${ASAN_DLL}"
                $<TARGET_FILE_DIR:LeetCodeSolutions>
            COMMENT "Dynamically copying ASan DLL from compiler resources"
        )
    endif()
endif()

include(CTest)
include(Catch)

# Discover tests and benchmarks inside the single monolithic executable
catch_discover_tests(LeetCodeSolutions)
