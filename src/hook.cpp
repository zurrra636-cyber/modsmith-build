#include <EGL/egl.h>
#include <dlfcn.h>
#include <android/log.h>
#include <link.h>
#include <unistd.h>
#include <stdint.h>
#include <string.h>
#include <sys/mman.h>

#define LOGI(...) __android_log_print(ANDROID_LOG_INFO, "MODSMITH", __VA_ARGS__)

extern "C" void modsmith_render_frame();

typedef EGLBoolean (*eglSwapBuffers_t)(EGLDisplay, EGLSurface);
static eglSwapBuffers_t orig_swap = nullptr;

static EGLBoolean hook_swap(EGLDisplay dpy, EGLSurface surf) {
    if (!orig_swap) {
        orig_swap = (eglSwapBuffers_t)dlsym(RTLD_NEXT, "eglSwapBuffers");
    }
    modsmith_render_frame();
    return orig_swap ? orig_swap(dpy, surf) : EGL_FALSE;
}

struct PatchData {
    const char* sym;
    void* new_fn;
    void** old_fn;
};

static int patch_cb(struct dl_phdr_info* info, size_t, void* ptr) {
    auto* d = (PatchData*)ptr;
    if (!info->dlpi_name) return 0;
    if (!strstr(info->dlpi_name, "libunity.so") && !strstr(info->dlpi_name, "libEGL.so")) return 0;

    for (int i = 0; i < info->dlpi_phnum; i++) {
        const ElfW(Phdr)* phdr = &info->dlpi_phdr[i];
        if (phdr->p_type != PT_DYNAMIC) continue;

        ElfW(Dyn)* dyn = (ElfW(Dyn)*)(info->dlpi_addr + phdr->p_vaddr);
        const char* strtab = nullptr;
        ElfW(Sym)* symtab = nullptr;
        ElfW(Rela)* rela = nullptr;
        size_t relasz = 0;

        for (; dyn->d_tag != DT_NULL; dyn++) {
            if (dyn->d_tag == DT_STRTAB) strtab = (const char*)dyn->d_un.d_ptr;
            if (dyn->d_tag == DT_SYMTAB) symtab = (ElfW(Sym)*)dyn->d_un.d_ptr;
            if (dyn->d_tag == DT_JMPREL) rela = (ElfW(Rela)*)dyn->d_un.d_ptr;
            if (dyn->d_tag == DT_PLTRELSZ) relasz = dyn->d_un.d_val;
        }

        if (!strtab || !symtab || !rela || relasz == 0) continue;

        size_t count = relasz / sizeof(ElfW(Rela));
        for (size_t i = 0; i < count; i++) {
            ElfW(Sym)* sym = &symtab[ELF64_R_SYM(rela[i].r_info)];
            const char* name = strtab + sym->st_name;
            if (strcmp(name, d->sym) == 0) {
                void** got = (void**)(info->dlpi_addr + rela[i].r_offset);
                uintptr_t page = (uintptr_t)got & ~(PAGE_SIZE - 1);
                mprotect((void*)page, PAGE_SIZE, PROT_READ | PROT_WRITE);
                if (d->old_fn && !*d->old_fn) *d->old_fn = *got;
                *got = d->new_fn;
                __builtin___clear_cache((char*)got, (char*)got + sizeof(void*));
                LOGI("GOT patched: %s in %s", d->sym, info->dlpi_name);
                return 1;
            }
        }
    }
    return 0;
}

extern "C" void modsmith_install_egl_hook() {
    for (int i = 0; i < 40; i++) {
        PatchData data = { "eglSwapBuffers", (void*)hook_swap, (void**)&orig_swap };
        dl_iterate_phdr(patch_cb, &data);
        if (orig_swap) break;
        usleep(500000);
    }
    LOGI("hook_swap=%p orig_swap=%p", (void*)hook_swap, (void*)orig_swap);
}
