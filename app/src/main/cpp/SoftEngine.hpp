//
// Created by gank on 2024/11/14.
//

#ifndef SOFTRENDER_SOFTENGINE_HPP
#define SOFTRENDER_SOFTENGINE_HPP


#include <android/native_window.h>
#include <android/asset_manager_jni.h>

class SoftEngine {
public:
    [[nodiscard]] bool isInitialed() const;

    void initSoftRender() { isInitialized = true; }
    void render();
    void cleanup() {}
    void cleanupSwapChain() {}
    void reset(ANativeWindow *newWindow, AAssetManager *newManager);

private:
    bool isInitialized = false;
    ANativeWindow* mWindow = nullptr;
    int32_t mWindowWidth, mWindowHeight;
};


#endif //SOFTRENDER_SOFTENGINE_HPP
