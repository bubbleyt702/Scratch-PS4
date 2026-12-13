#pragma once

struct ScratchProject {
    char name[96];
    char path[256];
};

struct ScratchEditorBlock {
    char opcode[48];
    char title[64];
    char inputs[160];
    int parent;
    int next;
    int x;
    int y;
    int category;
};

void scratchProjectsRefresh();
int scratchProjectsCount();
const ScratchProject* scratchProjectsGet(int index);
bool scratchProjectCreate();
bool scratchProjectOpenable(int index);
bool scratchProjectSaveBlocks(int index, const char* blocksJson);
bool scratchProjectSaveEditorBlocks(int index, const ScratchEditorBlock* blocks, int count);
int scratchProjectLoadEditorBlocks(int index, ScratchEditorBlock* blocks, int capacity);
