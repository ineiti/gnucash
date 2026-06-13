/********************************************************************\
 * test-gnucash-sheet.c -- Unit tests for register-gnome helpers     *
 *                                                                  *
 * This program is free software; you can redistribute it and/or    *
 * modify it under the terms of the GNU General Public License as   *
 * published by the Free Software Foundation; either version 2 of   *
 * the License, or (at your option) any later version.              *
 *                                                                  *
 * This program is distributed in the hope that it will be useful,  *
 * but WITHOUT ANY WARRANTY; without even the implied warranty of   *
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the    *
 * GNU General Public License for more details.                     *
 *                                                                  *
 * You should have received a copy of the GNU General Public License*
 * along with this program; if not, contact:                        *
 *                                                                  *
 * Free Software Foundation           Voice:  +1-617-542-5942       *
 * 51 Franklin Street, Fifth Floor    Fax:    +1-617-542-2652       *
 * Boston, MA  02110-1301,  USA       gnu@gnu.org                   *
\********************************************************************/

#include <config.h>
#include <glib.h>
#include <gtk/gtk.h>

#include "combocell-gnome.h"

/* Regression test for the register Transfer-field type-ahead. The combo cell
 * search must ignore case and diacritics (so "aines" finds "aînés") while
 * still honouring separator-delimited, left-to-right segment matching. This
 * path was previously a G_REGEX_CASELESS regex that did not strip diacritics;
 * see gnc_combocell_segments_match(). The account separator is ':' here. */
static void
test_combocell_segments_match (void)
{
    const char* sep = ":";

    /* The core regression: plain ASCII finds an accented account, both ways
     * and case-insensitively. "aînés" is UTF-8 for U+00EE / U+00E9. */
    g_assert_true (gnc_combocell_segments_match (
                       "aines", "A\xc3\xaen\xc3\xa9s", sep));
    g_assert_true (gnc_combocell_segments_match (
                       "AINES", "a\xc3\xaen\xc3\xa9s", sep));
    g_assert_true (gnc_combocell_segments_match (
                       "aines", "D\xc3\xa9penses:A\xc3\xaen\xc3\xa9s", sep));

    /* Typing the accented form must of course still match. */
    g_assert_true (gnc_combocell_segments_match (
                       "a\xc3\xaen\xc3\xa9s", "A\xc3\xaen\xc3\xa9s", sep));

    /* Separator-spanning: each segment matches in order across the
     * hierarchy, mirroring the old ".*sep.*" behaviour. */
    g_assert_true (gnc_combocell_segments_match (
                       "dep:aines", "D\xc3\xa9penses:A\xc3\xaen\xc3\xa9s", sep));
    g_assert_true (gnc_combocell_segments_match (
                       "inc:sal", "Income:Salary", sep));

    /* Order matters: a later segment may not match earlier text. */
    g_assert_false (gnc_combocell_segments_match (
                        "aines:dep", "D\xc3\xa9penses:A\xc3\xaen\xc3\xa9s", sep));

    /* Plain non-matches. */
    g_assert_false (gnc_combocell_segments_match (
                        "xyz", "D\xc3\xa9penses:A\xc3\xaen\xc3\xa9s", sep));

    /* A trailing separator yields an empty final segment, which must match
     * without forcing a further occurrence. This also exercises the
     * empty-haystack guard: "aînés" consumes the whole candidate, then the
     * empty segment must not call into ICU with an empty string (which would
     * abort the process). */
    g_assert_true (gnc_combocell_segments_match (
                       "aines:", "A\xc3\xaen\xc3\xa9s", sep));
}

int
main (int argc, char **argv)
{
    g_test_init (&argc, &argv, NULL);
    g_test_add_func ("/register-gnome/combocell-segments-match",
                     test_combocell_segments_match);
    return g_test_run ();
}
