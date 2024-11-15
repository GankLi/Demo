//
// Created by gank on 2024/11/14.
//

#include <random>
#include "Application.hpp"
#include "../inc/log/LogUtil.h"

#define LOG_TAG "SoftEngine"

bool Application::isInitialed() const { return isInitialized; }

void Application::reset(ANativeWindow *newWindow, AAssetManager *newManager) {
    mWindow = newWindow;
    mWindowWidth = ANativeWindow_getWidth(mWindow);
    mWindowHeight = ANativeWindow_getHeight(mWindow);
    ANativeWindow_setBuffersGeometry(mWindow, mWindowWidth, mWindowHeight, WINDOW_FORMAT_RGBX_8888);
    LOGD("SoftEngine::reset ANativeWindow = %p [%dx%d]", newWindow, mWindowWidth, mWindowHeight);
}

void Application::show(void* data, int32_t x, int32_t y, int32_t width, int32_t height) {
    ANativeWindow_Buffer outBuffer;
    ARect rect{0, 0, mWindowWidth, mWindowHeight};
    // 锁定窗口并获取缓冲区
    if (ANativeWindow_lock(mWindow, &outBuffer, &rect) == 0) {
        memcpy(outBuffer.bits, data, width * height * 4);
        // 解锁窗口并显示
        ANativeWindow_unlockAndPost(mWindow);
    }
}

void Application::cleanup() {
    mWindow = nullptr;
}

int32_t Application::getMWindowWidth() const {
    return mWindowWidth;
}

int32_t Application::getMWindowHeight() const {
    return mWindowHeight;
}
