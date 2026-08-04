#pragma once
#include "plugin_interface/IAudioPlugin.h"
#include <string>
#include <vector>
#include <memory>

#ifdef _WIN32
#include <windows.h>
#else
#include <dlfcn.h>
#endif

class PluginManager {
public:
    struct PluginHandle {
        void* library;
        IAudioPlugin* instance;
        DestroyPluginFunc destroy;
    };
    std::vector<PluginHandle> plugins;

    bool loadPlugin(const std::string& path);
    IAudioPlugin* lastPlugin() const;
    void unloadAll();
};