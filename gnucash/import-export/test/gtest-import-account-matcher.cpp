/********************************************************************
 * gtest-import-account-matcher.cpp --                              *
 *                        unit tests import-account-matcher.        *
 * Copyright (C) 2020 John Ralls <jralls@ceridwen.us>               *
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
 *                                                                  *
 *******************************************************************/

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wcpp"
#include <gtest/gtest.h>
#pragma GCC diagnostic pop

#include <config.h>
#include <import-account-matcher.h>
#include <gnc-session.h>
#include <qofbook.h>
#include <Account.h>
#include <gtk/gtk.h>
#include <vector>

using AccountV = std::vector<const Account*>;
using AccountTypeV = std::vector<GNCAccountType>;
using AccountPair = std::pair<AccountV&,
                              const AccountTypeV&>;

class ImportMatcherTest : public ::testing::Test
{
protected:
    ImportMatcherTest() :
        m_book{gnc_get_current_book()}, m_root{gnc_account_create_root(m_book)}
    {
        auto create_account = [this](Account* parent, GNCAccountType type,
                                     const char* name,
                                     const char* online)->Account* {
            auto account = xaccMallocAccount(this->m_book);
            xaccAccountBeginEdit(account);
            xaccAccountSetType(account, type);
            xaccAccountSetName(account, name);
            xaccAccountBeginEdit(parent);
            gnc_account_append_child(parent, account);
            if (online)
                qof_instance_set(QOF_INSTANCE(account), "online-id", online, NULL);
            xaccAccountCommitEdit(parent);
            xaccAccountCommitEdit(account);
            return account;
        };
        auto assets = create_account(m_root, ACCT_TYPE_ASSET,
                                     "Assets", nullptr);
        auto expenses = create_account(m_root, ACCT_TYPE_EXPENSE,
                                       "Expenses", nullptr);
        create_account(assets, ACCT_TYPE_BANK, "Bank", "Bank");
        auto broker = create_account(assets, ACCT_TYPE_ASSET,
                                     "Broker", "Broker");
        auto stocks = create_account(broker, ACCT_TYPE_STOCK,
                                     "Stocks", "BrokerStocks");
        create_account(stocks, ACCT_TYPE_STOCK, "AAPL", "BrokerStocksAAPL");
        create_account(stocks, ACCT_TYPE_STOCK, "MSFT", "BrokerStocksMSFT ");
        create_account(stocks, ACCT_TYPE_STOCK, "HPE", "BrokerStocksHPE");
        create_account(broker, ACCT_TYPE_BANK, "Cash Management",
                       "BrokerCash Management");
       create_account(expenses, ACCT_TYPE_EXPENSE, "Food", nullptr);
        create_account(expenses, ACCT_TYPE_EXPENSE, "Gas", nullptr);
        create_account(expenses, ACCT_TYPE_EXPENSE, "Rent", nullptr);
   }
    ~ImportMatcherTest()
    {
        xaccAccountBeginEdit(m_root);
        xaccAccountDestroy(m_root); //It does the commit
        gnc_clear_current_session();
    }

    QofBook* m_book;
    Account* m_root;
};

TEST_F(ImportMatcherTest, test_simple_match)
{
    auto found = gnc_import_select_account(nullptr, "Bank", FALSE, nullptr,
                                           nullptr, ACCT_TYPE_NONE, nullptr,
                                           nullptr);
    ASSERT_NE(nullptr, found);
    EXPECT_STREQ("Bank", xaccAccountGetName(found));
}

TEST_F(ImportMatcherTest, test_noisy_match)
{
    auto found = gnc_import_select_account(nullptr, "BankUSD", FALSE, nullptr,
                                           nullptr, ACCT_TYPE_NONE, nullptr,
                                           nullptr);
    ASSERT_NE(nullptr, found);
    EXPECT_STREQ("Bank", xaccAccountGetName(found));
}

TEST_F(ImportMatcherTest, test_match_with_subaccounts)
{
    auto found = gnc_import_select_account(nullptr, "BrokerStocks", FALSE,
                                           nullptr, nullptr, ACCT_TYPE_NONE,
                                           nullptr, nullptr);
    ASSERT_NE(nullptr, found);
    EXPECT_STREQ("Stocks", xaccAccountGetName(found));
}

TEST_F(ImportMatcherTest, test_subaccount_match)
{
    auto found = gnc_import_select_account(nullptr, "BrokerStocksHPE", FALSE,
                                           nullptr, nullptr, ACCT_TYPE_NONE,
                                           nullptr, nullptr);
    ASSERT_NE(nullptr, found);
    EXPECT_STREQ("HPE", xaccAccountGetName(found));
}

TEST_F(ImportMatcherTest, test_subaccount_match_trailing_noise)
{
    auto found = gnc_import_select_account(nullptr, "BrokerStocksHPEUSD", FALSE,
                                           nullptr, nullptr, ACCT_TYPE_NONE,
                                           nullptr, nullptr);
    ASSERT_NE(nullptr, found);
    EXPECT_STREQ("HPE", xaccAccountGetName(found));
}

TEST_F(ImportMatcherTest, test_subaccount_no_match)
{
    auto found = gnc_import_select_account(nullptr, "BrokerStocksINTC", FALSE,
                                           nullptr, nullptr, ACCT_TYPE_STOCK,
                                           nullptr, nullptr);
    ASSERT_EQ(nullptr, found);
}

