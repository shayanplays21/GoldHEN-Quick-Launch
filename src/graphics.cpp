#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <errno.h>
#include "graphics.h"
Scene2D::Scene2D(int w,int h,int d):width(w),height(h),depth(d),video(0),directMemOff(0),directMemAllocationSize(0),videoMemSP(0),videoMem(NULL),frameBuffers(NULL),frameBufferSize(w*h*d),frameBufferCount(0),activeFrameBufferIdx(0){}
Scene2D::~Scene2D(){if(videoMem)deallocateVideoMem();}
bool Scene2D::Init(size_t memSize,int num){video=sceVideoOutOpen(ORBIS_VIDEO_USER_MAIN,ORBIS_VIDEO_OUT_BUS_MAIN,0,0);videoMem=NULL;if(video<0)return false;if(!initFlipQueue()||!allocateVideoMem(memSize,0x200000)||!allocateFrameBuffers(num))return false;sceVideoOutSetFlipRate(video,0);return true;}
bool Scene2D::initFlipQueue(){if(sceKernelCreateEqueue(&flipQueue,"GoldHEN Quick Launch")<0)return false;sceVideoOutAddFlipEvent(flipQueue,video,0);return true;}
bool Scene2D::allocateFrameBuffers(int n){frameBuffers=new char*[n];frameBufferCount=n;for(int i=0;i<n;i++)frameBuffers[i]=allocateDisplayMem(frameBufferSize);sceVideoOutSetBufferAttribute(&attr,0x80000000,1,0,width,height,width);return sceVideoOutRegisterBuffers(video,0,(void**)frameBuffers,n,&attr)==0;}
char*Scene2D::allocateDisplayMem(size_t n){char*p=(char*)videoMemSP;videoMemSP+=n;return p;}
bool Scene2D::allocateVideoMem(size_t n,int a){directMemAllocationSize=(n+a-1)/a*a;if(sceKernelAllocateDirectMemory(0,sceKernelGetDirectMemorySize(),directMemAllocationSize,a,3,&directMemOff)<0){directMemAllocationSize=0;return false;}if(sceKernelMapDirectMemory(&videoMem,directMemAllocationSize,0x33,0,directMemOff,a)<0){sceKernelReleaseDirectMemory(directMemOff,directMemAllocationSize);directMemOff=0;directMemAllocationSize=0;return false;}videoMemSP=(uintptr_t)videoMem;return true;}
void Scene2D::deallocateVideoMem(){sceKernelReleaseDirectMemory(directMemOff,directMemAllocationSize);videoMem=NULL;videoMemSP=0;directMemOff=0;directMemAllocationSize=0;delete[]frameBuffers;frameBuffers=NULL;}
void Scene2D::SubmitFlip(int id){sceVideoOutSubmitFlip(video,activeFrameBufferIdx,ORBIS_VIDEO_OUT_FLIP_VSYNC,id);}
void Scene2D::FrameWait(int id){OrbisKernelEvent ev;int count=0;for(;;){OrbisVideoOutFlipStatus st;if(sceVideoOutGetFlipStatus(video,&st)==0&&st.flipArg==id)break;if(sceKernelWaitEqueue(flipQueue,&ev,1,&count,0)!=0)break;}}
void Scene2D::FrameBufferSwap(){activeFrameBufferIdx=(activeFrameBufferIdx+1)%frameBufferCount;}
void Scene2D::FrameBufferClear(){FrameBufferFill({0,0,0});}
void Scene2D::FrameBufferFill(Color c){DrawRectangle(0,0,width,height,c);}
void Scene2D::DrawPixel(int x,int y,Color c){if(x<0||y<0||x>=width||y>=height)return;uint32_t v=0x80000000u|((uint32_t)c.r<<16)|((uint32_t)c.g<<8)|c.b;((uint32_t*)frameBuffers[activeFrameBufferIdx])[y*width+x]=v;}
void Scene2D::DrawRectangle(int x,int y,int w,int h,Color c){int x0=x<0?0:x,y0=y<0?0:y,x1=x+w>width?width:x+w,y1=y+h>height?height:y+h;uint32_t v=0x80000000u|((uint32_t)c.r<<16)|((uint32_t)c.g<<8)|c.b;for(int y0i=y0;y0i<y1;y0i++){uint32_t*row=(uint32_t*)frameBuffers[activeFrameBufferIdx]+y0i*width;for(int x0i=x0;x0i<x1;x0i++)row[x0i]=v;}}