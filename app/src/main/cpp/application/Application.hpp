//
// Created by gank on 2024/11/14.
//

#ifndef SOFTRENDER_APPLICATION_HPP
#define SOFTRENDER_APPLICATION_HPP


#include <android/native_window.h>
#include <android/asset_manager_jni.h>

class Application {
public:
    [[nodiscard]] bool isInitialed() const;

    void initSoftRender() { isInitialized = true; }
    void show(void* data, int32_t x, int32_t y, int32_t width, int32_t height);
    void cleanup();
    void reset(ANativeWindow *newWindow, AAssetManager *newManager);

private:
    bool isInitialized = false;
    ANativeWindow* mWindow = nullptr;
    int32_t mWindowWidth{}, mWindowHeight{};
public:
    int32_t getMWindowWidth() const;

    int32_t getMWindowHeight() const;
};


#endif //SOFTRENDER_APPLICATION_HPP
