#include <GLES3/gl3.h>
#include <android/log.h>
#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

#define LOGI(...) __android_log_print(ANDROID_LOG_INFO, "MODSMITH", __VA_ARGS__)

static GLuint g_tex = 0;
static int    g_w = 0, g_h = 0;

extern "C" void modsmith_reload_logo(const char* path) {
    if (g_tex) { glDeleteTextures(1, &g_tex); g_tex = 0; }
    int w, h, ch;
    unsigned char* data = stbi_load(path, &w, &h, &ch, 4);
    if (!data) { LOGI("logo failed: %s", path); return; }
    glGenTextures(1, &g_tex);
    glBindTexture(GL_TEXTURE_2D, g_tex);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, w, h, 0, GL_RGBA, GL_UNSIGNED_BYTE, data);
    stbi_image_free(data);
    g_w = w; g_h = h;
    LOGI("logo loaded %dx%d", w, h);
}

extern "C" GLuint modsmith_logo_tex() { return g_tex; }
