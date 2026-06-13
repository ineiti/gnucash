/********************************************************************\
 * dialog-language.h -- UI language picker dialog                    *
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

#ifndef DIALOG_LANGUAGE_H
#define DIALOG_LANGUAGE_H

#include <gtk/gtk.h>

#ifdef __cplusplus
extern "C" {
#endif

/** Show the language picker dialog. On OK, writes the selected language
 *  code (or the empty string for "system default") to the
 *  org.gnucash.GnuCash.general "language" gsetting and informs the user
 *  that the change takes effect after restart. */
void gnc_ui_language_dialog (GtkWindow *parent);

/** Scan @a localedir for sub-directories that contain
 *  LC_MESSAGES/gnucash.mo and return their names as a sorted, NULL-
 *  terminated array. Used by the dialog and by tests.
 *
 *  Free the result with g_strfreev(). Never returns NULL — when no
 *  translations are present, returns an empty array.
 */
gchar **gnc_ui_language_dialog_scan_locales (const gchar *localedir);

#ifdef __cplusplus
}
#endif

#endif /* DIALOG_LANGUAGE_H */
