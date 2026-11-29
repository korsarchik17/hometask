#include "test_utils.hpp"

SORT_TESTS(shaker_sort, biv::shaker_sort)

int main(int argc, char **argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
