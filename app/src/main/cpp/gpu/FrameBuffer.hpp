//
// Created by gank on 2024/11/15.
//

#ifndef SOFTRENDER_FRAMEBUFFER_HPP
#define SOFTRENDER_FRAMEBUFFER_HPP

#include "../global/Base.hpp"

class FrameBuffer {
public:
    FrameBuffer(uint32_t width, uint32_t height, void* buffer = nullptr);
    ~FrameBuffer();
    FrameBuffer(const FrameBuffer&) = delete;//NOLINT(*-use-equals-delete)

    uint32_t	mWidth{ 0 };
    uint32_t	mHeight{ 0 };
    RGBA*		mColorBuffer{ nullptr };
    bool		mExternBuffer{ false };
};


#endif //SOFTRENDER_FRAMEBUFFER_HPP
