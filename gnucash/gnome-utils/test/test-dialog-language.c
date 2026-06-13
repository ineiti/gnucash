/********************************************************************\
 * test-dialog-language.c -- unit tests for the language picker     *
 *                                                                  *
 * This program is free software; you can redistribute it and/or    *
 * modify it under the terms of the GNU General Public License as   *
 * published by the Free Software Foundation; either version 2 of   *
 * the License, or (at your option) any later version.              *
\********************************************************************/

#include <config.h>
#include <glib.h>
#include <glib/gstdio.h>
#include <stdlib.h>

#include "dialog-language.h"

/* Create a directory tree that looks like a localedir:
 *
 *   <tmp>/de/LC_MESSAGES/gnucash.mo
 *   <tmp>/fr/LC_MESSAGES/gnucash.mo
 *   <tmp>/xx/LC_MESSAGES/empty.txt        (no gnucash.mo -> not detected)
 *   <tmp>/junk-file                       (a file at top level -> ignored)
 */
static gchar *
make_fake_localedir (void)
{
    gchar *root = g_dir_make_tmp ("gnclang-XXXXXX", NULL);
    g_assert_nonnull (root);

    const gchar *with_mo[] = {"de", "fr", NULL};
    for (gint i = 0; with_mo[i]; ++i)
    {
        gchar *lcm = g_build_filename (root, with_mo[i],
                                       "LC_MESSAGES", NULL);
        g_assert_cmpint (g_mkdir_with_parents (lcm, 0700), ==, 0);
        gchar *mo = g_build_filename (lcm, "gnucash.mo", NULL);
        g_assert_true (g_file_set_contents (mo, "", 0, NULL));
        g_free (mo);
        g_free (lcm);
    }

    /* A directory that exists but has no gnucash.mo. */
    gchar *xx = g_build_filename (root, "xx", "LC_MESSAGES", NULL);
    g_assert_cmpint (g_mkdir_with_parents (xx, 0700), ==, 0);
    gchar *txt = g_build_filename (xx, "empty.txt", NULL);
    g_assert_true (g_file_set_contents (txt, "", 0, NULL));
    g_free (txt);
    g_free (xx);

    /* A loose file at the top level should be ignored. */
    gchar *junk = g_build_filename (root, "junk-file", NULL);
    g_assert_true (g_file_set_contents (junk, "", 0, NULL));
    g_free (junk);

    return root;
}

static void
remove_recursive (const gchar *path)
{
    GDir *d = g_dir_open (path, 0, NULL);
    if (d)
    {
        const gchar *name;
        while ((name = g_dir_read_name (d)) != NULL)
        {
            gchar *child = g_build_filename (path, name, NULL);
            if (g_file_test (child, G_FILE_TEST_IS_DIR))
                remove_recursive (child);
            else
                g_unlink (child);
            g_free (child);
        }
        g_dir_close (d);
    }
    g_rmdir (path);
}

static void
test_scan_finds_languages_with_mo (void)
{
    gchar *root = make_fake_localedir ();
    gchar **langs = gnc_ui_language_dialog_scan_locales (root);

    g_assert_nonnull (langs);
    g_assert_cmpstr (langs[0], ==, "de");
    g_assert_cmpstr (langs[1], ==, "fr");
    g_assert_null   (langs[2]);

    g_strfreev (langs);
    remove_recursive (root);
    g_free (root);
}

static void
test_scan_empty_dir_returns_empty_array (void)
{
    gchar *root = g_dir_make_tmp ("gnclang-XXXXXX", NULL);
    g_assert_nonnull (root);

    gchar **langs = gnc_ui_language_dialog_scan_locales (root);
    g_assert_nonnull (langs);
    g_assert_null (langs[0]);
    g_strfreev (langs);

    g_rmdir (root);
    g_free (root);
}

static void
test_scan_missing_dir_returns_empty_array (void)
{
    gchar **langs = gnc_ui_language_dialog_scan_locales (
        "/this/path/does/not/exist");
    g_assert_nonnull (langs);
    g_assert_null (langs[0]);
    g_strfreev (langs);
}

static void
test_scan_null_returns_empty_array (void)
{
    gchar **langs = gnc_ui_language_dialog_scan_locales (NULL);
    g_assert_nonnull (langs);
    g_assert_null (langs[0]);
    g_strfreev (langs);
}

int
main (int argc, char **argv)
{
    g_test_init (&argc, &argv, NULL);
    g_test_add_func ("/dialog-language/scan-finds-languages",
                     test_scan_finds_languages_with_mo);
    g_test_add_func ("/dialog-language/scan-empty",
                     test_scan_empty_dir_returns_empty_array);
    g_test_add_func ("/dialog-language/scan-missing",
                     test_scan_missing_dir_returns_empty_array);
    g_test_add_func ("/dialog-language/scan-null",
                     test_scan_null_returns_empty_array);
    return g_test_run ();
}
