#include <GLES3/gl3.h>
#include <android/log.h>
#include "imgui.h"
#include "imgui_impl_opengl3.h"

#define LOGI(...) __android_log_print(ANDROID_LOG_INFO, "MODSMITH", __VA_ARGS__)

extern "C" GLuint modsmith_logo_tex();
extern "C" void   modsmith_reload_logo(const char*);

static bool g_inited = false;
static bool g_open = true;
static bool g_master = true;
static bool g_esp = false, g_aimbot = false, g_aimassist = false;
static bool g_fly = false, g_telekill = false;
static bool g_logoLoaded = false;

static const char* kLogo = "/sdcard/Modsmith/logo.png";

extern "C" void modsmith_render_frame() {
    GLint vp[4]; glGetIntegerv(GL_VIEWPORT, vp);
    if (vp[2] <= 0 || vp[3] <= 0) return;

    if (!g_inited) {
        g_inited = true;
        IMGUI_CHECKVERSION();
        ImGui::CreateContext();
        ImGui::GetIO().IniFilename = nullptr;
        ImGui::StyleColorsDark();
        ImGui_ImplOpenGL3_Init("#version 300 es");
        LOGI("ImGui init OK");
    }

    if (!g_logoLoaded) {
        modsmith_reload_logo(kLogo);
        g_logoLoaded = true;
    }

    ImGui_ImplOpenGL3_NewFrame();
    ImGui::NewFrame();

    if (g_open) {
        ImGui::SetNextWindowPos(ImVec2(90, 90), ImGuiCond_FirstUseEver);
        ImGui::SetNextWindowSize(ImVec2(320, 440), ImGuiCond_FirstUseEver);

        if (ImGui::Begin("MODSMITH · FF 1.92", &g_open)) {
            GLuint tex = modsmith_logo_tex();
            if (tex) { ImGui::Image((void*)(intptr_t)tex, ImVec2(56, 56)); ImGui::SameLine(); }
            ImGui::Text("MODSMITH");
            ImGui::TextDisabled("BY ZURRA MODAPPS");

            ImGui::Separator();
            ImGui::Checkbox("MASTER ENABLE", &g_master);
            if (!g_master) ImGui::BeginDisabled();

            ImGui::Separator();
            ImGui::Checkbox("ESP",        &g_esp);
            ImGui::Checkbox("AIMBOT",     &g_aimbot);
            ImGui::Checkbox("AIM ASSIST", &g_aimassist);
            ImGui::Checkbox("FLY",        &g_fly);
            ImGui::Checkbox("TELEKILL",   &g_telekill);

            if (!g_master) ImGui::EndDisabled();
        }
        ImGui::End();
    }

    ImGui::Render();
    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
}