TEST_F(ImportMatcherTest, test_subaccount_match_trailing_space)
{
    auto found = gnc_import_select_account(nullptr, "BrokerStocksMSFT ", FALSE,
                                           nullptr, nullptr, ACCT_TYPE_NONE,
                                           nullptr, nullptr);
    ASSERT_NE(nullptr, found);
    EXPECT_STREQ("MSFT", xaccAccountGetName(found));
}

TEST_F(ImportMatcherTest, test_subaccount_match_trim_trailing_space)
{
    auto found = gnc_import_select_account(nullptr, "BrokerStocksMSFT", FALSE,
                                           nullptr, nullptr, ACCT_TYPE_NONE,
                                           nullptr, nullptr);
    ASSERT_NE(nullptr, found);
    EXPECT_STREQ("MSFT", xaccAccountGetName(found));
}

TEST_F(ImportMatcherTest, test_subaccount_match_internal_space)
{
    auto found = gnc_import_select_account(nullptr, "BrokerCash Management",
                                           FALSE, nullptr, nullptr,
                                           ACCT_TYPE_NONE, nullptr, nullptr);
    ASSERT_NE(nullptr, found);
    EXPECT_STREQ("Cash Management", xaccAccountGetName(found));
}

/* Tests for the expansion-state save/restore helpers. The picker uses
 * these between dialog invocations so the user doesn't lose their
 * place in the account tree. The tests build a tiny GtkTreeStore by
 * hand so they don't depend on the rest of the dialog plumbing. */

class TreeExpandTest : public ::testing::Test
{
protected:
    void SetUp() override
    {
        gtk_init (nullptr, nullptr);
        store = gtk_tree_store_new (1, G_TYPE_STRING);

        gtk_tree_store_append (store, &a, nullptr);
        gtk_tree_store_set (store, &a, 0, "A", -1);
        gtk_tree_store_append (store, &a_a, &a);
        gtk_tree_store_set (store, &a_a, 0, "A.A", -1);
        gtk_tree_store_append (store, &a_b, &a);
        gtk_tree_store_set (store, &a_b, 0, "A.B", -1);

        gtk_tree_store_append (store, &b, nullptr);
        gtk_tree_store_set (store, &b, 0, "B", -1);
        gtk_tree_store_append (store, &b_a, &b);
        gtk_tree_store_set (store, &b_a, 0, "B.A", -1);

        view = GTK_TREE_VIEW (
            gtk_tree_view_new_with_model (GTK_TREE_MODEL (store)));
        g_object_ref_sink (view);
    }

    void TearDown() override
    {
        g_object_unref (view);
        g_object_unref (store);
    }

    GtkTreeStore *store {};
    GtkTreeView *view {};
    GtkTreeIter a, a_a, a_b, b, b_a;
};

TEST_F(TreeExpandTest, CollectsNothingWhenAllCollapsed)
{
    gchar **paths = gnc_import_matcher_collect_expanded_rows (view);
    ASSERT_NE (nullptr, paths);
    EXPECT_EQ (nullptr, paths[0]);
    g_strfreev (paths);
}

TEST_F(TreeExpandTest, CollectsExpandedRowsInTreeOrder)
{
    GtkTreePath *p_a = gtk_tree_model_get_path (GTK_TREE_MODEL (store), &a);
    GtkTreePath *p_b = gtk_tree_model_get_path (GTK_TREE_MODEL (store), &b);
    gtk_tree_view_expand_row (view, p_a, FALSE);
    gtk_tree_view_expand_row (view, p_b, FALSE);
    gtk_tree_path_free (p_a);
    gtk_tree_path_free (p_b);

    gchar **paths = gnc_import_matcher_collect_expanded_rows (view);
    ASSERT_NE (nullptr, paths);
    EXPECT_STREQ ("0", paths[0]);
    EXPECT_STREQ ("1", paths[1]);
    EXPECT_EQ (nullptr, paths[2]);
    g_strfreev (paths);
}

TEST_F(TreeExpandTest, RestoreReExpandsSavedRows)
{
    /* Save current (all-collapsed) state... */
    gchar **before = gnc_import_matcher_collect_expanded_rows (view);
    EXPECT_EQ (nullptr, before[0]);
    g_strfreev (before);

    /* ...then ask the helper to restore "0" and "1" — the two top rows. */
    const gchar *targets[] = {"0", "1", nullptr};
    gnc_import_matcher_restore_expanded_rows (view, targets);

    gchar **after = gnc_import_matcher_collect_expanded_rows (view);
    ASSERT_NE (nullptr, after);
    EXPECT_STREQ ("0", after[0]);
    EXPECT_STREQ ("1", after[1]);
    EXPECT_EQ (nullptr, after[2]);
    g_strfreev (after);
}

TEST_F(TreeExpandTest, RestoreIgnoresUnknownPaths)
{
    /* Paths that point past the end of the model must be silently
     * ignored — a saved expansion state may post-date a model that has
     * since had rows removed. */
    const gchar *targets[] = {"7:99", "not-a-path", "0", nullptr};
    gnc_import_matcher_restore_expanded_rows (view, targets);

    gchar **after = gnc_import_matcher_collect_expanded_rows (view);
    ASSERT_NE (nullptr, after);
    EXPECT_STREQ ("0", after[0]);
    EXPECT_EQ (nullptr, after[1]);
    g_strfreev (after);
}

TEST_F(TreeExpandTest, RestoreHandlesNullArgs)
{
    /* No view -> no crash, no effect. */
    gnc_import_matcher_restore_expanded_rows (nullptr, nullptr);
    const gchar *targets[] = {"0", nullptr};
    gnc_import_matcher_restore_expanded_rows (nullptr, targets);
    gnc_import_matcher_restore_expanded_rows (view, nullptr);
}
