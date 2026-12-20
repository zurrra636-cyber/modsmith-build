#include <pthread.h>
#include <android/log.h>
#include <jni.h>

#define LOGI(...) __android_log_print(ANDROID_LOG_INFO, "MODSMITH", __VA_ARGS__)

extern "C" void modsmith_install_egl_hook();

static void* init_thread(void*) {
    LOGI("init thread");
    modsmith_install_egl_hook();
    return nullptr;
}

__attribute__((constructor))
static void on_load() {
    LOGI("libmodsmith loaded");
    pthread_t t;
    pthread_create(&t, nullptr, init_thread, nullptr);
    pthread_detach(t);
}

extern "C" JNIEXPORT jint JNI_OnLoad(JavaVM*, void*) {
    return JNI_VERSION_1_6;
}
