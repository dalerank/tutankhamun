// The config table of the engine switch's texts: engine_switch_texts.json (per language code the dialog's question,
// its buttons' labels and the message when Akhenaten does not start, in UTF-8), described over its C table.

#include "core/config.h"
#include "window/engine_switch.h"

enum engine_switch_text_record {
    ENGINE_SWITCH_TEXTS_STRIDE = (int32_t) (sizeof(engine_switch_texts) / sizeof(int32_t)),
};

const config_name engine_switch_language_names[] = {
    { "en", ENGINE_SWITCH_ENGLISH },
    { "ru", ENGINE_SWITCH_RUSSIAN },
    { 0, 0 },
};

static const config_field engine_switch_text_fields[] = {
    { "question", (int32_t *) engine_switch_texts_by_language[0].question, ENGINE_SWITCH_TEXTS_STRIDE, ENGINE_SWITCH_QUESTION_SIZE, 0, 0, 0, 0,
        CONFIG_WIDTH_TEXT },
    { "switch", (int32_t *) engine_switch_texts_by_language[0].switch_label, ENGINE_SWITCH_TEXTS_STRIDE, ENGINE_SWITCH_LABEL_SIZE, 0, 0, 0, 0,
        CONFIG_WIDTH_TEXT },
    { "download", (int32_t *) engine_switch_texts_by_language[0].download_label, ENGINE_SWITCH_TEXTS_STRIDE, ENGINE_SWITCH_LABEL_SIZE, 0, 0, 0, 0,
        CONFIG_WIDTH_TEXT },
    { "cancel", (int32_t *) engine_switch_texts_by_language[0].cancel_label, ENGINE_SWITCH_TEXTS_STRIDE, ENGINE_SWITCH_LABEL_SIZE, 0, 0, 0, 0,
        CONFIG_WIDTH_TEXT },
    { "start_failed", (int32_t *) engine_switch_texts_by_language[0].start_failed, ENGINE_SWITCH_TEXTS_STRIDE, ENGINE_SWITCH_LABEL_SIZE, 0, 0, 0, 0,
        CONFIG_WIDTH_TEXT },
};

static const config_storage engine_switch_text_storage[] = {
    { engine_switch_texts_by_language, sizeof(engine_switch_texts_by_language) },
};

const config_table engine_switch_text_table = {
    "engine_switch_texts.json",
    "language",
    engine_switch_language_names,
    ENGINE_SWITCH_LANGUAGES,
    CONFIG_TABLE_COLUMNS(engine_switch_text_fields, engine_switch_text_storage),
};
