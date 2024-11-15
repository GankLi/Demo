/*
 * Copyright (C) 2022 The Android Open Source Project
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *      http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#include <android/asset_manager_jni.h>
#include <android/native_window_jni.h>
#include <game-activity/native_app_glue/android_native_app_glue.h>
#include <iostream>
#include "application/Application.hpp"
#include "inc/log/LogUtil.h"
#include "gpu/GPU.hpp"

struct RenderEngine {
    struct android_app *app{};
    GPU *gpu{};
    Application *app_backend{};
    bool canRender = false;
};

/**
 * Called by the Android runtime whenever events happen so the
 * app can react to it.
 */
static void HandleCmd(struct android_app *app, int32_t cmd) {
    auto *engine = (RenderEngine *)app->userData;
    switch (cmd) {
        case APP_CMD_START:
            if (engine->app->window != nullptr) {
                engine->gpu->initSurface(ANativeWindow_getWidth(app->window), ANativeWindow_getHeight(app->window));
                engine->app_backend->reset(app->window, app->activity->assetManager);
                engine->app_backend->initSoftRender();
                engine->canRender = true;
            }
        case APP_CMD_INIT_WINDOW:
            // The window is being shown, get it ready.
            LOGI("Called - APP_CMD_INIT_WINDOW");
            if (engine->app->window != nullptr) {
                LOGI("Setting a new surface");
                engine->app_backend->reset(app->window, app->activity->assetManager);
                engine->gpu->initSurface(ANativeWindow_getWidth(app->window), ANativeWindow_getHeight(app->window));
                if (!engine->app_backend->isInitialed()) {
                    LOGI("Starting application");
                    engine->app_backend->initSoftRender();
                }
                engine->canRender = true;
            }
            break;
        case APP_CMD_TERM_WINDOW:
            // The window is being hidden or closed, clean it up.
            engine->canRender = false;
            break;
        case APP_CMD_DESTROY:
            // The window is being hidden or closed, clean it up.
            LOGI("Destroying");
            engine->app_backend->cleanup();
        default:
            break;
    }
}

/*
 * Key events filter to GameActivity's android_native_app_glue. This sample does
 * not use/process any input events, return false for all input events so system
 * can still process them.
 */
extern "C" bool SoftRenderKeyEventFilter(const GameActivityKeyEvent *) {
    return false;
}

extern "C" bool SoftRenderMotionEventFilter(const GameActivityMotionEvent *) {
    return false;
}

/*
 * Process user touch and key events. GameActivity double buffers those events,
 * applications can process at any time. All of the buffered events have been
 * reported "handled" to OS. For details, refer to:
 * d.android.com/games/agdk/game-activity/get-started#handle-events
 */
static void HandleInputEvents(struct android_app *app) {
    auto inputBuf = android_app_swap_input_buffers(app);
    if (inputBuf == nullptr) {
        return;
    }

    // For the minimum, apps need to process the exit event (for example,
    // listening to AKEYCODE_BACK). This sample has done that in the Kotlin side
    // and not processing other input events, we just reset the event counter
    // inside the android_input_buffer to keep app glue code in a working state.
    android_app_clear_motion_events(inputBuf);
    android_app_clear_motion_events(inputBuf);
}

void render(struct android_app *app) {
    auto *engine = (RenderEngine *)app->userData;
    engine->gpu->clear();

    for (uint32_t i = 0; i < engine->app_backend->getMWindowWidth(); ++i) {
    	sgl->drawPoint(i, 500, RGBA(255, 255, 255));
    }

//    for (uint32_t i = 0; i < engine->app_backend->getMWindowWidth(); ++i) {
//        for (uint32_t j = 0; j < engine->app_backend->getMWindowHeight(); ++j) {
//            uint32_t v = std::rand() % 255;
//            RGBA color(v, v, v, v);
//            engine->gpu->drawPoint(i, j, color);
//        }
//    }
}

/*
 * Entry point required by the Android Glue library.
 * This can also be achieved more verbosely by manually declaring JNI functions
 * and calling them from the Android application layer.
 */
void android_main(struct android_app *state) {
    RenderEngine engine{};
    Application softBackend{};

    engine.app = state;
    engine.app_backend = &softBackend;
    engine.gpu = sgl;
    state->userData = &engine;
    state->onAppCmd = HandleCmd;

    android_app_set_key_event_filter(state, SoftRenderKeyEventFilter);
    android_app_set_motion_event_filter(state, SoftRenderMotionEventFilter);

    while (!state->destroyRequested) {
        android_poll_source *source;
        auto result = ALooper_pollOnce(engine.canRender ? 0 : -1, nullptr, nullptr,
                                       (void **)&source);
        if (result == ALOOPER_POLL_ERROR) {
            LOGE("ALooper_pollOnce returned an error");
            std::abort();
        }

        if (source != nullptr) {
            source->process(state, source);
        }

        HandleInputEvents(state);

        if (engine.canRender) {
            render(state);
            engine.app_backend->show(engine.gpu->getMFrameBuffer()->mColorBuffer, 0, 0, static_cast<int32_t>(engine.gpu->getMFrameBuffer()->mWidth), static_cast<int32_t>(engine.gpu->getMFrameBuffer()->mHeight));
        }
    }
}