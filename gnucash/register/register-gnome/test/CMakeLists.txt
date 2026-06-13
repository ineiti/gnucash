set(REGISTER_GNOME_TEST_INCLUDE_DIRS
    ${CMAKE_SOURCE_DIR}/gnucash/register/register-gnome
    ${CMAKE_SOURCE_DIR}/gnucash/register/register-core
    ${CMAKE_SOURCE_DIR}/gnucash/register/ledger-core
    ${CMAKE_BINARY_DIR}/common # for config.h
)

set(REGISTER_GNOME_TEST_LIBS
    gnc-register-gnome
    PkgConfig::GTK3
)

gnc_add_test(test-gnucash-sheet
    test-gnucash-sheet.c
    REGISTER_GNOME_TEST_INCLUDE_DIRS
    REGISTER_GNOME_TEST_LIBS
)

set_dist_list(test_register_gnome_DIST CMakeLists.txt test-gnucash-sheet.c)
