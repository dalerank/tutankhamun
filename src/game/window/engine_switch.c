// The front menu's switch to Akhenaten: its icon at the screen's top right, drawn straight into the screen's pixels like
// the link buttons, opaque, brighter under the mouse and darker when Akhenaten is not there (the corner lies outside the
// menu's picture at the larger sizes, so the pixels under it are not drawn again and a blend would pile up). A click
// opens a dialog that explains it and offers [Switch] (or [Download], the itch.io page, when it is missing) and
// [Cancel]. Switch starts Akhenaten with the game folder and the window's mode and, only when it started, closes the
// game; otherwise a message says so. The texts are those of the chosen language when engine_switch_texts.json has it,
// else the English ones.

#include "window/engine_switch.h"
#include "graphics/button_border.h"
#include "graphics/graphics_data.h"
#include "graphics/image_collection.h"
#include "graphics/panel_draw.h"
#include "graphics/screen_pixels.h"
#include "graphics/text_draw.h"
#include "host/host_window.h"
#include "input/input_data.h"
#include "platform/other_engine.h"
#include "platform/platform_dialog.h"
#include "platform/platform_shell.h"
#include "text/lang_pack.h"
#include "window/engine_switch_icon.h"
#include "window/main_menu_links.h"
#include "window/message_box.h"
#include "window/window_data.h"
#include "window/window_image_group.h"
#include <string.h>

enum engine_switch_icon_place {
    ICON_RIGHT = 16,
    ICON_TOP = 16,
    ICON_ALPHA_PRESENT = 216,
    ICON_ALPHA_PRESENT_HOVERED = 255,
    ICON_ALPHA_MISSING = 96,
    ICON_ALPHA_MISSING_HOVERED = 144,
    SCREEN_BLACK = 0,
};

enum engine_switch_dialog_layout {
    DIALOG_X = 112,
    DIALOG_Y = 144,
    DIALOG_WIDTH_BLOCKS = 26,
    DIALOG_HEIGHT_BLOCKS = 12,
    DIALOG_WIDTH = DIALOG_WIDTH_BLOCKS * 16,
    TITLE_Y = 16,
    TEXT_Y = 56,
    TEXT_MARGIN = 24,
    BUTTON_Y = 146,
    BUTTON_MARGIN = 32,
    BUTTON_WIDTH = 160,
    BUTTON_HEIGHT = 26,
    BUTTON_LABEL_Y = 8,
    ACTION_BUTTON_X = BUTTON_MARGIN,
    CANCEL_BUTTON_X = DIALOG_WIDTH - BUTTON_MARGIN - BUTTON_WIDTH,
};

static const char dialog_title[] = "Akhenaten";
static const char download_url[] = "https://dalerank.itch.io/Akhenaten";

