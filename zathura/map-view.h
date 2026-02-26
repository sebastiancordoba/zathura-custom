/* SPDX-License-Identifier: Zlib */

#ifndef MAP_VIEW_H
#define MAP_VIEW_H

#include <gtk/gtk.h>
#include "types.h"

/**
 * Create a new map view (fullscreen thumbnail grid)
 *
 * @param zathura Zathura object
 * @return Map view object or NULL if an error occurred
 */
zathura_map_view_t* zathura_map_view_new(zathura_t* zathura);

/**
 * Set the document for the map view
 *
 * @param map_view Map view object
 * @param document Document object
 */
void zathura_map_view_set_document(zathura_map_view_t* map_view, zathura_document_t* document);

/**
 * Free the map view
 *
 * @param map_view Map view object
 */
void zathura_map_view_free(zathura_map_view_t* map_view);

/**
 * Returns the widget of the map view
 *
 * @param map_view Map view object
 * @return GtkWidget of the map view
 */
GtkWidget* zathura_map_view_get_widget(zathura_map_view_t* map_view);

#endif // MAP_VIEW_H
