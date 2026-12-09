#include <furi.h>
#include <gui/gui.h>
#include <gui/view_dispatcher.h>
#include <gui/modules/submenu.h>
#include <gui/modules/widget.h>

#include "ham_study.h"

#define SCREEN_WIDTH  128
#define SCREEN_HEIGHT 64

typedef enum {
    HamStudyViewCategories,
    HamStudyViewTopics,
    HamStudyViewTopic,
} HamStudyView;

typedef struct {
    Gui* gui;
    ViewDispatcher* view_dispatcher;
    Submenu* categories_menu;
    Submenu* topics_menu;
    Widget* topic_widget;
    FuriString* text;
    HamStudyView current_view;
    size_t category_index;
    size_t topic_index;
} HamStudyApp;

static void ham_study_switch_to(HamStudyApp* app, HamStudyView view) {
    app->current_view = view;
    view_dispatcher_switch_to_view(app->view_dispatcher, view);
}

static void ham_study_topic_selected(void* context, uint32_t index) {
    HamStudyApp* app = context;
    const HamStudyCategory* category = &ham_study_categories[app->category_index];
    app->topic_index = index;

    const HamStudyTopic* topic = &category->topics[index];
    furi_string_printf(app->text, "%s\n\n%s", topic->title, topic->body);
    widget_reset(app->topic_widget);
    widget_add_text_scroll_element(
        app->topic_widget, 0, 0, SCREEN_WIDTH, SCREEN_HEIGHT, furi_string_get_cstr(app->text));
    ham_study_switch_to(app, HamStudyViewTopic);
}

static void ham_study_category_selected(void* context, uint32_t index) {
    HamStudyApp* app = context;
    const HamStudyCategory* category = &ham_study_categories[index];
    app->category_index = index;
    app->topic_index = 0;

    submenu_reset(app->topics_menu);
    submenu_set_header(app->topics_menu, category->name);
    for(size_t i = 0; i < category->topic_count; i++) {
        submenu_add_item(
            app->topics_menu, category->topics[i].title, i, ham_study_topic_selected, app);
    }
    ham_study_switch_to(app, HamStudyViewTopics);
}

static bool ham_study_back(void* context) {
    HamStudyApp* app = context;
    switch(app->current_view) {
    case HamStudyViewTopic:
        submenu_set_selected_item(app->topics_menu, app->topic_index);
        ham_study_switch_to(app, HamStudyViewTopics);
        return true;
    case HamStudyViewTopics:
        submenu_set_selected_item(app->categories_menu, app->category_index);
        ham_study_switch_to(app, HamStudyViewCategories);
        return true;
    case HamStudyViewCategories:
    default:
        view_dispatcher_stop(app->view_dispatcher);
        return true;
    }
}

static HamStudyApp* ham_study_alloc(void) {
    HamStudyApp* app = malloc(sizeof(HamStudyApp));
    app->gui = furi_record_open(RECORD_GUI);
    app->view_dispatcher = view_dispatcher_alloc();
    app->categories_menu = submenu_alloc();
    app->topics_menu = submenu_alloc();
    app->topic_widget = widget_alloc();
    app->text = furi_string_alloc();
    app->current_view = HamStudyViewCategories;
    app->category_index = 0;
    app->topic_index = 0;

    submenu_set_header(app->categories_menu, "Ham Study");
    for(size_t i = 0; i < ham_study_category_count; i++) {
        submenu_add_item(
            app->categories_menu,
            ham_study_categories[i].name,
            i,
            ham_study_category_selected,
            app);
    }

    view_dispatcher_set_event_callback_context(app->view_dispatcher, app);
    view_dispatcher_set_navigation_event_callback(app->view_dispatcher, ham_study_back);
    view_dispatcher_add_view(
        app->view_dispatcher, HamStudyViewCategories, submenu_get_view(app->categories_menu));
    view_dispatcher_add_view(
        app->view_dispatcher, HamStudyViewTopics, submenu_get_view(app->topics_menu));
    view_dispatcher_add_view(
        app->view_dispatcher, HamStudyViewTopic, widget_get_view(app->topic_widget));
    view_dispatcher_attach_to_gui(app->view_dispatcher, app->gui, ViewDispatcherTypeFullscreen);
    return app;
}

static void ham_study_free(HamStudyApp* app) {
    view_dispatcher_remove_view(app->view_dispatcher, HamStudyViewTopic);
    view_dispatcher_remove_view(app->view_dispatcher, HamStudyViewTopics);
    view_dispatcher_remove_view(app->view_dispatcher, HamStudyViewCategories);
    widget_free(app->topic_widget);
    submenu_free(app->topics_menu);
    submenu_free(app->categories_menu);
    view_dispatcher_free(app->view_dispatcher);
    furi_string_free(app->text);
    furi_record_close(RECORD_GUI);
    free(app);
}

int32_t ham_study_app(void* p) {
    UNUSED(p);
    HamStudyApp* app = ham_study_alloc();
    ham_study_switch_to(app, HamStudyViewCategories);
    view_dispatcher_run(app->view_dispatcher);
    ham_study_free(app);
    return 0;
}
