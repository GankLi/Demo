//
// Created by gank on 2024/11/14.
//

#include <random>
#include "SoftEngine.hpp"
#include "utils/log/LogUtil.h"

#define LOG_TAG "SoftEngine"

bool SoftEngine::isInitialed() const { return isInitialized; }

void SoftEngine::reset(ANativeWindow *newWindow, AAssetManager *newManager) {
    mWindow = newWindow;
    mWindowWidth = ANativeWindow_getWidth(mWindow);
    mWindowHeight = ANativeWindow_getHeight(mWindow);
    ANativeWindow_setBuffersGeometry(mWindow, mWindowWidth, mWindowHeight, WINDOW_FORMAT_RGBX_8888);
    LOGD("SoftEngine::reset ANativeWindow = %p [%dx%d]", newWindow, mWindowWidth, mWindowHeight);
}

void SoftEngine::render() {
    ANativeWindow_Buffer outBuffer;
    ARect rect{0, 0, mWindowWidth, mWindowHeight};
    // 锁定窗口并获取缓冲区
    if (ANativeWindow_lock(mWindow, &outBuffer, &rect) == 0) {
        LOGD("SoftEngine::render Rect[%d,%d,%d,%d] Buffer [%dx%d] Format[%d] Stride[%d]",
             rect.left, rect.top, rect.right, rect.bottom,
             outBuffer.width, outBuffer.height, outBuffer.format, outBuffer.stride);

        // 获取像素数据指针，格式为 RGB_888
        auto* pixels = static_cast<uint8_t*>(outBuffer.bits);

        std::random_device rd;
        std::mt19937 gen(rd());
        std::uniform_int_distribution<> dis(0, 255);


        // 绘制10x10的红色方块
        for (int y = 0; y < outBuffer.height; ++y) {
            for (int x = 0; x < outBuffer.stride; ++x) {
                // 每个像素在 RGB_888 格式中占用 3 字节
                int pixelIndex = (y * outBuffer.stride + x) * 4; // 使用 stride 进行定位
                auto color = dis(gen);
                pixels[pixelIndex] = color;       // R
                pixels[pixelIndex + 1] = color;   // G
                pixels[pixelIndex + 2] = color;   // B
            }
        }

        // 解锁窗口并显示
        ANativeWindow_unlockAndPost(mWindow);
    }
}
