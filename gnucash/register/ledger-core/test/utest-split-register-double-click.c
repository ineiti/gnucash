/********************************************************************
 * utest-split-register-double-click.c:                             *
 * Copyright 2026 Linus Gasser <ineiti@gasser.blue>                 *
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
 * along with this program; if not, you can retrieve it from        *
 * https://www.gnu.org/licenses/old-licenses/gpl-2.0.html           *
 * or contact:                                                      *
 *                                                                  *
 * Free Software Foundation           Voice:  +1-617-542-5942       *
 * 51 Franklin Street, Fifth Floor    Fax:    +1-617-542-2652       *
 * Boston, MA  02110-1301,  USA       gnu@gnu.org                   *
 ********************************************************************/

#include <config.h>
#include <glib.h>
#include <unittest-support.h>

#include "split-register.h"

#define SUITENAME "/register/ledger-core/split-register-double-click"

void test_suite_split_register_double_click (void);

static void
test_toggles_on_transfer_cell_of_anchor (void)
{
    g_assert_true (gnc_split_register_double_click_should_toggle (
                       CURSOR_CLASS_TRANS, MXFRM_CELL));
}

static void
test_no_toggle_on_other_cells_of_anchor (void)
{
    /* Date, description, amount and other cells of the anchor row keep
     * normal text editing — only the transfer column toggles. */
    g_assert_false (gnc_split_register_double_click_should_toggle (
                        CURSOR_CLASS_TRANS, DATE_CELL));
    g_assert_false (gnc_split_register_double_click_should_toggle (
                        CURSOR_CLASS_TRANS, DESC_CELL));
    g_assert_false (gnc_split_register_double_click_should_toggle (
                        CURSOR_CLASS_TRANS, NULL));
}

static void
test_no_toggle_on_split_row (void)
{
    /* The original bug: in an expanded view, double-clicking a sub-split
     * row must not collapse the transaction. The sub-split's transfer-
     * account cell is XFRM_CELL, distinct from the anchor row's
     * MXFRM_CELL, so the gate must reject both. */
    g_assert_false (gnc_split_register_double_click_should_toggle (
                        CURSOR_CLASS_SPLIT, XFRM_CELL));
    g_assert_false (gnc_split_register_double_click_should_toggle (
                        CURSOR_CLASS_SPLIT, MXFRM_CELL));
    g_assert_false (gnc_split_register_double_click_should_toggle (
                        CURSOR_CLASS_SPLIT, MEMO_CELL));
}

static void
test_no_toggle_on_none (void)
{
    g_assert_false (gnc_split_register_double_click_should_toggle (
                        CURSOR_CLASS_NONE, NULL));
    g_assert_false (gnc_split_register_double_click_should_toggle (
                        CURSOR_CLASS_NONE, MXFRM_CELL));
}

void
test_suite_split_register_double_click (void)
{
    g_test_add_func (SUITENAME "/toggles on transfer cell of anchor",
                     test_toggles_on_transfer_cell_of_anchor);
    g_test_add_func (SUITENAME "/no toggle on other cells of anchor",
                     test_no_toggle_on_other_cells_of_anchor);
    g_test_add_func (SUITENAME "/no toggle on split row",
                     test_no_toggle_on_split_row);
    g_test_add_func (SUITENAME "/no toggle on none",
                     test_no_toggle_on_none);
}
