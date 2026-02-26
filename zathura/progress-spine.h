/* SPDX-License-Identifier: Zlib */

#ifndef PROGRESS_SPINE_H
#define PROGRESS_SPINE_H

#include <gtk/gtk.h>
#include "types.h"

/**
 * Create a new progress spine
 *
 * @param zathura Zathura object
 * @return Progress spine object or NULL if an error occurred
 */
zathura_progress_spine_t* zathura_progress_spine_new(zathura_t* zathura);

/**
 * Set the document for the progress spine
 *
 * @param spine Progress spine object
 * @param document Document object
 */
void zathura_progress_spine_set_document(zathura_progress_spine_t* spine, zathura_document_t* document);

/**
 * Update the current page indicator
 *
 * @param spine Progress spine object
 * @param page_index Current page index
 */
void zathura_progress_spine_update(zathura_progress_spine_t* spine, unsigned int page_index);

/**
 * Free the progress spine
 *
 * @param spine Progress spine object
 */
void zathura_progress_spine_free(zathura_progress_spine_t* spine);

/**
 * Returns the widget of the progress spine
 *
 * @param spine Progress spine object
 * @return GtkWidget of the progress spine
 */
GtkWidget* zathura_progress_spine_get_widget(zathura_progress_spine_t* spine);

#endif // PROGRESS_SPINE_H
