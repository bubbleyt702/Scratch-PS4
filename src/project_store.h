#pragma once
struct ScratchProject { char name[96]; char path[256]; };
void scratchProjectsRefresh();
int scratchProjectsCount();
const ScratchProject* scratchProjectsGet(int index);
bool scratchProjectCreate();
bool scratchProjectOpenable(int index);
bool scratchProjectSaveBlocks(int index, const char* blocksJson);
