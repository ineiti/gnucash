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

#include "gnucash-sheet.h"

static void
test_double_click_predicate (void)
{
    /* Left-button double-click is the only event that should trigger. */
    g_assert_true (gnucash_sheet_event_is_double_click (GDK_2BUTTON_PRESS, 1));

    /* Single press, even on button 1, must not. */
    g_assert_false (gnucash_sheet_event_is_double_click (GDK_BUTTON_PRESS, 1));

    /* Double-clicks on other buttons must not. We only want to react
     * to the primary button so that the popup (button 3) and clipboard
     * paste (button 2) keep their existing behaviour. */
    g_assert_false (gnucash_sheet_event_is_double_click (GDK_2BUTTON_PRESS, 2));
    g_assert_false (gnucash_sheet_event_is_double_click (GDK_2BUTTON_PRESS, 3));

    /* Triple-click should not count as a double-click. */
    g_assert_false (gnucash_sheet_event_is_double_click (GDK_3BUTTON_PRESS, 1));

    /* Release events must not count regardless of button. */
    g_assert_false (gnucash_sheet_event_is_double_click (GDK_BUTTON_RELEASE, 1));
}

int
main (int argc, char **argv)
{
    g_test_init (&argc, &argv, NULL);
    g_test_add_func ("/register-gnome/double-click-predicate",
                     test_double_click_predicate);
    return g_test_run ();
}
