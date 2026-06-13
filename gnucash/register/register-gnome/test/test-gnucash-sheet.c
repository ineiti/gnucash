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
#include "split-register.h"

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

static void
test_xfrm_modifier_click_predicate (void)
{
    /* CMD-click on macOS — META on button 1, single press. */
    g_assert_true (gnucash_sheet_event_is_xfrm_modifier_click (
                       GDK_BUTTON_PRESS, 1, GDK_META_MASK));

    /* Ctrl-click on Linux — CONTROL on button 1, single press. */
    g_assert_true (gnucash_sheet_event_is_xfrm_modifier_click (
                       GDK_BUTTON_PRESS, 1, GDK_CONTROL_MASK));

    /* Both modifiers together still count. */
    g_assert_true (gnucash_sheet_event_is_xfrm_modifier_click (
                       GDK_BUTTON_PRESS, 1,
                       GDK_META_MASK | GDK_CONTROL_MASK));

    /* Mod2 is the Command key under XQuartz and is accepted, but only when
     * an X11 display is actually in use (gnucash_sheet_display_is_x11()).
     * This unit test runs without any display (gdk_display_get_default() is
     * NULL), so the predicate takes the non-X11 path and Mod2 must NOT
     * count here. The live XQuartz behaviour is verified manually. */
    g_assert_false (gnucash_sheet_event_is_xfrm_modifier_click (
                        GDK_BUTTON_PRESS, 1, GDK_MOD2_MASK));

    /* Mod1 (Alt on X11) is never a jump modifier in any environment. */
    g_assert_false (gnucash_sheet_event_is_xfrm_modifier_click (
                        GDK_BUTTON_PRESS, 1, GDK_MOD1_MASK));

    /* A plain click (no modifier) must NOT be treated as a jump; that
     * would steal the normal "move the cursor into this cell to edit"
     * behaviour. */
    g_assert_false (gnucash_sheet_event_is_xfrm_modifier_click (
                        GDK_BUTTON_PRESS, 1, 0));

    /* Shift alone is not a jump modifier. */
    g_assert_false (gnucash_sheet_event_is_xfrm_modifier_click (
                        GDK_BUTTON_PRESS, 1, GDK_SHIFT_MASK));

    /* Modifier-click on the middle / right button is not a jump. */
    g_assert_false (gnucash_sheet_event_is_xfrm_modifier_click (
                        GDK_BUTTON_PRESS, 2, GDK_META_MASK));
    g_assert_false (gnucash_sheet_event_is_xfrm_modifier_click (
                        GDK_BUTTON_PRESS, 3, GDK_CONTROL_MASK));

    /* Double-click + modifier should also not count: the double-click
     * predicate has its own meaning (expand the transaction). */
    g_assert_false (gnucash_sheet_event_is_xfrm_modifier_click (
                        GDK_2BUTTON_PRESS, 1, GDK_META_MASK));
}

/* Regression test: the modifier-click jump must recognise the transfer
 * column under both names. The column is XFRM_CELL ("account") in expanded
 * split rows but MXFRM_CELL ("transfer") in the collapsed anchor row of the
 * normal register view. An earlier version matched only XFRM_CELL, so the
 * gesture silently did nothing in the (default) collapsed view. */
static void
test_cell_name_is_account (void)
{
    g_assert_true (gnucash_sheet_cell_name_is_account (XFRM_CELL));
    g_assert_true (gnucash_sheet_cell_name_is_account (MXFRM_CELL));

    /* Other cells in the row must not be treated as the account column. */
    g_assert_false (gnucash_sheet_cell_name_is_account (DATE_CELL));
    g_assert_false (gnucash_sheet_cell_name_is_account (DESC_CELL));
    g_assert_false (gnucash_sheet_cell_name_is_account ("not-a-cell"));
    g_assert_false (gnucash_sheet_cell_name_is_account (NULL));
}

int
main (int argc, char **argv)
{
    g_test_init (&argc, &argv, NULL);
    g_test_add_func ("/register-gnome/double-click-predicate",
                     test_double_click_predicate);
    g_test_add_func ("/register-gnome/xfrm-modifier-click-predicate",
                     test_xfrm_modifier_click_predicate);
    g_test_add_func ("/register-gnome/cell-name-is-account",
                     test_cell_name_is_account);
    return g_test_run ();
}
