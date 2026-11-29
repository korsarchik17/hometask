#include "test_utils.hpp"

SORT_TESTS(heap_sort, biv::heap_sort)

int main(int argc, char **argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
