// The front menu's switch to the other engine (engine_switch.c): Akhenaten's icon at the screen's top right, its dialog,
// and the dialog's texts by language (engine_switch_texts.json, engine_switch_config.c).

#ifndef WINDOW_ENGINE_SWITCH_H
#define WINDOW_ENGINE_SWITCH_H

#include "core/config.h"
#include <stdint.h>

enum engine_switch_language {
    ENGINE_SWITCH_ENGLISH = 0,
    ENGINE_SWITCH_RUSSIAN = 1,
    ENGINE_SWITCH_LANGUAGES = 2,
};

enum engine_switch_text_size {
    ENGINE_SWITCH_QUESTION_SIZE = 256,
    ENGINE_SWITCH_LABEL_SIZE = 64,
};

typedef struct engine_switch_texts {
    char question[ENGINE_SWITCH_QUESTION_SIZE];
    char switch_label[ENGINE_SWITCH_LABEL_SIZE];
    char download_label[ENGINE_SWITCH_LABEL_SIZE];
    char cancel_label[ENGINE_SWITCH_LABEL_SIZE];
    char start_failed[ENGINE_SWITCH_LABEL_SIZE];
} engine_switch_texts;

extern engine_switch_texts engine_switch_texts_by_language[ENGINE_SWITCH_LANGUAGES];
extern const config_name engine_switch_language_names[];

void engine_switch_find_engine(void);
void engine_switch_draw(void);
int32_t engine_switch_handle_input(void);
int32_t engine_switch_dialog_shown(void);
void engine_switch_dialog_close(void);

#endif
