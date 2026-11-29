#include "test_utils.hpp"

SORT_TESTS(shaker_sort_bound_opt, biv::shaker_sort_bound_opt)

int main(int argc, char **argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
