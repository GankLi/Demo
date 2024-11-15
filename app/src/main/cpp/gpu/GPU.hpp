//
// Created by gank on 2024/11/15.
//

#ifndef SOFTRENDER_GPU_HPP
#define SOFTRENDER_GPU_HPP

#include "../global/Base.hpp"
#include "FrameBuffer.hpp"

#define sgl GPU::getInstance()

class GPU {
public:
    static GPU* getInstance();
    GPU();
    ~GPU();

    [[nodiscard]] FrameBuffer *getMFrameBuffer() const;

    //接受外界传入的bmp对应的内存指针以及窗体的宽/高
    void initSurface(const uint32_t& width, const uint32_t& height, void* buffer = nullptr);
    //清除画布内容
    void clear();

    //传入像素位置，绘制成某种颜色
    void drawPoint(const uint32_t& x, const uint32_t& y, const RGBA& color);
private:

    static GPU* mInstance;
    FrameBuffer* mFrameBuffer{ nullptr };
};


#endif //SOFTRENDER_GPU_HPP
