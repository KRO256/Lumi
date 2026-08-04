#include "PluginManager.h"
#include <iostream>

bool PluginManager::loadPlugin(const std::string& path) {
#ifdef _WIN32
    HMODULE handle = LoadLibraryA(path.c_str());
    if(!handle) return false;
    auto create = (CreatePluginFunc)GetProcAddress(handle, "createPlugin");
    auto destroy = (DestroyPluginFunc)GetProcAddress(handle, "destroyPlugin");
#else
    void* handle = dlopen(path.c_str(), RTLD_LAZY);
    if(!handle) {
        std::cerr << dlerror() << std::endl;
        return false;
    }
    auto create = (CreatePluginFunc)dlsym(handle, "createPlugin");
    auto destroy = (DestroyPluginFunc)dlsym(handle, "destroyPlugin");
#endif
    if(!create || !destroy) {
#ifdef _WIN32
        FreeLibrary(handle);
#else
        dlclose(handle);
#endif
        return false;
    }
    IAudioPlugin* p = create();
    plugins.push_back({handle, p, destroy});
    return true;
}

IAudioPlugin* PluginManager::lastPlugin() const {
    if(plugins.empty()) return nullptr;
    return plugins.back().instance;
}

void PluginManager::unloadAll() {
    for(auto& p : plugins) {
        p.destroy(p.instance);
#ifdef _WIN32
        FreeLibrary((HMODULE)p.library);
#else
        dlclose(p.library);
#endif
    }
    plugins.clear();
}