/* SPDX-License-Identifier: Zlib */

#include "map-view.h"
#include "zathura.h"
#include <girara/utils.h>
#include <glib/gi18n.h>
#include "document.h"
#include "page.h"
#include "render.h"

struct zathura_map_view_s {
  zathura_t* zathura;
  GtkWidget* widget;
  GtkWidget* flowbox;
};

zathura_map_view_t* zathura_map_view_new(zathura_t* zathura) {
  g_return_val_if_fail(zathura != NULL, NULL);

  zathura_map_view_t* map_view = g_malloc0(sizeof(zathura_map_view_t));
  map_view->zathura            = zathura;

  map_view->widget = gtk_scrolled_window_new(NULL, NULL);
  gtk_scrolled_window_set_policy(GTK_SCROLLED_WINDOW(map_view->widget), GTK_POLICY_AUTOMATIC, GTK_POLICY_AUTOMATIC);

  map_view->flowbox = gtk_flow_box_new();
  gtk_widget_set_valign(GTK_WIDGET(map_view->flowbox), GTK_ALIGN_START);
  gtk_flow_box_set_max_children_per_line(GTK_FLOW_BOX(map_view->flowbox), 10);
  gtk_flow_box_set_selection_mode(GTK_FLOW_BOX(map_view->flowbox), GTK_SELECTION_NONE);
  gtk_flow_box_set_column_spacing(GTK_FLOW_BOX(map_view->flowbox), 10);
  gtk_flow_box_set_row_spacing(GTK_FLOW_BOX(map_view->flowbox), 10);
  g_object_set(map_view->flowbox, "margin", 20, NULL);

  gtk_container_add(GTK_CONTAINER(map_view->widget), map_view->flowbox);
  gtk_widget_show_all(map_view->widget);

  return map_view;
}

static void cb_thumbnail_clicked(GtkWidget* widget, GdkEventButton* event, gpointer data) {
  if (event->type != GDK_BUTTON_PRESS || event->button != 1) {
    return;
  }

  zathura_page_t* page         = data;
  zathura_map_view_t* map_view = g_object_get_data(G_OBJECT(widget), "map_view");
  if (map_view == NULL) {
    return;
  }

  unsigned int index = zathura_page_get_index(page);
  page_set(map_view->zathura, index);

  /* Optionally switch back to the document view automatically */
  if (map_view->zathura->ui.stack != NULL) {
    gtk_stack_set_visible_child_name(GTK_STACK(map_view->zathura->ui.stack), "document");
  }
}

static void cb_render_completed(ZathuraRenderRequest* UNUSED(request), cairo_surface_t* surface, gpointer data) {
  GtkWidget* image = data;
  if (surface == NULL || image == NULL) {
    return;
  }

  /* Scale surface for map view - similar to sidebar but maybe slightly larger */
  gtk_image_set_from_surface(GTK_IMAGE(image), surface);
}

void zathura_map_view_set_document(zathura_map_view_t* map_view, zathura_document_t* document) {
  g_return_if_fail(map_view != NULL);
  g_return_if_fail(document != NULL);

  /* Clear existing list */
  GList* children = gtk_container_get_children(GTK_CONTAINER(map_view->flowbox));
  for (GList* iter = children; iter != NULL; iter = g_list_next(iter)) {
    gtk_widget_destroy(GTK_WIDGET(iter->data));
  }
  g_list_free(children);

  unsigned int number_of_pages = zathura_document_get_number_of_pages(document);
  for (unsigned int i = 0; i < number_of_pages; i++) {
    zathura_page_t* page = zathura_document_get_page(document, i);

    GtkWidget* event_box = gtk_event_box_new();
    GtkWidget* box       = gtk_box_new(GTK_ORIENTATION_VERTICAL, 2);
    gtk_container_add(GTK_CONTAINER(event_box), box);

    GtkWidget* image = gtk_image_new();
    gtk_box_pack_start(GTK_BOX(box), image, FALSE, FALSE, 0);

    g_autofree char* label_text = g_strdup_printf("%u", i + 1);
    GtkWidget* label            = gtk_label_new(label_text);
    gtk_box_pack_start(GTK_BOX(box), label, FALSE, FALSE, 0);

    gtk_container_add(GTK_CONTAINER(map_view->flowbox), event_box);

    g_object_set_data(G_OBJECT(event_box), "map_view", map_view);
    g_signal_connect(G_OBJECT(event_box), "button-press-event", G_CALLBACK(cb_thumbnail_clicked), page);

    /* Render thumbnail */
    ZathuraRenderRequest* request = zathura_render_request_new(map_view->zathura->sync.render_thread, page);
    zathura_render_request_set_render_plain(request, true); // Plain rendering for thumbnails
    g_signal_connect(G_OBJECT(request), "completed", G_CALLBACK(cb_render_completed), image);
    zathura_render_request(request, 0); // Priority 0 (low)
  }
  gtk_widget_show_all(map_view->flowbox);
}

void zathura_map_view_free(zathura_map_view_t* map_view) {
  if (map_view == NULL) {
    return;
  }
  g_free(map_view);
}

GtkWidget* zathura_map_view_get_widget(zathura_map_view_t* map_view) {
  g_return_val_if_fail(map_view != NULL, NULL);
  return map_view->widget;
}
