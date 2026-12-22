#include "mods/service.hpp"
#include "mods/svc/log.hpp"
#include "mods/svc/config.h"
#include "mods/svc/resource.h"
#include "mods/svc/texture.h"
#include "mods/svc/ui.h"

// Game includes
#include "f_op/f_op_actor_mng.h"

DEFINE_MOD();

IMPORT_SERVICE(LogService, svc_log);
IMPORT_SERVICE(UiService, svc_ui);
IMPORT_SERVICE(ConfigService, svc_config);
IMPORT_SERVICE(TextureService, svc_texture);
IMPORT_SERVICE(ResourceService, svc_resource);

TextureReplacementHandle handle1 = 0;
TextureReplacementHandle handle2 = 0;
TextureReplacementHandle handle3 = 0;

std::pmr::unordered_map<std::string, std::string> uvNames2Texture = {
    {"al_podM.png", "tex1_128x64_6b0c0e381e32c091_14"}, // good
    {"al_SWgripM.png", "tex1_64x64_9c3e2139933b9bef_14"}, // good
    {"al_SWM.png", ""}
    // probablement le piédestal tex1_128x64_a1c733b6ce9049b6_14
};

static const char* const PRIDES[] ={
    "Rainbow",
    "Lesbian",
    "Gay",
    "Bi",
    "Trans",
    "NonBinary",
    "Pan",
    "Ace"
};
int PRIDES_LENGTH = 8;
static ConfigVarHandle g_varHandle = 0;

static void on_change(ModContext* ctx, ConfigVarHandle, const ConfigVarValue* v,
                      const ConfigVarValue*, void*) {
    const char* pride = PRIDES[v->int_value];
    svc_texture->unregister(mod_ctx, handle1);
    svc_texture->unregister(mod_ctx, handle2);
    svc_texture->unregister(mod_ctx, handle3);

    svc_texture->register_file(mod_ctx, fmt::format("res/{}/tex1_128x64_6b0c0e381e32c091_14.png",pride).c_str(), &handle1);
    svc_texture->register_file(mod_ctx, fmt::format("res/{}/tex1_64x64_9c3e2139933b9bef_14.png", pride).c_str(), &handle2);
    svc_texture->register_file(mod_ctx, fmt::format("res/{}/tex1_32x128_b28f966ce362e1b0_14.png", pride).c_str(), &handle3);
}

static ModResult build(ModContext* ctx, UiElementHandle panel, void*, ModError*) {
    svc_ui->pane_add_section(ctx, panel, "pride sword");
    UiControlDesc c = UI_CONTROL_DESC_INIT;
    c.kind         = UI_CONTROL_DROPDOWN;
    c.label        = "Pride Sword color";
    c.binding      = UI_BINDING_CONFIG_VAR;
    c.config_var   = g_varHandle;
    c.options      = PRIDES;
    c.option_count = PRIDES_LENGTH;
    return svc_ui->pane_add_control(ctx, panel, &c, nullptr);
}

extern "C" {
MOD_EXPORT ModResult mod_initialize(ModError*) {
    ConfigVarDesc desc = CONFIG_VAR_DESC_INIT;
    desc.name = "prideSword";
    desc.type = CONFIG_VAR_INT;
    desc.default_int = 0;
    ModResult r = svc_config->register_var(mod_ctx, &desc, &g_varHandle);
    if (r != MOD_OK) return r;
    svc_config->subscribe(mod_ctx, g_varHandle, on_change, nullptr, nullptr);

    UiModsPanelDesc p = UI_MODS_PANEL_DESC_INIT;
    p.build = build;
    r = svc_ui->register_mods_panel(mod_ctx, &p);
    if (r != MOD_OK) return r;

    int64_t prideInt;
    svc_config->get_int(mod_ctx, g_varHandle, &prideInt);
    const char* pride = PRIDES[prideInt];
    svc_texture->register_file(mod_ctx, fmt::format("res/{}/tex1_128x64_6b0c0e381e32c091_14.png",pride).c_str(), &handle1);
    svc_texture->register_file(mod_ctx, fmt::format("res/{}/tex1_64x64_9c3e2139933b9bef_14.png", pride).c_str(), &handle2);
    svc_texture->register_file(mod_ctx, fmt::format("res/{}/tex1_32x128_b28f966ce362e1b0_14.png", pride).c_str(), &handle3);

    return MOD_OK;
}

MOD_EXPORT ModResult mod_update(ModError*) {
    return MOD_OK;
}

MOD_EXPORT ModResult mod_shutdown(ModError*) {
    svc_texture->unregister(mod_ctx, handle1);
    svc_texture->unregister(mod_ctx, handle2);
    svc_texture->unregister(mod_ctx, handle3);

    return MOD_OK;
}
}
