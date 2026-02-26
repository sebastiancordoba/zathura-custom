/* SPDX-License-Identifier: Zlib */

#ifndef SIDEBAR_H
#define SIDEBAR_H

#include <gtk/gtk.h>
#include "types.h"

typedef struct zathura_sidebar_s zathura_sidebar_t;

/**
 * Create a new sidebar
 *
 * @param zathura Zathura object
 * @return Sidebar object
 */
zathura_sidebar_t* zathura_sidebar_new(zathura_t* zathura);

/**
 * Set the document for the sidebar
 *
 * @param sidebar Sidebar object
 * @param document Document object
 */
void zathura_sidebar_set_document(zathura_sidebar_t* sidebar, zathura_document_t* document);

/**
 * Free the sidebar
 *
 * @param sidebar Sidebar object
 */
void zathura_sidebar_free(zathura_sidebar_t* sidebar);

/**
 * Get the sidebar widget
 *
 * @param sidebar Sidebar object
 * @return Sidebar widget
 */
GtkWidget* zathura_sidebar_get_widget(zathura_sidebar_t* sidebar);

#endif
