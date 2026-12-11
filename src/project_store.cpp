#include "project_store.h"
#include <dirent.h>
#include <sys/stat.h>
#include <unistd.h>
#include <cstdio>
#include <cstring>
#include <string>
static const char* ROOT="/data/Scratch-PS4/Projects";
static ScratchProject items[48];
static int count=0;
static void makeDir(const char* p){mkdir(p,0777);}
void scratchProjectsRefresh(){
 count=0;makeDir("/data/Scratch-PS4");makeDir(ROOT);
 DIR*d=opendir(ROOT);if(!d)return;dirent*e;
 while((e=readdir(d))&&count<48){
  if(e->d_name[0]=='.')continue;
  char path[320];snprintf(path,sizeof(path),"%s/%s",ROOT,e->d_name);
  struct stat st{};if(stat(path,&st)||!S_ISDIR(st.st_mode))continue;
  char jf[384];snprintf(jf,sizeof(jf),"%s/project.json",path);
  FILE*f=fopen(jf,"rb");if(!f)continue;fclose(f);
  strncpy(items[count].name,e->d_name,sizeof(items[count].name)-1);
  strncpy(items[count].path,path,sizeof(items[count].path)-1);count++;
 }
 closedir(d);
}
int scratchProjectsCount(){return count;}
const ScratchProject* scratchProjectsGet(int i){return i>=0&&i<count?&items[i]:nullptr;}
bool scratchProjectOpenable(int i){
 const ScratchProject*p=scratchProjectsGet(i);if(!p)return false;
 char jf[384];snprintf(jf,sizeof(jf),"%s/project.json",p->path);
 FILE*f=fopen(jf,"rb");if(!f)return false;char b[4096];size_t n=fread(b,1,sizeof(b)-1,f);fclose(f);b[n]=0;
 return strstr(b,"\"targets\"")!=nullptr;
}
bool scratchProjectCreate(){
 char name[64];int n=1;
 do{snprintf(name,sizeof(name),"My Project %02d",n++);}while(access((std::string(ROOT)+"/"+name).c_str(),F_OK)==0&&n<999);
 char path[320];snprintf(path,sizeof(path),"%s/%s",ROOT,name);if(mkdir(path,0777)!=0)return false;
 char jf[384];snprintf(jf,sizeof(jf),"%s/project.json",path);FILE*f=fopen(jf,"wb");if(!f)return false;
 const char*json=R"JSON({"targets":[{"isStage":true,"name":"Stage","variables":{},"lists":{},"broadcasts":{},"blocks":{},"comments":{},"currentCostume":0,"costumes":[],"sounds":[],"volume":100,"layerOrder":0,"tempo":60,"videoTransparency":50,"videoState":"on","textToSpeechLanguage":null}],"monitors":[],"extensions":[],"meta":{"semver":"3.0.0","vm":"0.2.0","agent":"Scratch PS4 Native"}})JSON";
 fputs(json,f);fclose(f);char assets[384];snprintf(assets,sizeof(assets),"%s/Assets",path);mkdir(assets,0777);scratchProjectsRefresh();return true;
}

bool scratchProjectSaveBlocks(int index,const char* blocksJson){
 const ScratchProject*p=scratchProjectsGet(index);if(!p||!blocksJson)return false;
 char jf[384],tmp[400];snprintf(jf,sizeof(jf),"%s/project.json",p->path);snprintf(tmp,sizeof(tmp),"%s.tmp",jf);
 FILE*f=fopen(jf,"rb");if(!f)return false;
 char input[65536];size_t n=fread(input,1,sizeof(input)-1,f);fclose(f);input[n]=0;
 const char*needle=R"JSON("blocks":{})JSON";char*pos=strstr(input,needle);if(!pos)return false;
 char output[65536];size_t prefix=(size_t)(pos-input);int wrote=snprintf(output,sizeof(output),R"JSON(%.*s"blocks":{%s}%s)JSON",(int)prefix,input,blocksJson,pos+strlen(needle));
 if(wrote<0||(size_t)wrote>=sizeof(output))return false;
 f=fopen(tmp,"wb");if(!f)return false;bool ok=fwrite(output,1,(size_t)wrote,f)==(size_t)wrote;if(fclose(f)!=0)ok=false;
 if(!ok){unlink(tmp);return false;}if(rename(tmp,jf)!=0){unlink(tmp);return false;}return true;
}
