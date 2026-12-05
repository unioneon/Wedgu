#pragma once
#include <windows.h>
#include <string>
#include <vector>
void FerloomOnBleName(UINT64 address,const std::wstring& name);
void FerloomOnBleManufacturer(UINT64 address,USHORT company,const BYTE* data,UINT32 length);
std::vector<std::vector<BYTE>> ReadBaseusLeFrames(UINT64 address);
void ShutdownFerloomBle();