engine_switch_texts engine_switch_texts_by_language[ENGINE_SWITCH_LANGUAGES] = {
    [ENGINE_SWITCH_ENGLISH] = {
        "Akhenaten \xE2\x80\x94 the game remade in C++, with optional improvements; a work in progress. Switch to Akhenaten?",
        "Switch",
        "Download",
        "Cancel",
        "Could not start Akhenaten",
    },
    [ENGINE_SWITCH_RUSSIAN] = {
        "Akhenaten \xE2\x80\x94 \xD0\xB8\xD0\xB3\xD1\x80\xD0\xB0, \xD0\xBF\xD0\xB5\xD1\x80\xD0\xB5\xD0\xB4\xD0\xB5\xD0\xBB\xD0\xB0\xD0\xBD\xD0\xBD\xD0\xB0\xD1\x8F "
        "\xD0\xBD\xD0\xB0 C++, \xD1\x81 \xD0\xBD\xD0\xB5\xD0\xBE\xD0\xB1\xD1\x8F\xD0\xB7\xD0\xB0\xD1\x82\xD0\xB5\xD0\xBB\xD1\x8C\xD0\xBD\xD1\x8B\xD0\xBC\xD0\xB8 "
        "\xD1\x83\xD0\xBB\xD1\x83\xD1\x87\xD1\x88\xD0\xB5\xD0\xBD\xD0\xB8\xD1\x8F\xD0\xBC\xD0\xB8; \xD0\xB2 "
        "\xD1\x80\xD0\xB0\xD0\xB7\xD1\x80\xD0\xB0\xD0\xB1\xD0\xBE\xD1\x82\xD0\xBA\xD0\xB5. \xD0\x9F\xD0\xB5\xD1\x80\xD0\xB5\xD0\xB9\xD1\x82\xD0\xB8 \xD0\xB2 Akhenaten?",
        "\xD0\x9F\xD0\xB5\xD1\x80\xD0\xB5\xD0\xB9\xD1\x82\xD0\xB8",
        "\xD0\xA1\xD0\xBA\xD0\xB0\xD1\x87\xD0\xB0\xD1\x82\xD1\x8C",
        "\xD0\x9E\xD1\x82\xD0\xBC\xD0\xB5\xD0\xBD\xD0\xB0",
        "\xD0\x9D\xD0\xB5 \xD1\x83\xD0\xB4\xD0\xB0\xD0\xBB\xD0\xBE\xD1\x81\xD1\x8C \xD0\xB7\xD0\xB0\xD0\xBF\xD1\x83\xD1\x81\xD1\x82\xD0\xB8\xD1\x82\xD1\x8C Akhenaten",
    },
};

static other_engine_state engine_state;
static int32_t dialog_shown;

static int32_t icon_left(void)
{
    return g_screen_width - ICON_RIGHT - ENGINE_SWITCH_ICON_SIZE;
}

static int32_t on_screen(int32_t x, int32_t y)
{
    return x >= 0 && x < g_screen_width && y >= 0 && y < g_screen_height;
}

static int32_t inside(int32_t x, int32_t y, int32_t width, int32_t height)
{
    return mouse_x >= x && mouse_x < x + width && mouse_y >= y && mouse_y < y + height;
}

static int32_t icon_under_mouse(void)
{
    return inside(icon_left(), ICON_TOP, ENGINE_SWITCH_ICON_SIZE, ENGINE_SWITCH_ICON_SIZE);
}

static int32_t button_shown(void)
{
    return engine_state != OTHER_ENGINE_UNSUPPORTED;
}

static const engine_switch_texts *current_texts(void)
{
    const char *code = lang_pack_code();
    for (int32_t i = 0; engine_switch_language_names[i].name; i++) {
        if (strcmp(engine_switch_language_names[i].name, code) == 0) {
            return &engine_switch_texts_by_language[engine_switch_language_names[i].value];
        }
    }
    return &engine_switch_texts_by_language[ENGINE_SWITCH_ENGLISH];
}

static const char *game_text(const char *utf8, char *text, size_t size)
{
    lang_pack_game_text(utf8, text, size);
    return text;
}

void engine_switch_find_engine(void)
{
    engine_state = other_engine_find();
}

static void draw_icon(void)
{
    int32_t hovered = !dialog_shown && icon_under_mouse();
    int32_t alpha;
    if (engine_state == OTHER_ENGINE_PRESENT) {
        alpha = hovered ? ICON_ALPHA_PRESENT_HOVERED : ICON_ALPHA_PRESENT;
    } else {
        alpha = hovered ? ICON_ALPHA_MISSING_HOVERED : ICON_ALPHA_MISSING;
    }
    for (int32_t row = 0; row < ENGINE_SWITCH_ICON_SIZE; row++) {
        for (int32_t column = 0; column < ENGINE_SWITCH_ICON_SIZE; column++) {
            int32_t x = icon_left() + column;
            int32_t y = ICON_TOP + row;
            if (!on_screen(x, y)) {
                continue;
            }
            int32_t pixel = row * ENGINE_SWITCH_ICON_SIZE + column;
            uint16_t drawn = main_menu_link_blend_pixel(SCREEN_BLACK, engine_switch_icon_colors[pixel], alpha, 0);
            pixel_write(screen_pixel_address(x, y), drawn);
        }
    }
}

