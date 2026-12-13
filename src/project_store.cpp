#include "project_store.h"
#include <dirent.h>
#include <sys/stat.h>
#include <unistd.h>
#include <cstdio>
#include <cstring>
#include <cerrno>
#include <cstdint>
#include <string>

static const char* ROOT="/data/Scratch-PS4/Projects";
static ScratchProject items[48];
static int count=0;

static void makeDir(const char* path) {
    if (mkdir(path, 0777) != 0 && errno != EEXIST) {
        // The caller verifies the directory when it is opened or written.
    }
}

static bool atomicWrite(const char* path, const void* data, size_t size) {
    char temp[420];
    const int n=snprintf(temp,sizeof(temp),"%s.tmp",path);
    if(n<0 || (size_t)n>=sizeof(temp)) return false;
    FILE* f=fopen(temp,"wb");
    if(!f) return false;
    bool ok=fwrite(data,1,size,f)==size;
    if(ok && fflush(f)!=0) ok=false;
    if(ok && fsync(fileno(f))!=0) ok=false;
    if(fclose(f)!=0) ok=false;
    if(!ok) { unlink(temp); return false; }
    if(rename(temp,path)!=0) { unlink(temp); return false; }
    return true;
}

void scratchProjectsRefresh() {
    count=0;
    makeDir("/data/Scratch-PS4");
    makeDir(ROOT);
    DIR* d=opendir(ROOT);
    if(!d) return;
    dirent* e;
    while((e=readdir(d)) && count<48) {
        if(e->d_name[0]=='.') continue;
        char path[320];
        const int n=snprintf(path,sizeof(path),"%s/%s",ROOT,e->d_name);
        if(n<0 || (size_t)n>=sizeof(path)) continue;
        struct stat st{};
        if(stat(path,&st)!=0 || !S_ISDIR(st.st_mode)) continue;
        char jsonPath[384];
        snprintf(jsonPath,sizeof(jsonPath),"%s/project.json",path);
        FILE* f=fopen(jsonPath,"rb");
        if(!f) continue;
        fclose(f);
        memset(&items[count],0,sizeof(items[count]));
        snprintf(items[count].name,sizeof(items[count].name),"%s",e->d_name);
        snprintf(items[count].path,sizeof(items[count].path),"%s",path);
        count++;
    }
    closedir(d);
}

int scratchProjectsCount() { return count; }

const ScratchProject* scratchProjectsGet(int index) {
    return index>=0 && index<count ? &items[index] : nullptr;
}

bool scratchProjectOpenable(int index) {
    const ScratchProject* p=scratchProjectsGet(index);
    if(!p) return false;
    char jsonPath[384];
    snprintf(jsonPath,sizeof(jsonPath),"%s/project.json",p->path);
    FILE* f=fopen(jsonPath,"rb");
    if(!f) return false;
    char buffer[4096];
    const size_t n=fread(buffer,1,sizeof(buffer)-1,f);
    const bool readOk=!ferror(f);
    fclose(f);
    buffer[n]=0;
    return readOk && strstr(buffer,"\"targets\"")!=nullptr;
}

bool scratchProjectCreate() {
    char name[64];
    int number=1;
    do {
        snprintf(name,sizeof(name),"My Project %02d",number++);
        const std::string candidate=std::string(ROOT)+"/"+name;
        if(access(candidate.c_str(),F_OK)!=0) break;
    } while(number<999);
    char path[320];
    const int pathLength=snprintf(path,sizeof(path),"%s/%s",ROOT,name);
    if(pathLength<0 || (size_t)pathLength>=sizeof(path) || mkdir(path,0777)!=0) return false;

    char jsonPath[384];
    snprintf(jsonPath,sizeof(jsonPath),"%s/project.json",path);
    static const char* json=R"JSON({"targets":[{"isStage":true,"name":"Stage","variables":{},"lists":{},"broadcasts":{},"blocks":{},"comments":{},"currentCostume":0,"costumes":[],"sounds":[],"volume":100,"layerOrder":0,"tempo":60,"videoTransparency":50,"videoState":"on","textToSpeechLanguage":null}],"monitors":[],"extensions":[],"meta":{"semver":"3.0.0","vm":"0.2.0","agent":"Scratch PS4 Native"}})JSON";
    FILE* f=fopen(jsonPath,"wb");
    if(!f) { rmdir(path); return false; }
    bool ok=fwrite(json,1,strlen(json),f)==strlen(json);
    if(fclose(f)!=0) ok=false;
    if(!ok) { unlink(jsonPath); rmdir(path); return false; }

    char assets[384];
    snprintf(assets,sizeof(assets),"%s/Assets",path);
    if(mkdir(assets,0777)!=0 && errno!=EEXIST) {
        unlink(jsonPath);
        rmdir(path);
        return false;
    }
    scratchProjectsRefresh();
    return true;
}

