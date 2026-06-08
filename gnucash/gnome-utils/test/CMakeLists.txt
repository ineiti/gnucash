
set(GNOME_UTILS_GUI_TEST_INCLUDE_DIRS
  ${CMAKE_BINARY_DIR}/common
  ${CMAKE_SOURCE_DIR}/gnucash/gnome-utils
  ${CMAKE_SOURCE_DIR}/libgnucash/engine
  ${GUILE_INCLUDE_DIRS}
)
set(GNOME_UTILS_GUI_TEST_LIBS
  test-core
  gnc-gnome-utils
)

set(GUILE_DEPENDS
  scm-gnome-utils
  test-core
  gnc-test-engine
  gnc-app-utils
  gnc-core-utils
  gnc-engine
)

gnc_add_scheme_test_targets(scm-test-load-gnome-utils-module
    SOURCES "test-load-gnome-utils-module.scm"
    OUTPUT_DIR "tests"
    DEPENDS "${GUILE_DEPENDS}")

gnc_add_scheme_tests(test-load-gnome-utils-module.scm)


set(DIALOG_LANGUAGE_TEST_INCLUDE_DIRS
  ${CMAKE_BINARY_DIR}/common # for config.h
  ${CMAKE_SOURCE_DIR}/gnucash/gnome-utils
  ${CMAKE_SOURCE_DIR}/libgnucash/core-utils
)
set(DIALOG_LANGUAGE_TEST_LIBS
  gnc-gnome-utils
  gnc-core-utils
  PkgConfig::GLIB2
)
gnc_add_test(test-dialog-language test-dialog-language.c
  DIALOG_LANGUAGE_TEST_INCLUDE_DIRS DIALOG_LANGUAGE_TEST_LIBS)


set_dist_list(test_gnome_utils_DIST CMakeLists.txt
  test-load-gnome-utils-module.scm test-dialog-language.c)