static void draw_button(int32_t x, int32_t y, const char *label)
{
    char text[ENGINE_SWITCH_LABEL_SIZE];
    button_border_draw(x, y, BUTTON_WIDTH, BUTTON_HEIGHT, inside(x, y, BUTTON_WIDTH, BUTTON_HEIGHT));
    text_draw_centered((const uint8_t *) game_text(label, text, sizeof(text)), x, y + BUTTON_LABEL_Y, BUTTON_WIDTH, image_group(IMAGE_GROUP_FONT_BLACK), 0);
}

static void draw_dialog(void)
{
    const engine_switch_texts *texts = current_texts();
    int32_t x = ui_origin_x + DIALOG_X;
    int32_t y = ui_origin_y + DIALOG_Y;
    char question[ENGINE_SWITCH_QUESTION_SIZE];
    outer_panel_draw(x, y, DIALOG_WIDTH_BLOCKS, DIALOG_HEIGHT_BLOCKS);
    text_draw_centered((const uint8_t *) dialog_title, x, y + TITLE_Y, DIALOG_WIDTH, image_group(IMAGE_GROUP_FONT_LARGE), 0);
    text_draw_multiline(game_text(texts->question, question, sizeof(question)), x + TEXT_MARGIN, y + TEXT_Y, DIALOG_WIDTH - (2 * TEXT_MARGIN),
        image_group(IMAGE_GROUP_FONT_BLACK), 0);
    const char *action = engine_state == OTHER_ENGINE_PRESENT ? texts->switch_label : texts->download_label;
    draw_button(x + ACTION_BUTTON_X, y + BUTTON_Y, action);
    draw_button(x + CANCEL_BUTTON_X, y + BUTTON_Y, texts->cancel_label);
}

void engine_switch_draw(void)
{
    if (!button_shown()) {
        return;
    }
    draw_icon();
    if (dialog_shown) {
        draw_dialog();
    }
}

int32_t engine_switch_dialog_shown(void)
{
    return dialog_shown;
}

void engine_switch_dialog_close(void)
{
    dialog_shown = 0;
    window_redraw_request = 1;
}

static void switch_engine(void)
{
    if (other_engine_start(settings_data.fullscreen != 0, g_screen_width, g_screen_height)) {
        game_quit_request = GAME_QUIT_REQUESTED;
        window_redraw_request = 1;
        return;
    }
    engine_switch_dialog_close();
    char text[ENGINE_SWITCH_LABEL_SIZE];
    window_message_box_show(dialog_title, game_text(current_texts()->start_failed, text, sizeof(text)), PLATFORM_BOX_OK);
    mouse_buttons = 0;
}

static void take_action(void)
{
    if (engine_state != OTHER_ENGINE_PRESENT) {
        engine_switch_dialog_close();
        platform_shell_open(platform_main_window, "open", download_url);
        return;
    }
    switch_engine();
}

static void handle_dialog_input(void)
{
    if (mouse_right_went_up) {
        engine_switch_dialog_close();
        return;
    }
    if (!mouse_left_went_up) {
        return;
    }
    int32_t x = ui_origin_x + DIALOG_X;
    int32_t y = ui_origin_y + DIALOG_Y;
    if (inside(x + ACTION_BUTTON_X, y + BUTTON_Y, BUTTON_WIDTH, BUTTON_HEIGHT)) {
        take_action();
    } else if (inside(x + CANCEL_BUTTON_X, y + BUTTON_Y, BUTTON_WIDTH, BUTTON_HEIGHT)) {
        engine_switch_dialog_close();
    }
}

int32_t engine_switch_handle_input(void)
{
    if (!button_shown()) {
        return 0;
    }
    if (dialog_shown) {
        handle_dialog_input();
        return 1;
    }
    if (!mouse_left_went_up || !icon_under_mouse()) {
        return 0;
    }
    dialog_shown = 1;
    window_redraw_request = 1;
    return 1;
}
