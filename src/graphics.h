#include <stdint.h>
#include <orbis/libkernel.h>
#include <orbis/VideoOut.h>
#ifndef GRAPHICS_H
#define GRAPHICS_H
struct Color { uint8_t r,g,b; };
class Scene2D {
 int width,height,depth,video; off_t directMemOff; size_t directMemAllocationSize;
 uintptr_t videoMemSP; void*videoMem; char**frameBuffers; OrbisKernelEqueue flipQueue;
 OrbisVideoOutBufferAttribute attr; int frameBufferSize,frameBufferCount,activeFrameBufferIdx;
 bool initFlipQueue(); bool allocateFrameBuffers(int); char*allocateDisplayMem(size_t); bool allocateVideoMem(size_t,int); void deallocateVideoMem();
public:
 Scene2D(int,int,int); ~Scene2D(); bool Init(size_t,int); void SubmitFlip(int); void FrameWait(int); void FrameBufferSwap(); void FrameBufferClear(); void FrameBufferFill(Color); void DrawPixel(int,int,Color); void DrawRectangle(int,int,int,int,Color);
};
#endif