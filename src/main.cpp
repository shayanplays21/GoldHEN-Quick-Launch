#include <algorithm>
#include <cctype>
#include <cerrno>
#include <cstdio>
#include <cstring>
#include <dirent.h>
#include <string>
#include <vector>
#include <sys/socket.h>
#include <sys/stat.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <sys/time.h>
#include <orbis/Pad.h>
#include <orbis/UserService.h>
#include "graphics.h"

static const int WIDTH=1920, HEIGHT=1080;
static const char *PAYLOAD_DIR="/data/GoldHEN-Quick-Launch";
static const unsigned long long MAX_PAYLOAD=64ull*1024ull*1024ull;
struct PayloadEntry { std::string name; std::string path; };
static std::vector<PayloadEntry> files;
static int selected=0, firstVisible=0, padHandle=-1;
static std::string status="GOLDHEN BINLOADER :9090";
static int frameId=0;

static Color color(uint8_t r,uint8_t g,uint8_t b){Color c={r,g,b};return c;}
static const uint8_t *glyph(char c){
 static const uint8_t blank[7]={0,0,0,0,0,0,0};
 static const uint8_t f[38][7]={
 {14,17,17,31,17,17,17},{30,17,17,30,17,17,30},{14,17,16,16,16,17,14},{30,17,17,17,17,17,30},
 {31,16,16,30,16,16,31},{31,16,16,30,16,16,16},{14,17,16,23,17,17,15},{17,17,17,31,17,17,17},
 {14,4,4,4,4,4,14},{7,2,2,2,18,18,12},{17,18,20,24,20,18,17},{16,16,16,16,16,16,31},
 {17,27,21,21,17,17,17},{17,25,21,19,17,17,17},{14,17,17,17,17,17,14},{30,17,17,30,16,16,16},
 {14,17,17,17,21,18,13},{30,17,17,30,20,18,17},{15,16,16,14,1,1,30},{31,4,4,4,4,4,4},
 {17,17,17,17,17,17,14},{17,17,17,17,17,10,4},{17,17,17,21,21,21,10},{17,17,10,4,10,17,17},
 {17,17,10,4,4,4,4},{31,1,2,4,8,16,31},{14,17,19,21,25,17,14},{4,12,4,4,4,4,14},
 {14,17,1,2,4,8,31},{30,1,1,14,1,1,30},{2,6,10,18,31,2,2},{31,16,16,30,1,1,30},
 {14,16,16,30,17,17,14},{31,1,2,4,8,8,8},{14,17,17,14,17,17,14},{14,17,17,15,1,1,14},
 {0,4,4,0,4,4,0},{0,0,0,31,0,0,0}};
 if(c>='A'&&c<='Z')return f[c-'A'];if(c>='0'&&c<='9')return f[26+c-'0'];if(c==':')return f[36];if(c=='-')return f[37];return blank;
}
static void drawText(Scene2D*s,int x,int y,const std::string&v,Color c,int scale=3){
 int origin=x;for(char a:v){char ch=(char)std::toupper((unsigned char)a);if(ch=='\n'){x=origin;y+=10*scale;continue;}const uint8_t*g=glyph(ch);
 for(int r=0;r<7;r++)for(int k=0;k<5;k++)if(g[r]&(1<<(4-k)))s->DrawRectangle(x+k*scale,y+r*scale,scale,scale,c);
 x+=6*scale;if(x>WIDTH-24)break;}
}
static void scanPayloadDir(const char *dir, bool builtIn){
 DIR*d=opendir(dir);if(!d)return;dirent*e;
 while((e=readdir(d))&&files.size()<128){std::string n=e->d_name;if(n=="."||n==".."||n.size()<4)continue;
 std::string ext=n.substr(n.size()-4);for(char&c:ext)c=(char)std::tolower((unsigned char)c);if(ext!=".bin")continue;
 std::string path=std::string(dir)+"/"+n;struct stat st;if(stat(path.c_str(),&st)||!S_ISREG(st.st_mode)||st.st_size<=0)continue;
 bool duplicate=false;for(const auto&p:files)if(p.name==n){duplicate=true;break;}if(!duplicate)files.push_back({n,path});}
 closedir(d);
}
static void refreshFiles(){
 files.clear();mkdir(PAYLOAD_DIR,0777);
 scanPayloadDir("/app0/payloads",true);
 scanPayloadDir(PAYLOAD_DIR,false);
 std::sort(files.begin(),files.end(),[](const PayloadEntry&a,const PayloadEntry&b){return a.name<b.name;});
 if(selected>=(int)files.size())selected=files.empty()?0:(int)files.size()-1;
 if(selected<firstVisible)firstVisible=selected;if(selected>=firstVisible+10)firstVisible=selected-9;
 status=files.empty()?"NO PAYLOADS FOUND":std::to_string(files.size())+" PAYLOADS - BUILT-IN + CUSTOM";
}
static bool sendAll(int fd,const char*p,size_t n){while(n){ssize_t sent=send(fd,p,n,0);if(sent<0){if(errno==EINTR)continue;return false;}if(sent==0)return false;p+=sent;n-=(size_t)sent;}return true;}
static void sendSelected(){
 if(files.empty()){status="NO PAYLOAD SELECTED";return;}
 std::string path=files[selected].path;struct stat st;
 if(stat(path.c_str(),&st)||!S_ISREG(st.st_mode)||st.st_size<=0){status="FILE MISSING OR EMPTY - REFRESH";return;}
 if((unsigned long long)st.st_size>MAX_PAYLOAD){status="FILE TOO LARGE - 64 MB LIMIT";return;}
 FILE*f=fopen(path.c_str(),"rb");if(!f){status="CANNOT READ PAYLOAD";return;}
 unsigned char first=0;if(fread(&first,1,1,f)!=1||fseek(f,0,SEEK_SET)!=0){fclose(f);status="INVALID FILE";return;}
 if(first!=0xE9){fclose(f);status="NOT A RAW PS4 PAYLOAD (EXPECTED E9 ENTRY)";return;}
 int fd=socket(AF_INET,SOCK_STREAM,0);if(fd<0){fclose(f);status="SOCKET CREATION FAILED";return;}
 struct timeval timeout={10,0};setsockopt(fd,SOL_SOCKET,SO_SNDTIMEO,&timeout,sizeof(timeout));
 sockaddr_in target;memset(&target,0,sizeof(target));target.sin_family=AF_INET;target.sin_port=htons(9090);target.sin_addr.s_addr=htonl(INADDR_LOOPBACK);
 if(connect(fd,(sockaddr*)&target,sizeof(target))<0){close(fd);fclose(f);status="GOLDHEN BINLOADER OFFLINE - ENABLE PORT 9090";return;}
 char buffer[32768];unsigned long long total=0;bool ok=true;
 for(;;){size_t n=fread(buffer,1,sizeof(buffer),f);if(n&&!sendAll(fd,buffer,n)){ok=false;break;}total+=n;if(n<sizeof(buffer)){if(ferror(f))ok=false;break;}}
 shutdown(fd,SHUT_WR);close(fd);fclose(f);
 status=(ok&&total==(unsigned long long)st.st_size)?"TRANSFER SENT: "+files[selected].name:"TRANSFER FAILED - RESTART BINLOADER BEFORE RETRY";
}
static void render(Scene2D*s){
 s->FrameBufferFill(color(0,0,0));
 drawText(s,110,74,"GOLDHEN PAYLOADS",color(245,245,245),5);
 drawText(s,112,126,"PS4 FIRMWARE 9.00",color(125,125,125),2);
 s->DrawRectangle(110,170,1700,2,color(65,65,65));
 if(files.empty()){
  drawText(s,130,250,"NO PAYLOADS FOUND",color(230,230,230),3);
  drawText(s,130,310,"BUILT-IN PAYLOADS WILL APPEAR HERE",color(130,130,130),2);
 }else{
  int end=std::min((int)files.size(),firstVisible+10);
  for(int i=firstVisible;i<end;i++){
   int y=220+(i-firstVisible)*62;
   if(i==selected){s->DrawRectangle(110,y-10,7,42,color(80,210,110));drawText(s,140,y,files[i].name,color(100,230,130),3);}
   else drawText(s,140,y,files[i].name,color(225,225,225),3);
  }
 }
 s->DrawRectangle(110,910,1700,2,color(65,65,65));
 drawText(s,112,946,"UP / DOWN  SELECT     X  LOAD     O  REFRESH     OPTIONS  EXIT",color(185,185,185),2);
 drawText(s,112,1000,status,color(130,130,130),2);
}
int main(){
 setvbuf(stdout,NULL,_IONBF,0);int ur=sceUserServiceInitialize(NULL);bool initialized=(ur==0);
 if(ur!=0&&(uint32_t)ur!=0x80960003u)return ur;
 int user=0;if(sceUserServiceGetInitialUser(&user)<0)return -1;
 if(scePadInit()<0)return -2;padHandle=scePadOpen(user,ORBIS_PAD_PORT_TYPE_STANDARD,0,NULL);if(padHandle<0)return -3;
 Scene2D scene(WIDTH,HEIGHT,4);if(!scene.Init(0xC000000,2))return -4;scene.FrameBufferClear();refreshFiles();uint32_t previous=0;
 for(;;){OrbisPadData data;memset(&data,0,sizeof(data));if(scePadReadState(padHandle,&data)==0){uint32_t now=data.buttons,pressed=now&~previous;
 if(pressed&ORBIS_PAD_BUTTON_UP){if(selected>0)selected--;if(selected<firstVisible)firstVisible=selected;}
 if(pressed&ORBIS_PAD_BUTTON_DOWN){if(selected+1<(int)files.size())selected++;if(selected>=firstVisible+10)firstVisible=selected-9;}
 if(pressed&ORBIS_PAD_BUTTON_CIRCLE)refreshFiles();if(pressed&ORBIS_PAD_BUTTON_CROSS)sendSelected();if(pressed&ORBIS_PAD_BUTTON_OPTIONS)break;previous=now;}
 render(&scene);scene.SubmitFlip(frameId);scene.FrameWait(frameId);scene.FrameBufferSwap();frameId++;}
 scePadClose(padHandle);if(initialized)sceUserServiceTerminate();return 0;
}