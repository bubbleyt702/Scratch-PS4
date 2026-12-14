#include <SDL2/SDL.h>
#include <orbis/Pad.h>
#include <orbis/UserService.h>
#include <cstdio>
#include <cstring>
#include <cstdint>
#include <cstdlib>
#include <sys/resource.h>
#include "project_store.h"

#ifndef APP_VERSION
#define APP_VERSION "DEV"
#endif

static const int W=1280, H=720;
static const int WINDOW_W=1920, WINDOW_H=1080;
static void logLine(const char* s){FILE* f=fopen("/data/Scratch-PS4.log","a");if(f){fprintf(f,"%s\n",s);fclose(f);}}
static SDL_Color C(int r,int g,int b){return SDL_Color{(Uint8)r,(Uint8)g,(Uint8)b,255};}
static void rect(SDL_Renderer*r,int x,int y,int w,int h,SDL_Color c,bool outline=false){
 if(w<=0||h<=0)return;
 SDL_SetRenderDrawColor(r,c.r,c.g,c.b,c.a);
 if(!outline){SDL_Rect q{x,y,w,h};SDL_RenderFillRect(r,&q);return;}
 const int t=(w<2||h<2)?1:2;
 SDL_Rect top{x,y,w,t},bottom{x,y+h-t,w,t},left{x,y+t,t,h-2*t},right{x+w-t,y+t,t,h-2*t};
 SDL_RenderFillRect(r,&top);SDL_RenderFillRect(r,&bottom);
 if(left.h>0)SDL_RenderFillRect(r,&left);
 if(right.h>0)SDL_RenderFillRect(r,&right);
}
static void resetFrameDrawState(SDL_Renderer*r){SDL_RenderSetClipRect(r,nullptr);SDL_SetRenderDrawBlendMode(r,SDL_BLENDMODE_NONE);}
static void roundRect(SDL_Renderer*r,int x,int y,int w,int h,int radius,SDL_Color c){
 if(w<=0||h<=0)return;
 if(radius<1){rect(r,x,y,w,h,c);return;}
 if(radius>w/2)radius=w/2;if(radius>h/2)radius=h/2;
 rect(r,x+radius,y,w-2*radius,h,c);
 for(int yy=0;yy<radius;yy++){int dy=radius-yy-1,inset=radius;while(inset>0&&inset*inset+dy*dy>radius*radius)inset--;rect(r,x+inset,y+yy,w-2*inset,1,c);rect(r,x+inset,y+h-1-yy,w-2*inset,1,c);}
}
static void roundOutline(SDL_Renderer*r,int x,int y,int w,int h,int radius,SDL_Color c){(void)radius;rect(r,x,y,w,h,c,true);}
static const unsigned char* glyph(char ch){
 static const unsigned char f[36][7]={
 {14,17,19,21,25,17,14},{4,12,4,4,4,4,14},{14,17,1,2,4,8,31},{30,1,1,14,1,1,30},{2,6,10,18,31,2,2},
 {31,16,16,30,1,1,30},{6,8,16,30,17,17,14},{31,1,2,4,8,8,8},{14,17,17,14,17,17,14},{14,17,17,15,1,2,12},
 {14,17,17,31,17,17,17},{30,17,17,30,17,17,30},{14,17,16,16,16,17,14},{30,17,17,17,17,17,30},{31,16,16,30,16,16,31},
 {31,16,16,30,16,16,16},{14,17,16,23,17,17,15},{17,17,17,31,17,17,17},{14,4,4,4,4,4,14},{7,2,2,2,18,18,12},
 {17,18,20,24,20,18,17},{16,16,16,16,16,16,31},{17,27,21,21,17,17,17},{17,25,21,19,17,17,17},{14,17,17,17,17,17,14},
 {30,17,17,30,16,16,16},{14,17,17,17,21,18,13},{30,17,17,30,20,18,17},{15,16,16,14,1,1,30},{31,4,4,4,4,4,4},
 {17,17,17,17,17,17,14},{17,17,17,17,10,10,4},{17,17,17,21,21,21,10},{17,17,10,4,10,17,17},{17,17,10,4,4,4,4},{31,1,2,4,8,16,31}
 };
 if(ch>='0'&&ch<='9')return f[ch-'0'];
 if(ch>='A'&&ch<='Z')return f[10+ch-'A'];
 static const unsigned char blank[7]={0,0,0,0,0,0,0};
 static const unsigned char dash[7]={0,0,0,31,0,0,0},dot[7]={0,0,0,0,0,12,12},colon[7]={0,12,12,0,12,12,0},slash[7]={1,2,2,4,8,8,16},plus[7]={0,4,4,31,4,4,0};
 switch(ch){case '-':return dash;case '.':return dot;case ':':return colon;case '/':return slash;case '+':return plus;default:return blank;}
}
static SDL_Texture* fontAtlas=nullptr;
static bool initFontAtlas(SDL_Renderer*r){
 if(fontAtlas)return true;
 const int first=32,last=126,count=last-first+1,cellW=6,cellH=7;
 SDL_Surface* surface=SDL_CreateRGBSurfaceWithFormat(0,count*cellW,cellH,32,SDL_PIXELFORMAT_ARGB8888);
 if(!surface)return false;
 if(SDL_LockSurface(surface)!=0){SDL_FreeSurface(surface);return false;}
 for(int ch=first;ch<=last;ch++){
  char normalized=(char)ch;if(normalized>='a'&&normalized<='z')normalized-=32;
  const unsigned char*g=glyph(normalized);
  for(int yy=0;yy<cellH;yy++){
   Uint32* row=(Uint32*)((Uint8*)surface->pixels+yy*surface->pitch);
   for(int xx=0;xx<cellW;xx++){
    const bool on=xx<5&&(g[yy]&(1<<(4-xx)));
    row[(ch-first)*cellW+xx]=on?0xFFFFFFFFu:0x00000000u;
   }
  }
 }
 SDL_UnlockSurface(surface);
 fontAtlas=SDL_CreateTextureFromSurface(r,surface);
 SDL_FreeSurface(surface);
 if(!fontAtlas)return false;
 SDL_SetTextureBlendMode(fontAtlas,SDL_BLENDMODE_BLEND);
 return true;
}
static void text(SDL_Renderer*r,const char*s,int x,int y,int scale,SDL_Color c){
 const int glyphScale=scale<2?2:scale;
 if(fontAtlas){
  SDL_SetTextureColorMod(fontAtlas,c.r,c.g,c.b);SDL_SetTextureAlphaMod(fontAtlas,255);
  for(;*s;s++,x+=6*glyphScale){unsigned char ch=(unsigned char)*s;if(ch>='a'&&ch<='z')ch=(unsigned char)(ch-32);if(ch<32||ch>126)ch='?';SDL_Rect src{((int)ch-32)*6,0,5,7},dst{x,y,5*glyphScale,7*glyphScale};SDL_RenderCopy(r,fontAtlas,&src,&dst);}
  return;
 }
 for(;*s;s++,x+=6*glyphScale){char ch=*s;if(ch>='a'&&ch<='z')ch-=32;const unsigned char*g=glyph(ch);for(int yy=0;yy<7;yy++)for(int xx=0;xx<5;xx++)if(g[yy]&(1<<(4-xx)))rect(r,x+xx*glyphScale,y+yy*glyphScale,glyphScale,glyphScale,c);}
}
static int displayedFps=0;
static uint64_t fpsWindowStart=0;
static unsigned int fpsFrameCount=0;
static uint64_t lastFrameCounter=0;
static double frameMsTotal=0.0,frameMsMax=0.0;
static struct rusage lastProcessUsage{};
static bool haveProcessUsage=false;
static double usageCpuMs(const struct rusage& usage){
 return ((double)usage.ru_utime.tv_sec*1000.0+(double)usage.ru_utime.tv_usec/1000.0)+
        ((double)usage.ru_stime.tv_sec*1000.0+(double)usage.ru_stime.tv_usec/1000.0);
}
static void drawFps(SDL_Renderer*r,int x,int y){
 const uint64_t now=SDL_GetPerformanceCounter();
 const uint64_t frequency=SDL_GetPerformanceFrequency();
 if(!fpsWindowStart)fpsWindowStart=now;
 if(lastFrameCounter&&frequency){
  const double frameMs=(double)(now-lastFrameCounter)*1000.0/(double)frequency;
  frameMsTotal+=frameMs;
  if(frameMs>frameMsMax)frameMsMax=frameMs;
 }
 lastFrameCounter=now;
 fpsFrameCount++;
 const uint64_t elapsed=now-fpsWindowStart;
 if(elapsed>=frequency&&frequency){
  displayedFps=(int)((uint64_t)fpsFrameCount*frequency/elapsed);
  const double avgFrameMs=fpsFrameCount>1?frameMsTotal/(double)(fpsFrameCount-1):0.0;
  struct rusage currentUsage{};
  double cpuPercent=-1.0;
  long peakRssKb=-1;
  if(getrusage(RUSAGE_SELF,&currentUsage)==0){
   peakRssKb=(long)currentUsage.ru_maxrss;
   if(haveProcessUsage){
    const double wallMs=(double)elapsed*1000.0/(double)frequency;
    const double cpuMs=usageCpuMs(currentUsage)-usageCpuMs(lastProcessUsage);
    if(wallMs>0.0)cpuPercent=(cpuMs/wallMs)*100.0;
   }
   lastProcessUsage=currentUsage;
   haveProcessUsage=true;
  }
  char metrics[192];
  if(cpuPercent>=0.0)
   snprintf(metrics,sizeof(metrics),"PERF FPS=%d FRAME_AVG_MS=%.2f FRAME_MAX_MS=%.2f CPU_PCT=%.1f RSS_PEAK_KB=%ld",displayedFps,avgFrameMs,frameMsMax,cpuPercent,peakRssKb);
  else
   snprintf(metrics,sizeof(metrics),"PERF FPS=%d FRAME_AVG_MS=%.2f FRAME_MAX_MS=%.2f CPU_PCT=NA RSS_PEAK_KB=%ld",displayedFps,avgFrameMs,frameMsMax,peakRssKb);
  logLine(metrics);
  fpsFrameCount=0;fpsWindowStart=now;frameMsTotal=0.0;frameMsMax=0.0;
 }
 char value[24];snprintf(value,sizeof(value),"FPS %d",displayedFps);
 rect(r,x-8,y-5,82,24,C(34,42,55));
 text(r,value,x,y,1,C(120,235,155));
}
static void paceFrame(uint64_t frameStart,bool vsync){
 if(vsync)return;
 const uint64_t frequency=SDL_GetPerformanceFrequency();
 const uint64_t target=(frequency+30ULL)/60ULL;
 while(SDL_GetPerformanceCounter()-frameStart<target)SDL_Delay(1);
}
static void label(SDL_Renderer*r,const char*s,int x,int y,int scale,SDL_Color c){text(r,s,x,y,scale,c);}
static const char* categories[]={"MOTION","LOOKS","SOUND","EVENTS","CONTROL","SENSING","OPERATORS","VARIABLES"};
static const SDL_Color categoryColors[]={{76,151,255,255},{153,102,255,255},{207,74,217,255},{255,191,38,255},{255,171,25,255},{76,192,219,255},{89,192,89,255},{255,140,26,255}};
static const char* blocks[8][6]={
 {"MOVE 10 STEPS","TURN RIGHT 15","TURN LEFT 15","GO TO RANDOM","CHANGE X BY 10","CHANGE Y BY 10"},
 {"SAY HELLO","THINK HELLO","SWITCH COSTUME","NEXT COSTUME","CHANGE SIZE","SHOW"},
 {"PLAY SOUND","START SOUND","STOP ALL SOUNDS","CHANGE VOLUME","SET VOLUME","REST"},
 {"WHEN FLAG CLICKED","WHEN KEY PRESSED","WHEN SPRITE CLICKED","BROADCAST","BROADCAST WAIT","WHEN I RECEIVE"},
 {"WAIT 1 SECONDS","REPEAT 10","FOREVER","IF THEN","IF ELSE","STOP ALL"},
 {"TOUCHING MOUSE","KEY PRESSED","MOUSE X","MOUSE Y","ASK AND WAIT","ANSWER"},
 {"ADD","SUBTRACT","MULTIPLY","DIVIDE","PICK RANDOM","JOIN TEXT"},
 {"SET VARIABLE","CHANGE VARIABLE","SHOW VARIABLE","HIDE VARIABLE","ADD TO LIST","DELETE FROM LIST"}
};
static void drawBlock(SDL_Renderer*r,int x,int y,int w,const char*s,SDL_Color c,bool selected){
 // Scratch-style puzzle block with a softer silhouette and restrained depth.
 roundRect(r,x+2,y+3,w,42,7,C(205,211,221));
 roundRect(r,x,y,w,42,7,c);
 roundRect(r,x+18,y-4,34,9,4,c);
 roundRect(r,x+18,y+37,34,9,4,c);
 rect(r,x+18,y+37,34,5,C(250,251,253));
 rect(r,x+18,y+37,34,3,c);
 if(selected)roundOutline(r,x-3,y-3,w+6,48,9,C(255,255,255));
 label(r,s,x+14,y+17,2,C(255,255,255));
}
static void drawCat(SDL_Renderer*r,int x,int y,int selected,int i){
 SDL_Color c=categoryColors[i];
 roundRect(r,x,y,116,46,7,selected?C(232,242,255):C(255,255,255));
 roundRect(r,x+9,y+9,28,28,14,c);
 // Compact category marker; text remains the familiar Scratch category name.
 label(r,categories[i],x+44,y+19,1,selected?C(48,105,190):C(65,73,86));
 if(selected)roundRect(r,x,y,4,46,2,c);
}

