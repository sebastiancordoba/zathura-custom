/* SPDX-License-Identifier: Zlib */

#include "progress-spine.h"
#include "zathura.h"
#include "document.h"
#include <math.h>

struct zathura_progress_spine_s {
  zathura_t* zathura;
  GtkWidget* drawing_area;
  zathura_document_t* document;
  unsigned int current_page;
};

static gboolean cb_draw(GtkWidget* widget, cairo_t* cr, gpointer data) {
  zathura_progress_spine_t* spine = data;
  if (spine->document == NULL) {
    return FALSE;
  }

  GtkAllocation allocation;
  gtk_widget_get_allocation(widget, &allocation);
  int width  = allocation.width;
  int height = allocation.height;

  unsigned int number_of_pages = zathura_document_get_number_of_pages(spine->document);
  if (number_of_pages == 0) {
    return FALSE;
  }

  /* Draw background line */
  cairo_set_source_rgba(cr, 0.3, 0.3, 0.3, 0.5);
  cairo_set_line_width(cr, 2.0);
  cairo_move_to(cr, width / 2.0, 0);
  cairo_line_to(cr, width / 2.0, height);
  cairo_stroke(cr);

  /* Draw segments */
  double step = (double)height / number_of_pages;
  cairo_set_source_rgba(cr, 0.5, 0.5, 0.5, 1.0);
  cairo_set_line_width(cr, 1.0);
  for (unsigned int i = 0; i < number_of_pages; i++) {
    double y = i * step;
    cairo_move_to(cr, width / 2.0 - 5, y);
    cairo_line_to(cr, width / 2.0 + 5, y);
    cairo_stroke(cr);
  }

  /* Draw head (current page) */
  double head_y = spine->current_page * step + step / 2.0;
  cairo_set_source_rgb(cr, 1.0, 1.0, 1.0); // White head
  cairo_arc(cr, width / 2.0, head_y, 6.0, 0, 2 * M_PI);
  cairo_fill(cr);

  return FALSE;
}

static gboolean cb_button_press(GtkWidget* widget, GdkEventButton* event, gpointer data) {
  zathura_progress_spine_t* spine = data;
  if (spine->document == NULL) {
    return FALSE;
  }

  GtkAllocation allocation;
  gtk_widget_get_allocation(widget, &allocation);
  int height = allocation.height;

  unsigned int number_of_pages = zathura_document_get_number_of_pages(spine->document);
  unsigned int page_index      = (event->y / height) * number_of_pages;
  if (page_index >= number_of_pages) {
    page_index = number_of_pages - 1;
  }

  page_set(spine->zathura, page_index);

  return TRUE;
}

zathura_progress_spine_t* zathura_progress_spine_new(zathura_t* zathura) {
  g_return_val_if_fail(zathura != NULL, NULL);

  zathura_progress_spine_t* spine = g_malloc0(sizeof(zathura_progress_spine_t));
  spine->zathura                  = zathura;
  spine->drawing_area             = gtk_drawing_area_new();

  gtk_widget_set_size_request(spine->drawing_area, 20, -1);
  gtk_widget_add_events(spine->drawing_area, GDK_BUTTON_PRESS_MASK | GDK_BUTTON_RELEASE_MASK | GDK_POINTER_MOTION_MASK);

  g_signal_connect(G_OBJECT(spine->drawing_area), "draw", G_CALLBACK(cb_draw), spine);
  g_signal_connect(G_OBJECT(spine->drawing_area), "button-press-event", G_CALLBACK(cb_button_press), spine);

  return spine;
}

void zathura_progress_spine_set_document(zathura_progress_spine_t* spine, zathura_document_t* document) {
  g_return_if_fail(spine != NULL);
  spine->document = document;
  gtk_widget_queue_draw(spine->drawing_area);
}

void zathura_progress_spine_update(zathura_progress_spine_t* spine, unsigned int page_index) {
  g_return_if_fail(spine != NULL);
  spine->current_page = page_index;
  gtk_widget_queue_draw(spine->drawing_area);
}

void zathura_progress_spine_free(zathura_progress_spine_t* spine) {
  if (spine == NULL) {
    return;
  }
  g_free(spine);
}

GtkWidget* zathura_progress_spine_get_widget(zathura_progress_spine_t* spine) {
  g_return_val_if_fail(spine != NULL, NULL);
  return spine->drawing_area;
}
