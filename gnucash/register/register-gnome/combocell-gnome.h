/********************************************************************\
 * combocell-gnome.h -- internal helpers for the gnome combo cell   *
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

#ifndef COMBOCELL_GNOME_H
#define COMBOCELL_GNOME_H

#include <glib.h>

/** Returns TRUE if every @a sep-delimited segment of @a newval is found, in
 *  order, inside @a candidate. Matching uses ICU primary-strength collation so
 *  it ignores both case and diacritics, e.g. "aines" finds "aînés" and
 *  "inc:sal" finds "Income:Salary". Empty segments (e.g. a trailing separator)
 *  match without advancing.
 *
 *  Exposed for the type-ahead regression test; the running register supplies
 *  the account separator via type_ahead_segments_match().
 */
gboolean gnc_combocell_segments_match (const gchar* newval,
                                       const gchar* candidate,
                                       const gchar* sep);

#endif /* COMBOCELL_GNOME_H */