using EditorBlock = ScratchEditorBlock;
static const int MAX_EDITOR_BLOCKS=256;
static EditorBlock editorBlocks[MAX_EDITOR_BLOCKS];
static int editorBlockCount=0, selectedEditorBlock=0;
static bool scriptRunning=false, spriteVisible=true;
static int scriptCursor=0, stageSpriteX=0, stageSpriteY=0, spriteSize=100;
static uint32_t nextScriptStep=0;
// Current editor scripts are linear; sequence loops repeat the remaining
// sequence until the block-tree editor supports nested C-shaped regions.
static bool sequenceLoopActive=false, sequenceLoopForever=false;
static int sequenceLoopStart=0, sequenceLoopRemaining=0;
static char speechText[96]="";
// Bounded, allocation-free runtime storage for the default Scratch data objects.
static double runtimeVariable=0.0;
static bool runtimeVariableVisible=true;
static double runtimeList[64]{};
static int runtimeListCount=0;
static bool runtimeListVisible=true;
static bool editorDirty=false;
static uint32_t lastAutosaveTick=0;
static int editorTab=0; // 0=Code, 1=Costumes, 2=Sounds
static int palettePanelWidth=250;
static int stagePanelWidth=378;

static EditorBlock undoHistory[16][MAX_EDITOR_BLOCKS], redoHistory[16][MAX_EDITOR_BLOCKS];
static int undoCounts[16], redoCounts[16], undoSize=0, redoSize=0;
static const char* blockOpcodes[8][6]={
 {"motion_movesteps","motion_turnright","motion_turnleft","motion_goto","motion_changexby","motion_changeyby"},
 {"looks_say","looks_think","looks_switchcostumeto","looks_nextcostume","looks_changesizeby","looks_show"},
 {"sound_play","sound_playuntildone","sound_stopallsounds","sound_changevolumeby","sound_setvolumeto","sound_restforbeats"},
 {"event_whenflagclicked","event_whenkeypressed","event_whenthisspriteclicked","event_broadcast","event_broadcastandwait","event_whenbroadcastreceived"},
 {"control_wait","control_repeat","control_forever","control_if","control_if_else","control_stop"},
 {"sensing_touchingobject","sensing_keypressed","sensing_mousex","sensing_mousey","sensing_askandwait","sensing_answer"},
 {"operator_add","operator_subtract","operator_multiply","operator_divide","operator_random","operator_join"},
 {"data_setvariableto","data_changevariableby","data_showvariable","data_hidevariable","data_addtolist","data_deleteoflist"}
};
static const char* blockInputs[8][6]={
 {R"JSON("STEPS":[1,[4,"10"]])JSON",R"JSON("DEGREES":[1,[4,"15"]])JSON",R"JSON("DEGREES":[1,[4,"15"]])JSON","",R"JSON("DX":[1,[4,"10"]])JSON",R"JSON("DY":[1,[4,"10"]])JSON"},
 {R"JSON("MESSAGE":[1,[10,"Hello!"]])JSON",R"JSON("MESSAGE":[1,[10,"Hmm..."]])JSON","","",R"JSON("CHANGE":[1,[4,"10"]])JSON",""},
 {"","","",R"JSON("VOLUME":[1,[4,"-10"]])JSON",R"JSON("VOLUME":[1,[4,"100"]])JSON",R"JSON("DURATION":[1,[4,"1"]])JSON"},
 {"","","","","",""},
 {R"JSON("DURATION":[1,[4,"1"]])JSON",R"JSON("TIMES":[1,[4,"10"]])JSON","","","",""},
 {R"JSON("TOUCHINGOBJECTMENU":[1,[10,"_mouse_"]])JSON",R"JSON("KEY_OPTION":[1,[10,"space"]])JSON","","",R"JSON("QUESTION":[1,[10,"What's your name?"]])JSON",""},
 {R"JSON("NUM1":[1,[4,"1"]],"NUM2":[1,[4,"2"]])JSON",R"JSON("NUM1":[1,[4,"2"]],"NUM2":[1,[4,"1"]])JSON",R"JSON("NUM1":[1,[4,"2"]],"NUM2":[1,[4,"3"]])JSON",R"JSON("NUM1":[1,[4,"6"]],"NUM2":[1,[4,"2"]])JSON",R"JSON("FROM":[1,[4,"1"]],"TO":[1,[4,"10"]])JSON",R"JSON("STRING1":[1,[10,"Hello "]],"STRING2":[1,[10,"world"]])JSON"},
 {R"JSON("VALUE":[1,[10,"0"]])JSON",R"JSON("VALUE":[1,[10,"1"]])JSON","","","",""}
};
static void saveUndo(){
 if(undoSize==16){for(int i=1;i<16;i++){memcpy(undoHistory[i-1],undoHistory[i],sizeof(editorBlocks));undoCounts[i-1]=undoCounts[i];}undoSize=15;}
 memcpy(undoHistory[undoSize],editorBlocks,sizeof(editorBlocks));undoCounts[undoSize]=editorBlockCount;undoSize++;redoSize=0;
}
static void rebuildBlockLinks(){for(int i=0;i<editorBlockCount;i++){editorBlocks[i].parent=i?i-1:-1;editorBlocks[i].next=i+1<editorBlockCount?i+1:-1;editorBlocks[i].x=40;editorBlocks[i].y=45+i*58;}}
static void loadEditorBlocks(int projectIndex){
 int loaded=scratchProjectLoadEditorBlocks(projectIndex,editorBlocks,MAX_EDITOR_BLOCKS);
 editorBlockCount=loaded<0?0:loaded;
 editorDirty=false;
 selectedEditorBlock=editorBlockCount?0:-1;
 rebuildBlockLinks();
 undoSize=redoSize=0;
}
static void addEditorBlock(int category,int index){
 if(editorBlockCount>=MAX_EDITOR_BLOCKS||category<0||category>7||index<0||index>5)return;
 saveUndo();
 int insertAt=(selectedEditorBlock>=0&&selectedEditorBlock<editorBlockCount)?selectedEditorBlock+1:editorBlockCount;
 for(int i=editorBlockCount;i>insertAt;i--)editorBlocks[i]=editorBlocks[i-1];
 EditorBlock &b=editorBlocks[insertAt];memset(&b,0,sizeof(b));
 snprintf(b.opcode,sizeof(b.opcode),"%s",blockOpcodes[category][index]);
 snprintf(b.title,sizeof(b.title),"%s",blocks[category][index]);
 snprintf(b.inputs,sizeof(b.inputs),"%s",blockInputs[category][index]);b.category=category;
 editorBlockCount++;selectedEditorBlock=insertAt;editorDirty=true;rebuildBlockLinks();
}
static void moveEditorBlockDown(){
 if(selectedEditorBlock<0||selectedEditorBlock>=editorBlockCount-1)return;
 saveUndo();EditorBlock tmp=editorBlocks[selectedEditorBlock];editorBlocks[selectedEditorBlock]=editorBlocks[selectedEditorBlock+1];editorBlocks[selectedEditorBlock+1]=tmp;selectedEditorBlock++;editorDirty=true;rebuildBlockLinks();
}
static void duplicateEditorBlock(){if(editorBlockCount>=MAX_EDITOR_BLOCKS||editorBlockCount==0)return;saveUndo();int src=selectedEditorBlock;if(src<0||src>=editorBlockCount)src=editorBlockCount-1;editorBlocks[editorBlockCount]=editorBlocks[src];editorBlockCount++;selectedEditorBlock=editorBlockCount-1;editorDirty=true;rebuildBlockLinks();}
static void deleteEditorBlock(){if(editorBlockCount==0)return;saveUndo();if(selectedEditorBlock<0||selectedEditorBlock>=editorBlockCount)selectedEditorBlock=editorBlockCount-1;for(int i=selectedEditorBlock;i<editorBlockCount-1;i++)editorBlocks[i]=editorBlocks[i+1];editorBlockCount--;if(selectedEditorBlock>=editorBlockCount)selectedEditorBlock=editorBlockCount-1;editorDirty=true;rebuildBlockLinks();}
static void undoEditor(){if(!undoSize)return;if(redoSize<16){memcpy(redoHistory[redoSize],editorBlocks,sizeof(editorBlocks));redoCounts[redoSize++]=editorBlockCount;}undoSize--;memcpy(editorBlocks,undoHistory[undoSize],sizeof(editorBlocks));editorBlockCount=undoCounts[undoSize];if(selectedEditorBlock>=editorBlockCount)selectedEditorBlock=editorBlockCount-1;editorDirty=true;rebuildBlockLinks();}
static void redoEditor(){if(!redoSize)return;if(undoSize<16){memcpy(undoHistory[undoSize],editorBlocks,sizeof(editorBlocks));undoCounts[undoSize++]=editorBlockCount;}redoSize--;memcpy(editorBlocks,redoHistory[redoSize],sizeof(editorBlocks));editorBlockCount=redoCounts[redoSize];if(selectedEditorBlock>=editorBlockCount)selectedEditorBlock=editorBlockCount-1;editorDirty=true;rebuildBlockLinks();}
static bool saveEditorBlocks(int projectIndex){
 char json[131072];size_t used=0;json[0]=0;
 for(int i=0;i<editorBlockCount;i++){
  char id[16],nextRef[16],parentRef[16];snprintf(id,sizeof(id),"b%03d",i+1);
  if(i+1<editorBlockCount)snprintf(nextRef,sizeof(nextRef),"\"b%03d\"",i+2);else strcpy(nextRef,"null");
  if(i>0)snprintf(parentRef,sizeof(parentRef),"\"b%03d\"",i);else strcpy(parentRef,"null");
  int n=snprintf(json+used,sizeof(json)-used,"%s\"%s\":{\"opcode\":\"%s\",\"next\":%s,\"parent\":%s,\"inputs\":{%s},\"fields\":{},\"shadow\":false,\"topLevel\":%s,\"x\":%d,\"y\":%d}",
   i?",":"",id,editorBlocks[i].opcode,nextRef,parentRef,editorBlocks[i].inputs,i?"false":"true",editorBlocks[i].x,editorBlocks[i].y);
  if(n<0||(size_t)n>=sizeof(json)-used)return false;used+=(size_t)n;
 }
 if(!scratchProjectSaveBlocks(projectIndex,json))return false;
 if(!scratchProjectSaveEditorBlocks(projectIndex,editorBlocks,editorBlockCount))return false;
 editorDirty=false;lastAutosaveTick=SDL_GetTicks();return true;
}
static void drawWorkspaceBlock(SDL_Renderer*r,int x,int y,int w,const char*title,SDL_Color color,bool selected){
 // Scratch script blocks use the same rounded visual language as the palette.
 roundRect(r,x+3,y+3,w,46,7,C(205,211,221));
 roundRect(r,x,y,w,44,7,color);
 roundRect(r,x+20,y-5,38,10,5,color);
 roundRect(r,x+20,y+39,38,10,5,color);
 rect(r,x+20,y+39,38,5,C(255,255,255));
 rect(r,x+20,y+39,38,3,color);
 if(selected)roundOutline(r,x-3,y-3,w+6,50,9,C(76,151,255));
 label(r,title,x+16,y+15,2,C(255,255,255));
}

static const char* blockInputValue(const EditorBlock& b,const char* key){
 const char* p=strstr(b.inputs,key);if(!p)return nullptr;
 p=strchr(p,':');if(!p)return nullptr;
 p=strchr(p,'[');if(!p)return nullptr;
 p=strchr(p,'[');if(!p)return nullptr;
 p=strchr(p,',');if(!p)return nullptr;
 p++;while(*p==' '||*p=='\t')p++;
 return p;
}
static double blockNumber(const EditorBlock& b,const char* key,double fallback){
 const char* p=blockInputValue(b,key);if(!p)return fallback;
 if(*p=='"')p++;
 char* end=nullptr;double v=strtod(p,&end);
 return end==p?fallback:v;
}
static void blockString(const EditorBlock& b,const char* key,char* out,size_t capacity,const char* fallback){
 if(!capacity)return;
 const char* p=blockInputValue(b,key);
 if(!p){snprintf(out,capacity,"%s",fallback);return;}
 while(*p==' '||*p=='\t')p++;
 if(*p=='"')p++;
 size_t n=0;
 while(p[n]&&p[n]!='"'&&n+1<capacity){
  if(p[n]=='\\'&&p[n+1]){n++;out[n-1]=p[n];n++;continue;}
  out[n]=p[n];n++;
 }
 out[n]=0;
}
static void runScript(){
 scriptRunning=true;scriptCursor=0;stageSpriteX=0;stageSpriteY=0;spriteVisible=true;spriteSize=100;speechText[0]=0;
 sequenceLoopActive=false;sequenceLoopForever=false;sequenceLoopStart=0;sequenceLoopRemaining=0;
 runtimeVariable=0.0;runtimeListCount=0;runtimeVariableVisible=true;runtimeListVisible=true;
 nextScriptStep=SDL_GetTicks();logLine("SCRIPT_STARTED_GREEN_FLAG");
}
static void stopScript(){scriptRunning=false;sequenceLoopActive=false;logLine("SCRIPT_STOPPED");}
static bool advanceSequence(){
 if(scriptCursor<editorBlockCount)return true;
 if(sequenceLoopActive&&sequenceLoopStart<editorBlockCount&&(sequenceLoopForever||sequenceLoopRemaining>0)){
  if(!sequenceLoopForever)sequenceLoopRemaining--;
  scriptCursor=sequenceLoopStart;return true;
 }
 stopScript();return false;
}
static void executeNextBlock(){
 if(!scriptRunning||!advanceSequence())return;
 const EditorBlock& b=editorBlocks[scriptCursor++];
 const char* op=b.opcode;
 // Green-flag and other event hats are entry markers in this single-script
 // runtime. They do not consume a frame or prevent following blocks running.
 if(strncmp(op,"event_when",10)==0||strcmp(op,"event_broadcast")==0||strcmp(op,"event_broadcastandwait")==0){}
 else if(strcmp(op,"motion_movesteps")==0)stageSpriteX+=(int)blockNumber(b,"STEPS",10);
 else if(strcmp(op,"motion_changexby")==0)stageSpriteX+=(int)blockNumber(b,"DX",10);
 else if(strcmp(op,"motion_changeyby")==0)stageSpriteY+=(int)blockNumber(b,"DY",10);
 else if(strcmp(op,"motion_turnright")==0||strcmp(op,"motion_turnleft")==0){}
 else if(strcmp(op,"motion_goto")==0){stageSpriteX=0;stageSpriteY=0;}
 else if(strcmp(op,"looks_say")==0||strcmp(op,"looks_think")==0)blockString(b,"MESSAGE",speechText,sizeof(speechText),"");
 else if(strcmp(op,"looks_show")==0)spriteVisible=true;
 else if(strcmp(op,"looks_hide")==0)spriteVisible=false;
 else if(strcmp(op,"looks_nextcostume")==0){}
 else if(strcmp(op,"looks_changesizeby")==0){spriteSize+=(int)blockNumber(b,"CHANGE",10);if(spriteSize<10)spriteSize=10;if(spriteSize>200)spriteSize=200;}
 else if(strcmp(op,"control_wait")==0){
  double ms=blockNumber(b,"DURATION",1)*1000.0;if(ms<0)ms=0;if(ms>10000)ms=10000;
  nextScriptStep=SDL_GetTicks()+(uint32_t)ms;return;
 }else if(strcmp(op,"control_repeat")==0){
  int times=(int)blockNumber(b,"TIMES",10);if(times<0)times=0;if(times>1000)times=1000;
  sequenceLoopActive=times>1;sequenceLoopForever=false;sequenceLoopStart=scriptCursor;sequenceLoopRemaining=times>0?times-1:0;
 }else if(strcmp(op,"control_forever")==0){
  sequenceLoopActive=true;sequenceLoopForever=true;sequenceLoopStart=scriptCursor;sequenceLoopRemaining=0;
 }else if(strcmp(op,"control_stop")==0){stopScript();return;}
 else if(strcmp(op,"data_setvariableto")==0)runtimeVariable=blockNumber(b,"VALUE",0.0);
 else if(strcmp(op,"data_changevariableby")==0)runtimeVariable+=blockNumber(b,"VALUE",1.0);
 else if(strcmp(op,"data_showvariable")==0)runtimeVariableVisible=true;
 else if(strcmp(op,"data_hidevariable")==0)runtimeVariableVisible=false;
 else if(strcmp(op,"data_addtolist")==0){if(runtimeListCount<64)runtimeList[runtimeListCount++]=blockNumber(b,"ITEM",1.0);}
 else if(strcmp(op,"data_deleteoflist")==0){
  int index=(int)blockNumber(b,"INDEX",1.0)-1;
  if(index>=0&&index<runtimeListCount){for(int i=index;i<runtimeListCount-1;i++)runtimeList[i]=runtimeList[i+1];runtimeListCount--;}
 }else if(strcmp(op,"operator_add")==0)runtimeVariable=blockNumber(b,"NUM1",1)+blockNumber(b,"NUM2",2);
 else if(strcmp(op,"operator_subtract")==0)runtimeVariable=blockNumber(b,"NUM1",2)-blockNumber(b,"NUM2",1);
 else if(strcmp(op,"operator_multiply")==0)runtimeVariable=blockNumber(b,"NUM1",2)*blockNumber(b,"NUM2",3);
 else if(strcmp(op,"operator_divide")==0){double divisor=blockNumber(b,"NUM2",2);if(divisor!=0)runtimeVariable=blockNumber(b,"NUM1",6)/divisor;}
 else if(strcmp(op,"operator_random")==0){
  int lo=(int)blockNumber(b,"FROM",1),hi=(int)blockNumber(b,"TO",10);if(lo>hi){int t=lo;lo=hi;hi=t;}if(hi-lo>100000)hi=lo+100000;
  runtimeVariable=lo+(rand()%(hi-lo+1));
 }else if(strcmp(op,"operator_join")==0){
  char left[48],right[48];blockString(b,"STRING1",left,sizeof(left),"Hello ");blockString(b,"STRING2",right,sizeof(right),"world");
  snprintf(speechText,sizeof(speechText),"%s%s",left,right);
 }
 if(!advanceSequence())return;
 nextScriptStep=SDL_GetTicks()+120;
}
static void drawCatSprite(SDL_Renderer*r,int cx,int cy,int scale){
 SDL_Color fur=C(245,153,48);
 rect(r,cx-31*scale,cy-12*scale,62*scale,52*scale,fur);
 rect(r,cx-27*scale,cy-43*scale,54*scale,46*scale,fur);
 rect(r,cx-27*scale,cy-57*scale,15*scale,22*scale,fur);
 rect(r,cx+12*scale,cy-57*scale,15*scale,22*scale,fur);
 rect(r,cx-16*scale,cy-28*scale,7*scale,10*scale,C(255,255,255));
 rect(r,cx+9*scale,cy-28*scale,7*scale,10*scale,C(255,255,255));
 rect(r,cx-14*scale,cy-25*scale,4*scale,6*scale,C(35,40,50));
 rect(r,cx+11*scale,cy-25*scale,4*scale,6*scale,C(35,40,50));
 rect(r,cx-4*scale,cy-12*scale,8*scale,5*scale,C(80,45,35));
 rect(r,cx-23*scale,cy+35*scale,16*scale,13*scale,fur);
 rect(r,cx+8*scale,cy+35*scale,16*scale,13*scale,fur);
}
static void drawBallSprite(SDL_Renderer*r,int cx,int cy,int radius){
 for(int y=-radius;y<=radius;y++){int x=radius;while(x>0&&x*x+y*y>radius*radius)x--;rect(r,cx-x,cy+y,x*2+1,1,C(65,190,105));}
 rect(r,cx-radius/2,cy-radius/2,radius,5,C(255,255,255));
}
int main(int argc,char**argv){
 (void)argc;(void)argv;char entry[64];snprintf(entry,sizeof(entry),"SCRATCH_PS4_%s_ENTRY",APP_VERSION);logLine(entry);
 // Match the proven SDL-PS4 pattern: let SDL auto-select its only accelerated GLES2
 // driver. With index=-1 and no explicit driver hint, SDL enables command batching.
 if(SDL_Init(SDL_INIT_VIDEO)!=0){logLine("SDL_INIT_FAILED");logLine(SDL_GetError());return 1;}
 int uid=-1;if(sceUserServiceGetInitialUser(&uid)!=0||uid<0){uid=-1;logLine("INITIAL_USER_UNAVAILABLE");}else{logLine("SDL_USER_SERVICE_READY");}
 if(scePadInit()!=0)logLine("PAD_INIT_FAILED");
 int pad=-1;if(uid>=0)pad=scePadOpen(uid,ORBIS_PAD_PORT_TYPE_STANDARD,0,nullptr);
 if(pad<0)logLine("PAD_OPEN_FAILED");else logLine("PAD_OPEN_OK");
 SDL_Window*win=SDL_CreateWindow("Scratch PS4",SDL_WINDOWPOS_CENTERED,SDL_WINDOWPOS_CENTERED,WINDOW_W,WINDOW_H,SDL_WINDOW_SHOWN);
 if(!win){logLine("WINDOW_FAILED");logLine(SDL_GetError());SDL_Quit();return 1;}
 SDL_Renderer*r=SDL_CreateRenderer(win,-1,SDL_RENDERER_ACCELERATED|SDL_RENDERER_PRESENTVSYNC);
 if(!r){logLine("GPU_RENDERER_CREATE_FAILED");logLine(SDL_GetError());SDL_DestroyWindow(win);SDL_Quit();return 1;}
 SDL_RendererInfo rendererInfo{};
 if(SDL_GetRendererInfo(r,&rendererInfo)!=0){logLine("RENDERER_INFO_FAILED");logLine(SDL_GetError());SDL_DestroyRenderer(r);SDL_DestroyWindow(win);SDL_Quit();return 1;}
 const bool accelerated=(rendererInfo.flags&SDL_RENDERER_ACCELERATED)!=0;
 const bool hasVsync=(rendererInfo.flags&SDL_RENDERER_PRESENTVSYNC)!=0;
 char info[192];snprintf(info,sizeof(info),"RENDERER: %s FLAGS: %u ACCELERATED: %d VSYNC: %d",rendererInfo.name?rendererInfo.name:"unknown",rendererInfo.flags,accelerated?1:0,hasVsync?1:0);logLine(info);
 if(!accelerated){logLine("GPU_RENDERER_REQUIRED_SOFTWARE_RENDERER_REJECTED");SDL_DestroyRenderer(r);SDL_DestroyWindow(win);SDL_Quit();return 1;}
 if(!hasVsync)logLine("VSYNC_UNAVAILABLE_USING_60HZ_FRAME_PACER");
 if(SDL_RenderSetLogicalSize(r,W,H)!=0){logLine("LOGICAL_SIZE_FAILED");logLine(SDL_GetError());}
 logLine("LOGICAL_SIZE_CONFIGURED");
 if(initFontAtlas(r))logLine("FONT_ATLAS_READY");else{logLine("FONT_ATLAS_FAILED");logLine(SDL_GetError());}
 int outputW=0,outputH=0,logicalW=0,logicalH=0;SDL_Rect viewport{};
 SDL_GetRendererOutputSize(r,&outputW,&outputH);SDL_RenderGetLogicalSize(r,&logicalW,&logicalH);SDL_RenderGetViewport(r,&viewport);
 char displayInfo[192];snprintf(displayInfo,sizeof(displayInfo),"DISPLAY OUTPUT=%dx%d LOGICAL=%dx%d VIEWPORT=%d,%d,%d,%d",outputW,outputH,logicalW,logicalH,viewport.x,viewport.y,viewport.w,viewport.h);logLine(displayInfo);
 char driverCount[64];snprintf(driverCount,sizeof(driverCount),"RENDER DRIVERS: %d",SDL_GetNumRenderDrivers());logLine(driverCount);
 fpsWindowStart=SDL_GetPerformanceCounter();
 int zone=0,cat=0,block=0,sprite=0,tab=0;int spriteCount=1;bool running=true;bool browser=false;int browserFocus=0,projectIndex=-1;scratchProjectsRefresh();if(scratchProjectsCount()==0){if(scratchProjectCreate())logLine("STARTUP_PROJECT_CREATED");else logLine("STARTUP_PROJECT_CREATE_FAILED");scratchProjectsRefresh();}if(scratchProjectsCount()>0){projectIndex=0;loadEditorBlocks(projectIndex);logLine("STARTUP_EDITOR_READY");}else{logLine("STARTUP_EDITOR_READY_WITHOUT_PROJECT");}uint32_t prev=0;OrbisPadData pd{};lastAutosaveTick=SDL_GetTicks();
 while(running){
  const uint64_t frameStart=SDL_GetPerformanceCounter();
  SDL_Event e;while(SDL_PollEvent(&e)){if(e.type==SDL_QUIT)running=false;if(e.type==SDL_KEYDOWN){
   switch(e.key.keysym.sym){
    case SDLK_ESCAPE:running=false;break;
    case SDLK_1:editorTab=0;zone=2;break;
    case SDLK_2:editorTab=1;zone=2;break;
    case SDLK_3:editorTab=2;zone=2;break;
    case SDLK_LEFTBRACKET:if(palettePanelWidth>210)palettePanelWidth-=10;break;
    case SDLK_RIGHTBRACKET:if(palettePanelWidth<250)palettePanelWidth+=10;break;
    case SDLK_LEFT:if(browser)browserFocus=0;else zone=(zone+4)%5;break;
    case SDLK_RIGHT:if(browser)browserFocus=1;else zone=(zone+1)%5;break;
    case SDLK_UP:if(browser){int n=scratchProjectsCount();if(browserFocus==0&&n)projectIndex=(projectIndex+n-1)%n;}else if(zone==0)cat=(cat+7)%8;else if(zone==1)block=(block+5)%6;else if(zone==2&&editorBlockCount)selectedEditorBlock=(selectedEditorBlock+editorBlockCount-1)%editorBlockCount;else if(zone==3)sprite=(sprite+1)%(spriteCount+1);break;
    case SDLK_DOWN:if(browser){int n=scratchProjectsCount();if(browserFocus==0&&n)projectIndex=(projectIndex+1)%n;}else if(zone==0)cat=(cat+1)%8;else if(zone==1)block=(block+1)%6;else if(zone==2&&editorBlockCount)selectedEditorBlock=(selectedEditorBlock+1)%editorBlockCount;else if(zone==3)sprite=(sprite+1)%(spriteCount+1);break;
    case SDLK_RETURN:if(browser){if(browserFocus==1){if(scratchProjectCreate()){scratchProjectsRefresh();projectIndex=scratchProjectsCount()-1;loadEditorBlocks(projectIndex);spriteCount=1;sprite=0;browser=false;}}else if(scratchProjectOpenable(projectIndex)){loadEditorBlocks(projectIndex);spriteCount=1;sprite=0;browser=false;}}else if(zone==1)addEditorBlock(cat,block);else if(zone==3&&sprite==spriteCount&&spriteCount<2){spriteCount++;sprite=1;}else if(zone==4){if(saveEditorBlocks(projectIndex))logLine("BLOCK_GRAPH_SAVED");else logLine("BLOCK_GRAPH_SAVE_FAILED");}break;
    case SDLK_BACKSPACE:if(!browser&&zone==2)deleteEditorBlock();break;
    case SDLK_d:if(!browser&&zone==2)duplicateEditorBlock();break;
    case SDLK_z:if(!browser)undoEditor();break;
    case SDLK_y:if(!browser)redoEditor();break;
    default:break;
   }
  }}
  if(pad>=0&&scePadReadState(pad,&pd)==0){uint32_t b=pd.buttons,pressed=b&~prev;
   if(pressed&ORBIS_PAD_BUTTON_LEFT){if(browser)browserFocus=0;else zone=(zone+4)%5;}
   if(pressed&ORBIS_PAD_BUTTON_RIGHT){if(browser)browserFocus=1;else zone=(zone+1)%5;}
   if(pressed&ORBIS_PAD_BUTTON_UP){if(browser){int n=scratchProjectsCount();if(browserFocus==0&&n)projectIndex=(projectIndex+n-1)%n;}else if(zone==0)cat=(cat+7)%8;else if(zone==1)block=(block+5)%6;else if(zone==2&&editorBlockCount)selectedEditorBlock=(selectedEditorBlock+editorBlockCount-1)%editorBlockCount;else if(zone==3)sprite=(sprite+1)%(spriteCount+1);}
   if(pressed&ORBIS_PAD_BUTTON_DOWN){if(browser){int n=scratchProjectsCount();if(browserFocus==0&&n)projectIndex=(projectIndex+1)%n;}else if(zone==0)cat=(cat+1)%8;else if(zone==1)block=(block+1)%6;else if(zone==2&&editorBlockCount)selectedEditorBlock=(selectedEditorBlock+1)%editorBlockCount;else if(zone==3)sprite=(sprite+1)%(spriteCount+1);}
   if(pressed&ORBIS_PAD_BUTTON_CROSS){if(browser){if(browserFocus==1){if(scratchProjectCreate()){scratchProjectsRefresh();projectIndex=scratchProjectsCount()-1;loadEditorBlocks(projectIndex);spriteCount=1;sprite=0;browser=false;}}else if(scratchProjectOpenable(projectIndex)){loadEditorBlocks(projectIndex);spriteCount=1;sprite=0;browser=false;}}else if(zone==1)addEditorBlock(cat,block);else if(zone==2)moveEditorBlockDown();else if(zone==3&&sprite==spriteCount&&spriteCount<2){spriteCount++;sprite=1;}else if(zone==4){if(saveEditorBlocks(projectIndex))logLine("BLOCK_GRAPH_SAVED");else logLine("BLOCK_GRAPH_SAVE_FAILED");}}
   if(pressed&ORBIS_PAD_BUTTON_TRIANGLE){if(!browser&&zone==2)duplicateEditorBlock();else if(!browser&&zone==4)stopScript();}
   if(pressed&ORBIS_PAD_BUTTON_SQUARE){if(!browser&&zone==2)deleteEditorBlock();else if(!browser&&zone==4)runScript();}
   if(pressed&ORBIS_PAD_BUTTON_L1){if(!browser)undoEditor();}
   if(pressed&ORBIS_PAD_BUTTON_R1){if(!browser)redoEditor();}
   if(pressed&ORBIS_PAD_BUTTON_L2){if(!browser)editorTab=(editorTab+2)%3;}
   if(pressed&ORBIS_PAD_BUTTON_R2){if(!browser)editorTab=(editorTab+1)%3;}
   if(pressed&ORBIS_PAD_BUTTON_CIRCLE){if(!browser){browser=true;scratchProjectsRefresh();}logLine("CIRCLE_BACK");}
   if(pressed&ORBIS_PAD_BUTTON_OPTIONS){logLine("OPTIONS_EXIT");running=false;}
   prev=b;
  }
  if(scriptRunning&&SDL_GetTicks()>=nextScriptStep)executeNextBlock();
  // Autosave edited block graphs after a short idle window and at least every 5 seconds.
  if(!browser&&editorDirty&&projectIndex>=0&&SDL_GetTicks()-lastAutosaveTick>=5000){
   if(saveEditorBlocks(projectIndex))logLine("AUTOSAVE_OK");else logLine("AUTOSAVE_FAILED");
   lastAutosaveTick=SDL_GetTicks();
  }
  if(browser){
   if(SDL_SetRenderDrawColor(r,242,245,250,255)!=0||SDL_RenderClear(r)!=0){logLine("BROWSER_FRAME_CLEAR_FAILED");logLine(SDL_GetError());}
   resetFrameDrawState(r);
   rect(r,0,0,1280,720,C(242,245,250));rect(r,0,0,1280,72,C(255,255,255));rect(r,0,70,1280,2,C(218,224,233));
   rect(r,30,18,38,38,C(76,151,255));label(r,"S",42,27,3,C(255,255,255));label(r,"SCRATCH",82,25,3,C(45,53,66));label(r,"PROJECTS",240,31,1,C(112,122,138));
   label(r,"MY PROJECTS",54,112,3,C(46,55,70));label(r,"CREATE, OPEN AND CONTINUE OFFLINE",54,145,1,C(119,129,145));
   rect(r,54,190,800,450,C(255,255,255));rect(r,54,190,800,450,C(216,223,233),true);label(r,"PROJECT NAME",82,212,1,C(127,137,153));
   int pc=scratchProjectsCount();if(pc==0){label(r,"NO PROJECTS YET",90,280,2,C(105,116,132));label(r,"CREATE A PROJECT TO GET STARTED",90,315,1,C(145,154,168));}
   int visibleProjectStart=projectIndex>7?projectIndex-7:0;
   for(int row=0;row<8&&visibleProjectStart+row<pc;row++){int i=visibleProjectStart+row;int y=246+row*48;const ScratchProject*p=scratchProjectsGet(i);bool sel=(browserFocus==0&&projectIndex==i);rect(r,70,y,768,40,sel?C(224,239,255):C(249,250,252));rect(r,70,y,768,40,sel?C(76,151,255):C(232,236,242),true);rect(r,86,y+8,24,24,C(255,190,55));label(r,"P",94,y+14,1,C(255,255,255));label(r,p?p->name:"",124,y+14,1,C(55,65,80));label(r,"LOCAL",760,y+14,1,C(125,137,153));}
   rect(r,890,190,336,450,C(255,255,255));rect(r,890,190,336,450,C(216,223,233),true);label(r,"PROJECT ACTIONS",920,220,2,C(55,65,80));
   rect(r,920,270,276,64,browserFocus==1?C(76,151,255):C(238,243,249));rect(r,920,270,276,64,browserFocus==1?C(76,151,255):C(220,227,237),true);label(r,"+ NEW PROJECT",956,295,2,browserFocus==1?C(255,255,255):C(65,80,100));
   label(r,"SB3 IMPORT",920,375,2,C(110,122,140));label(r,"ARCHIVE SUPPORT IN PROGRESS",920,405,1,C(145,154,168));
   label(r,"LOCAL PROJECT STORAGE",920,500,1,C(110,122,140));label(r,"/DATA/SCRATCH-PS4/PROJECTS",920,526,1,C(110,122,140));
   rect(r,0,690,1280,30,C(36,42,54));label(r,"DPAD SELECT   X OPEN / CREATE   O BACK   OPTIONS EXIT",18,701,1,C(225,231,239));
   drawFps(r,1150,28);
   SDL_RenderPresent(r);paceFrame(frameStart,hasVsync);continue;
  }
  if(SDL_SetRenderDrawColor(r,245,247,250,255)!=0||SDL_RenderClear(r)!=0){logLine("EDITOR_FRAME_CLEAR_FAILED");logLine(SDL_GetError());}
  resetFrameDrawState(r);
  rect(r,0,0,W,H,C(255,255,255));
  // Scratch 3 editor chrome: blue global bar, white menu row and project title.
  rect(r,0,0,W,42,C(76,151,255));
  roundRect(r,10,7,30,28,6,C(255,255,255));
  label(r,"S",19,13,3,C(76,151,255));
  label(r,"SCRATCH",48,13,2,C(255,255,255));
  label(r,"FILE",154,16,1,C(255,255,255));
  label(r,"EDIT",202,16,1,C(255,255,255));
  label(r,"TUTORIALS",250,16,1,C(255,255,255));
  rect(r,382,7,430,28,C(63,137,226));
  label(r,"UNTITLED PROJECT",398,17,1,C(255,255,255));
  roundRect(r,1092,7,78,28,14,C(255,255,255));
  label(r,"SHARE",1111,16,1,C(76,151,255));
  roundRect(r,1180,7,88,28,14,C(255,255,255));
  label(r,"SAVE NOW",1191,16,1,C(76,151,255));
  // Scratch editor secondary toolbar.
  rect(r,0,42,W,34,C(250,250,250));
  rect(r,0,74,W,2,C(224,228,234));
  label(r,"CODE",88,54,1,editorTab==0?C(76,151,255):C(75,85,100));
  label(r,"COSTUMES",154,54,1,editorTab==1?C(76,151,255):C(75,85,100));
  label(r,"SOUNDS",250,54,1,editorTab==2?C(76,151,255):C(75,85,100));
  if(editorTab==0)roundRect(r,82,70,42,3,2,C(76,151,255));
  if(editorTab==1)roundRect(r,148,70,76,3,2,C(76,151,255));
  if(editorTab==2)roundRect(r,244,70,60,3,2,C(76,151,255));
  label(r,"PROJECT",860,54,1,C(100,110,125));
  label(r,APP_VERSION,1218,54,1,C(125,135,150));
  // Category rail: Scratch's narrow vertical category selector.
  rect(r,0,76,68,614,C(255,255,255));
  rect(r,67,76,1,614,C(225,229,235));
  const int catY[8]={88,153,218,283,348,413,478,543};
  for(int i=0;i<8;i++){
   SDL_Color cc=categoryColors[i];
   roundRect(r,7,catY[i],54,56,7,(zone==0&&cat==i)?C(239,246,255):C(255,255,255));
   roundRect(r,14,catY[i]+5,40,28,14,cc);
   label(r,categories[i],11,catY[i]+39,1,(zone==0&&cat==i)?C(55,105,175):C(85,93,105));
   if(zone==0&&cat==i)roundRect(r,3,catY[i]+4,3,48,2,cc);
  }
  // Block palette with the selected category colour and authentic compact cards.
  rect(r,68,76,230,614,C(255,255,255));
  rect(r,68,76,230,36,C(250,250,250));
  label(r,categories[cat],82,89,2,categoryColors[cat]);
  rect(r,68,111,230,1,C(232,235,240));
  for(int i=0;i<6;i++)drawBlock(r,82,124+i*54,202,blocks[cat][i],categoryColors[cat],zone==1&&block==i);
  label(r,"MY BLOCKS",82,470,1,C(105,115,128));
  label(r,"ADD A BLOCK",82,494,1,C(76,151,255));
  // Central scripting/costume/sound workspace.
  rect(r,298,76,520,614,C(255,255,255));
  rect(r,298,76,520,36,C(250,250,250));
  rect(r,298,111,520,1,C(229,233,239));
  for(int x=308;x<816;x+=24)for(int y=120;y<680;y+=24)rect(r,x,y,1,1,C(225,229,235));
  if(editorTab==0){
   if(editorBlockCount==0){
    roundRect(r,430,150,260,68,8,C(249,250,252));
    roundOutline(r,430,150,260,68,8,C(225,229,235));
    label(r,"DRAG BLOCKS HERE",466,176,1,C(145,153,165));
   }
   int visibleBlockStart=selectedEditorBlock>8?selectedEditorBlock-8:0;
   for(int row=0;row<9&&visibleBlockStart+row<editorBlockCount;row++){
    int i=visibleBlockStart+row;
    drawWorkspaceBlock(r,344,132+row*56,420,editorBlocks[i].title,categoryColors[editorBlocks[i].category],i==selectedEditorBlock&&zone==2);
   }
   label(r,"BLOCKS",312,665,1,C(115,125,140));
   char blockCountText[24];snprintf(blockCountText,sizeof(blockCountText),"%d / %d",editorBlockCount,MAX_EDITOR_BLOCKS);
   label(r,blockCountText,370,665,1,C(115,125,140));
  }else if(editorTab==1){
   label(r,"COSTUMES",320,128,2,C(65,75,90));
   roundRect(r,326,158,464,360,6,C(248,250,253));
   roundOutline(r,326,158,464,360,6,C(220,226,235));
   if(sprite==0)drawCatSprite(r,558,336,2);else drawBallSprite(r,558,336,42);
   roundRect(r,326,532,464,78,6,C(255,255,255));
   roundOutline(r,326,532,464,78,6,C(220,226,235));
   label(r,"CAT 1",344,550,1,C(65,75,90));
   label(r,"NEW COSTUME",344,582,1,C(76,151,255));
  }else{
   label(r,"SOUNDS",320,128,2,C(65,75,90));
   roundRect(r,326,158,464,70,6,C(255,255,255));
   roundOutline(r,326,158,464,70,6,C(220,226,235));
   label(r,"POP",346,180,2,C(75,85,100));
   label(r,"0:01",700,184,1,C(125,135,150));
   roundRect(r,326,240,464,48,6,C(245,247,250));
   label(r,"PLAY",348,258,1,C(76,151,255));
   label(r,"STOP",420,258,1,C(210,85,85));
   label(r,"CHOOSE A SOUND",326,316,1,C(76,151,255));
  }
  // Stage and sprite pane, preserving Scratch's 4:3 stage ratio.
  rect(r,818,76,462,614,C(245,246,248));
  rect(r,818,76,462,36,C(250,250,250));
  label(r,"STAGE",836,89,2,C(70,78,90));
  label(r,"SMALL",1080,91,1,C(115,125,140));
  label(r,"LARGE",1140,91,1,C(115,125,140));
  label(r,"FULL SCREEN",1200,91,1,C(115,125,140));
  rect(r,836,120,426,320,C(255,255,255));
  rect(r,836,120,426,320,C(220,224,231),true);
  if(spriteCount>0&&spriteVisible)drawCatSprite(r,1049+(int)(stageSpriteX*0.82),278-(int)(stageSpriteY*0.82),spriteSize>=150?2:1);
  if(spriteCount>1)drawBallSprite(r,1150,322,17);
  if(speechText[0]){roundRect(r,966,144,176,32,12,C(255,255,255));roundOutline(r,966,144,176,32,12,C(90,100,112));label(r,speechText,978,156,1,C(45,53,65));}
  if(runtimeVariableVisible){roundRect(r,844,128,150,22,4,C(255,255,210));label(r,"VARIABLE",850,135,1,C(70,70,50));}
  if(runtimeListVisible){roundRect(r,1098,128,150,22,4,C(235,250,235));label(r,"LIST",1105,135,1,C(55,80,55));}
  roundRect(r,836,408,30,26,13,scriptRunning?C(65,180,95):C(75,190,105));
  label(r,"FLAG",875,416,1,C(65,150,85));
  roundRect(r,930,408,30,26,13,C(225,80,80));
  label(r,"STOP",970,416,1,C(185,75,75));
  if(scriptRunning)label(r,"RUNNING",1040,416,1,C(40,140,75));
  // Sprite pane and properties.
  rect(r,818,448,462,242,C(255,255,255));
  rect(r,818,448,462,1,C(220,225,232));
  label(r,"SPRITES",836,462,2,C(65,72,82));
  label(r,"BACKDROPS",1080,462,1,C(100,110,125));
  roundRect(r,836,492,190,68,6,zone==3&&sprite==0?C(235,245,255):C(250,250,252));
  roundOutline(r,836,492,190,68,6,zone==3&&sprite==0?C(76,151,255):C(225,229,235));
  roundRect(r,846,502,44,44,6,C(255,211,122));
  label(r,"CAT",900,504,1,C(65,72,82));
  label(r,"X 0  Y 0",900,526,1,C(130,137,148));
  if(spriteCount>1){
   roundRect(r,1034,492,190,68,6,zone==3&&sprite==1?C(235,245,255):C(250,250,252));
   roundOutline(r,1034,492,190,68,6,zone==3&&sprite==1?C(76,151,255):C(225,229,235));
   roundRect(r,1044,502,44,44,6,C(111,207,137));
   label(r,"BALL",1098,504,1,C(65,72,82));
   label(r,"X 80  Y -40",1098,526,1,C(130,137,148));
  }
  roundRect(r,836,574,388,42,6,C(250,250,252));
  roundOutline(r,836,574,388,42,6,C(225,229,235));
  label(r,"+ ADD SPRITE",852,590,1,C(76,151,255));
  label(r,"X",836,632,1,C(100,110,125));
  label(r,"Y",940,632,1,C(100,110,125));
  label(r,"SIZE",1044,632,1,C(100,110,125));
  label(r,"DIRECTION",1148,632,1,C(100,110,125));
  // Thin native status strip; controller shortcuts remain available.
  rect(r,0,690,W,30,C(36,42,54));
  label(r,"DPAD SELECT   X ADD   SQUARE RUN   TRIANGLE STOP   L1/R1 UNDO/REDO",18,701,1,C(225,231,239));
  label(r,"O PROJECTS   OPTIONS EXIT",1010,701,1,C(175,185,198));
  // focus indicator for active region
  if(zone==0){rect(r,3,catY[cat]+4,60,48,C(76,151,255),true);}
  if(zone==1){rect(r,78,120+block*54,210,48,C(40,90,150),true);}
  if(zone==2){rect(r,300,78,516,32,C(76,151,255),true);}
  if(zone==4){rect(r,1178,5,92,32,C(255,255,255),true);}
  if(zone==3){rect(r,832,488,396,78,C(76,151,255),true);}
  drawFps(r,910,20);
  SDL_RenderPresent(r);paceFrame(frameStart,hasVsync);
 }
 logLine("UI_LOOP_EXITED");if(pad>=0)scePadClose(pad);SDL_DestroyRenderer(r);SDL_DestroyWindow(win);SDL_Quit();logLine("CLEAN_EXIT");return 0;
}