bool scratchProjectSaveBlocks(int index,const char* blocksJson) {
    const ScratchProject* p=scratchProjectsGet(index);
    if(!p || !blocksJson) return false;
    char jsonPath[384];
    snprintf(jsonPath,sizeof(jsonPath),"%s/project.json",p->path);
    FILE* f=fopen(jsonPath,"rb");
    if(!f) return false;
    char input[65536];
    const size_t size=fread(input,1,sizeof(input)-1,f);
    const bool readOk=!ferror(f) && !feof(f) ? false : true;
    fclose(f);
    if(!readOk || size==sizeof(input)-1) return false;
    input[size]=0;

    const char* key=strstr(input,"\"blocks\"");
    if(!key) return false;
    const char* open=strchr(key,':');
    if(!open) return false;
    ++open;
    while(*open==' ' || *open=='\t' || *open=='\r' || *open=='\n') ++open;
    if(*open!='{') return false;

    const char* cursor=open;
    int depth=0;
    bool inString=false, escaped=false;
    const char* close=nullptr;
    for(;*cursor;cursor++) {
        const char ch=*cursor;
        if(inString) {
            if(escaped) escaped=false;
            else if(ch=='\\') escaped=true;
            else if(ch=='"') inString=false;
            continue;
        }
        if(ch=='"') { inString=true; continue; }
        if(ch=='{') depth++;
        else if(ch=='}' && --depth==0) { close=cursor; break; }
    }
    if(!close) return false;

    char tempPath[420];
    const int tempLength=snprintf(tempPath,sizeof(tempPath),"%s.tmp",jsonPath);
    if(tempLength<0 || (size_t)tempLength>=sizeof(tempPath)) return false;
    f=fopen(tempPath,"wb");
    if(!f) return false;
    bool ok=true;
    const size_t prefix=(size_t)(open-input);
    const size_t suffix=strlen(close+1);
    if(fwrite(input,1,prefix,f)!=prefix) ok=false;
    if(ok && fwrite("{",1,1,f)!=1) ok=false;
    const size_t blocksLength=strlen(blocksJson);
    if(ok && blocksLength && fwrite(blocksJson,1,blocksLength,f)!=blocksLength) ok=false;
    if(ok && fwrite("}",1,1,f)!=1) ok=false;
    if(ok && suffix && fwrite(close+1,1,suffix,f)!=suffix) ok=false;
    if(ok && fflush(f)!=0) ok=false;
    if(ok && fsync(fileno(f))!=0) ok=false;
    if(fclose(f)!=0) ok=false;
    if(!ok) { unlink(tempPath); return false; }
    if(rename(tempPath,jsonPath)!=0) { unlink(tempPath); return false; }
    return true;
}

bool scratchProjectSaveEditorBlocks(int index,const ScratchEditorBlock* blocks,int blockCount) {
    const ScratchProject* p=scratchProjectsGet(index);
    if(!p || blockCount<0 || blockCount>64 || (blockCount>0 && !blocks)) return false;
    struct Header { char magic[8]; uint32_t version; uint32_t count; };
    Header header{{'S','C','R','B','L','K','0','1'},1u,(uint32_t)blockCount};
    char path[384];
    snprintf(path,sizeof(path),"%s/editor_blocks.dat",p->path);
    char temp[420];
    const int n=snprintf(temp,sizeof(temp),"%s.tmp",path);
    if(n<0 || (size_t)n>=sizeof(temp)) return false;
    FILE* f=fopen(temp,"wb");
    if(!f) return false;
    bool ok=fwrite(&header,1,sizeof(header),f)==sizeof(header);
    if(ok && blockCount>0) ok=fwrite(blocks,sizeof(ScratchEditorBlock),(size_t)blockCount,f)==(size_t)blockCount;
    if(ok && fflush(f)!=0) ok=false;
    if(ok && fsync(fileno(f))!=0) ok=false;
    if(fclose(f)!=0) ok=false;
    if(!ok) { unlink(temp); return false; }
    if(rename(temp,path)!=0) { unlink(temp); return false; }
    return true;
}

int scratchProjectLoadEditorBlocks(int index,ScratchEditorBlock* blocks,int capacity) {
    const ScratchProject* p=scratchProjectsGet(index);
    if(!p || !blocks || capacity<0) return -1;
    char path[384];
    snprintf(path,sizeof(path),"%s/editor_blocks.dat",p->path);
    FILE* f=fopen(path,"rb");
    if(!f) return errno==ENOENT ? 0 : -1;
    struct Header { char magic[8]; uint32_t version; uint32_t count; };
    Header header{};
    bool ok=fread(&header,1,sizeof(header),f)==sizeof(header);
    const char expected[8]={'S','C','R','B','L','K','0','1'};
    if(!ok || memcmp(header.magic,expected,sizeof(expected))!=0 || header.version!=1 || header.count>64 || header.count>(uint32_t)capacity) {
        fclose(f);
        return -1;
    }
    const size_t countRead=fread(blocks,sizeof(ScratchEditorBlock),header.count,f);
    const bool exact=countRead==header.count && fgetc(f)==EOF && !ferror(f);
    fclose(f);
    if(!exact) return -1;
    for(uint32_t i=0;i<header.count;i++) {
        blocks[i].opcode[sizeof(blocks[i].opcode)-1]=0;
        blocks[i].title[sizeof(blocks[i].title)-1]=0;
        blocks[i].inputs[sizeof(blocks[i].inputs)-1]=0;
        if(blocks[i].category<0 || blocks[i].category>7) return -1;
    }
    return (int)header.count;
}
