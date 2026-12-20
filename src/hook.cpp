#include <EGL/egl.h>
#include <dlfcn.h>
#include <android/log.h>
#include "plthook.h"

#define LOGI(...) __android_log_print(ANDROID_LOG_INFO, "MODSMITH", __VA_ARGS__)

extern "C" void modsmith_render_frame();

typedef EGLBoolean (*eglSwapBuffers_t)(EGLDisplay, EGLSurface);
static eglSwapBuffers_t orig_swap = nullptr;

static EGLBoolean hook_swap(EGLDisplay dpy, EGLSurface surf) {
    if (!orig_swap) orig_swap = (eglSwapBuffers_t)dlsym(RTLD_NEXT, "eglSwapBuffers");
    modsmith_render_frame();
    return orig_swap(dpy, surf);
}

extern "C" void modsmith_install_egl_hook() {
    void* sym = dlsym(RTLD_DEFAULT, "eglSwapBuffers");
    if (!sym) { LOGI("eglSwapBuffers not found"); return; }

    void* egl = dlopen("libEGL.so", RTLD_NOW);
    if (!egl) { LOGI("libEGL open failed"); return; }

    plthook_t* ph;
    if (plthook_open_by_handle(&ph, egl) == 0) {
        plthook_replace(ph, "eglSwapBuffers", (void*)hook_swap, (void**)&orig_swap);
        plthook_close(ph);
        LOGI("plthook installed");
    } else {
        LOGI("plthook failed");
    }
}
