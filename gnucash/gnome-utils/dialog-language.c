/********************************************************************\
 * dialog-language.c -- UI language picker dialog                    *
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
#include <glib/gi18n.h>
#include <glib/gstdio.h>
#include <gio/gio.h>
#include <gtk/gtk.h>

#include "dialog-language.h"
#include "gnc-path.h"

#define GSCHEMA_GENERAL "org.gnucash.GnuCash.general"
#define GSKEY_LANGUAGE  "language"

static gint
cmp_string_ptr (gconstpointer a, gconstpointer b)
{
    return g_ascii_strcasecmp (*(const gchar * const *) a,
                               *(const gchar * const *) b);
}

gchar **
gnc_ui_language_dialog_scan_locales (const gchar *localedir)
{
    GPtrArray *langs = g_ptr_array_new ();

    if (localedir && *localedir)
    {
        GDir *dir = g_dir_open (localedir, 0, NULL);
        if (dir)
        {
            const gchar *name;
            while ((name = g_dir_read_name (dir)) != NULL)
            {
                gchar *mo = g_build_filename (localedir, name,
                                              "LC_MESSAGES", "gnucash.mo",
                                              NULL);
                if (g_file_test (mo, G_FILE_TEST_EXISTS))
                    g_ptr_array_add (langs, g_strdup (name));
                g_free (mo);
            }
            g_dir_close (dir);
        }
    }

    g_ptr_array_sort (langs, cmp_string_ptr);
    g_ptr_array_add (langs, NULL);
    return (gchar **) g_ptr_array_free (langs, FALSE);
}

static GSettings *
get_general_settings (void)
{
    GSettingsSchemaSource *src = g_settings_schema_source_get_default ();
    if (!src)
        return NULL;
    GSettingsSchema *schema =
        g_settings_schema_source_lookup (src, GSCHEMA_GENERAL, TRUE);
    if (!schema)
        return NULL;
    GSettings *s = g_settings_new_full (schema, NULL, NULL);
    g_settings_schema_unref (schema);
    return s;
}

void
gnc_ui_language_dialog (GtkWindow *parent)
{
    GtkWidget *dialog = gtk_dialog_new_with_buttons (
        _("Choose Language"),
        parent,
        (GtkDialogFlags) (GTK_DIALOG_MODAL | GTK_DIALOG_DESTROY_WITH_PARENT),
        _("_Cancel"), GTK_RESPONSE_CANCEL,
        _("_OK"), GTK_RESPONSE_OK,
        NULL);

    GtkWidget *content = gtk_dialog_get_content_area (GTK_DIALOG (dialog));
    gtk_container_set_border_width (GTK_CONTAINER (content), 12);

    GtkWidget *label = gtk_label_new (
        _("Select the language for the GnuCash user interface. "
          "Changes take effect after restarting GnuCash."));
    gtk_label_set_line_wrap (GTK_LABEL (label), TRUE);
    gtk_widget_set_margin_bottom (label, 8);
    gtk_box_pack_start (GTK_BOX (content), label, FALSE, FALSE, 0);

    GtkWidget *combo = gtk_combo_box_text_new ();
    gtk_combo_box_text_append (GTK_COMBO_BOX_TEXT (combo), "",
                               _("System default"));

    gchar *localedir = gnc_path_get_localedir ();
    gchar **langs = gnc_ui_language_dialog_scan_locales (localedir);
    g_free (localedir);

    GSettings *settings = get_general_settings ();
    gchar *current = settings
        ? g_settings_get_string (settings, GSKEY_LANGUAGE)
        : g_strdup ("");
    gint active_index = 0; /* "System default" is row 0 */

    for (gint i = 0; langs[i] != NULL; ++i)
    {
        gtk_combo_box_text_append (GTK_COMBO_BOX_TEXT (combo),
                                   langs[i], langs[i]);
        if (g_strcmp0 (langs[i], current) == 0)
            active_index = i + 1;
    }

    gtk_combo_box_set_active (GTK_COMBO_BOX (combo), active_index);
    gtk_box_pack_start (GTK_BOX (content), combo, FALSE, FALSE, 0);

    gtk_widget_show_all (dialog);

    gint response = gtk_dialog_run (GTK_DIALOG (dialog));
    if (response == GTK_RESPONSE_OK && settings)
    {
        const gchar *picked =
            gtk_combo_box_get_active_id (GTK_COMBO_BOX (combo));
        if (!picked)
            picked = "";
        if (g_strcmp0 (picked, current) != 0)
        {
            g_settings_set_string (settings, GSKEY_LANGUAGE, picked);

            GtkWidget *info = gtk_message_dialog_new (
                parent,
                (GtkDialogFlags) (GTK_DIALOG_MODAL
                                 | GTK_DIALOG_DESTROY_WITH_PARENT),
                GTK_MESSAGE_INFO, GTK_BUTTONS_OK,
                "%s",
                _("The new language will be used the next time you start "
                  "GnuCash."));
            gtk_dialog_run (GTK_DIALOG (info));
            gtk_widget_destroy (info);
        }
    }

    g_free (current);
    g_strfreev (langs);
    if (settings)
        g_object_unref (settings);
    gtk_widget_destroy (dialog);
}
