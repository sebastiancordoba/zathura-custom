/* SPDX-License-Identifier: Zlib */

#include "sidebar.h"
#include "zathura.h"
#include <girara/utils.h>
#include <glib/gi18n.h>
#include "document.h"
#include "page.h"
#include "render.h"

struct zathura_sidebar_s {
  zathura_t* zathura;
  GtkWidget* widget;
  GtkWidget* list;
};

zathura_sidebar_t* zathura_sidebar_new(zathura_t* zathura) {
  g_return_val_if_fail(zathura != NULL, NULL);

  zathura_sidebar_t* sidebar = g_malloc0(sizeof(zathura_sidebar_t));
  sidebar->zathura           = zathura;

  sidebar->widget = gtk_scrolled_window_new(NULL, NULL);
  gtk_scrolled_window_set_policy(GTK_SCROLLED_WINDOW(sidebar->widget), GTK_POLICY_NEVER, GTK_POLICY_AUTOMATIC);

  sidebar->list = gtk_box_new(GTK_ORIENTATION_VERTICAL, 5);
  gtk_container_add(GTK_CONTAINER(sidebar->widget), sidebar->list);

  GtkWidget* label = gtk_label_new(_("Sidebar"));
  gtk_box_pack_start(GTK_BOX(sidebar->list), label, FALSE, FALSE, 10);

  gtk_widget_show_all(sidebar->widget);

  return sidebar;
}

static void cb_thumbnail_clicked(GtkWidget* widget, GdkEventButton* event, gpointer data) {
  if (event->type != GDK_BUTTON_PRESS || event->button != 1) {
    return;
  }

  zathura_page_t* page       = data;
  zathura_sidebar_t* sidebar = g_object_get_data(G_OBJECT(widget), "sidebar");
  if (sidebar == NULL) {
    return;
  }

  unsigned int index = zathura_page_get_index(page);
  page_set(sidebar->zathura, index);
}

static void cb_render_completed(ZathuraRenderRequest* UNUSED(request), cairo_surface_t* surface, gpointer data) {
  GtkWidget* image = data;
  if (surface == NULL || image == NULL) {
    return;
  }

  /* Scale surface to fit thumbnail size if needed, but for now just set it */
  gtk_image_set_from_surface(GTK_IMAGE(image), surface);
}

void zathura_sidebar_set_document(zathura_sidebar_t* sidebar, zathura_document_t* document) {
  g_return_if_fail(sidebar != NULL);
  g_return_if_fail(document != NULL);

  /* Clear existing list */
  GList* children = gtk_container_get_children(GTK_CONTAINER(sidebar->list));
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

    gtk_box_pack_start(GTK_BOX(sidebar->list), event_box, FALSE, FALSE, 5);

    g_object_set_data(G_OBJECT(event_box), "sidebar", sidebar);
    g_signal_connect(G_OBJECT(event_box), "button-press-event", G_CALLBACK(cb_thumbnail_clicked), page);

    /* Render thumbnail */
    ZathuraRenderRequest* request = zathura_render_request_new(sidebar->zathura->sync.render_thread, page);
    zathura_render_request_set_render_plain(request, true); // Plain rendering for thumbnails
    g_signal_connect(G_OBJECT(request), "completed", G_CALLBACK(cb_render_completed), image);
    zathura_render_request(request, 0); // Priority 0 (low)
  }
  gtk_widget_show_all(sidebar->list);
}

void zathura_sidebar_free(zathura_sidebar_t* sidebar) {
  if (sidebar == NULL) {
    return;
  }
  g_free(sidebar);
}

GtkWidget* zathura_sidebar_get_widget(zathura_sidebar_t* sidebar) {
  g_return_val_if_fail(sidebar != NULL, NULL);
  return sidebar->widget;
}
