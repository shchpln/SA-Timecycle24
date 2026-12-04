#include "gta.h"
#include <string>
#include <memory>
#include <errno.h>

HMODULE dllModule;

uchar timecycleHours[25] = { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24 };
uchar timecycleHorizon[24] = { 30, 30, 30, 30, 30, 30, 30, 50, 52, 54, 56, 58, 60, 60, 60, 60, 60, 60, 60, 60, 50, 42, 35, 32 };

void __declspec(naked)
mod24(void)
{
	_asm{
		// leave next hour % NUMHOURS in ebp
		push	eax
		push	edx
		push	ecx

		mov	eax, ebp
		cdq
		mov	ecx,NUMHOURS
		idiv	ecx
		mov	ebp,edx

		pop	ecx
		pop	edx
		pop	eax
		push	0x56056F
		retn
	}
}

void __declspec(naked)
mod24_1(void)
{
	_asm{
		// save extra weather to stack, extra hour to eax
		cdq
		mov	ecx,NUMHOURS
		idiv	ecx	// eax = weather, edx = hour
		mov	ecx,eax
		add	ecx,EXTRASTART
		mov     [esp+10h],ecx
		mov	eax,edx

		push	0x5605F5
		retn
	}
}

void __declspec(naked)
mod24_2(void)
{
	_asm{
		// leave extra weather in ebx, extra hour in edi
		cdq
		mov	ecx,NUMHOURS
		idiv	ecx	// eax = weather, edx = hour
		mov	ebx,eax
		add	ebx,EXTRASTART
		mov	edi,ebx

		push	0x56116D
		retn
	}
}



static void
Patch24HourCycle()
{
	// HOODLUM
	if(*(uint*)0x55F4C5 == 0xFFEA63EE){
		// restore movzx instruction (replace jump)
		struct{uchar m[3];} m = { {0x0F, 0xB6, 0xB9} };
		Patch(0x55F4C2, m);
	}
	Patch<void*>(0x55F7C7, (void*)&CTimeCycle::m_nDirectionalMult);
	Patch<void*>(0x5BBFEC, (void*)&CTimeCycle::m_nDirectionalMult);
	Patch<void*>(0x55F7B8, (void*)&CTimeCycle::m_nWaterFogAlpha);
	Patch<void*>(0x5BBFC5, (void*)&CTimeCycle::m_nWaterFogAlpha);
	Patch<void*>(0x55F7A9, (void*)&CTimeCycle::m_nHighLightMinIntensity);
	Patch<void*>(0x5BBFBF, (void*)&CTimeCycle::m_nHighLightMinIntensity);
	Patch<void*>(0x55F793, (void*)&CTimeCycle::m_fCloudAlpha);
	Patch<void*>(0x5BBFB2, (void*)&CTimeCycle::m_fCloudAlpha);
	Patch<void*>(0x55F77D, (void*)&CTimeCycle::m_fPostFx2Alpha);
	Patch<void*>(0x560E4B, (void*)&CTimeCycle::m_fPostFx2Alpha);
	Patch<void*>(0x5BBF99, (void*)&CTimeCycle::m_fPostFx2Alpha);
	Patch<void*>(0x55F767, (void*)&CTimeCycle::m_fPostFx2Blue);
	Patch<void*>(0x560E2A, (void*)&CTimeCycle::m_fPostFx2Blue);
	Patch<void*>(0x5BBF73, (void*)&CTimeCycle::m_fPostFx2Blue);
	Patch<void*>(0x55F751, (void*)&CTimeCycle::m_fPostFx2Green);
	Patch<void*>(0x560E09, (void*)&CTimeCycle::m_fPostFx2Green);
	Patch<void*>(0x5BBF5F, (void*)&CTimeCycle::m_fPostFx2Green);
	Patch<void*>(0x55F73B, (void*)&CTimeCycle::m_fPostFx2Red);
	Patch<void*>(0x560DE3, (void*)&CTimeCycle::m_fPostFx2Red);
	Patch<void*>(0x5BBF4D, (void*)&CTimeCycle::m_fPostFx2Red);
	Patch<void*>(0x55F725, (void*)&CTimeCycle::m_fPostFx1Alpha);
	Patch<void*>(0x560DC2, (void*)&CTimeCycle::m_fPostFx1Alpha);
	Patch<void*>(0x5BBF87, (void*)&CTimeCycle::m_fPostFx1Alpha);
	Patch<void*>(0x55F70F, (void*)&CTimeCycle::m_fPostFx1Blue);
	Patch<void*>(0x560DA1, (void*)&CTimeCycle::m_fPostFx1Blue);
	Patch<void*>(0x5BBF3B, (void*)&CTimeCycle::m_fPostFx1Blue);
	Patch<void*>(0x55F6FC, (void*)&CTimeCycle::m_fPostFx1Green);
	Patch<void*>(0x560D86, (void*)&CTimeCycle::m_fPostFx1Green);
	Patch<void*>(0x5BBF29, (void*)&CTimeCycle::m_fPostFx1Green);
	Patch<void*>(0x55F6E9, (void*)&CTimeCycle::m_fPostFx1Red);
	Patch<void*>(0x560D66, (void*)&CTimeCycle::m_fPostFx1Red);
	Patch<void*>(0x5BBF17, (void*)&CTimeCycle::m_fPostFx1Red);
	Patch<void*>(0x55F6D6, (void*)&CTimeCycle::m_fWaterAlpha);
	Patch<void*>(0x560C46, (void*)&CTimeCycle::m_fWaterAlpha);
	Patch<void*>(0x5BBF08, (void*)&CTimeCycle::m_fWaterAlpha);
	Patch<void*>(0x55F6C3, (void*)&CTimeCycle::m_fWaterBlue);
	Patch<void*>(0x560C2B, (void*)&CTimeCycle::m_fWaterBlue);
	Patch<void*>(0x5BBEF9, (void*)&CTimeCycle::m_fWaterBlue);
	Patch<void*>(0x55F6B0, (void*)&CTimeCycle::m_fWaterGreen);
	Patch<void*>(0x560C10, (void*)&CTimeCycle::m_fWaterGreen);
	Patch<void*>(0x5BBEEA, (void*)&CTimeCycle::m_fWaterGreen);
	Patch<void*>(0x55F69C, (void*)&CTimeCycle::m_fWaterRed);
	Patch<void*>(0x560BF0, (void*)&CTimeCycle::m_fWaterRed);
	Patch<void*>(0x5BBEDB, (void*)&CTimeCycle::m_fWaterRed);
	Patch<void*>(0x55F690, (void*)&CTimeCycle::m_nFluffyCloudsBottomBlue);
	Patch<void*>(0x5BBECC, (void*)&CTimeCycle::m_nFluffyCloudsBottomBlue);
	Patch<void*>(0x55F683, (void*)&CTimeCycle::m_nFluffyCloudsBottomGreen);
	Patch<void*>(0x5BBEC6, (void*)&CTimeCycle::m_nFluffyCloudsBottomGreen);
	Patch<void*>(0x55F677, (void*)&CTimeCycle::m_nFluffyCloudsBottomRed);
	Patch<void*>(0x5BBEC0, (void*)&CTimeCycle::m_nFluffyCloudsBottomRed);
	Patch<void*>(0x55F66B, (void*)&CTimeCycle::m_nLowCloudsBlue);
	Patch<void*>(0x5BBEB6, (void*)&CTimeCycle::m_nLowCloudsBlue);
	Patch<void*>(0x55F65F, (void*)&CTimeCycle::m_nLowCloudsGreen);
	Patch<void*>(0x5BBEAC, (void*)&CTimeCycle::m_nLowCloudsGreen);
	Patch<void*>(0x55F653, (void*)&CTimeCycle::m_nLowCloudsRed);
	Patch<void*>(0x5BBEA2, (void*)&CTimeCycle::m_nLowCloudsRed);
	Patch<void*>(0x55F640, (void*)&CTimeCycle::m_fLightsOnGroundBrightness);
	Patch<void*>(0x5BBE98, (void*)&CTimeCycle::m_fLightsOnGroundBrightness);
	Patch<void*>(0x55F62E, (void*)&CTimeCycle::m_fFogStart);
	Patch<void*>(0x560D42, (void*)&CTimeCycle::m_fFogStart);
	Patch<void*>(0x5BBE7B, (void*)&CTimeCycle::m_fFogStart);
	Patch<void*>(0x55F61B, (void*)&CTimeCycle::m_fFarClip);
	Patch<void*>(0x560D0C, (void*)&CTimeCycle::m_fFarClip);
	Patch<void*>(0x5BBE65, (void*)&CTimeCycle::m_fFarClip);
	Patch<void*>(0x55F60F, (void*)&CTimeCycle::m_nPoleShadowStrength);
	Patch<void*>(0x5BBE52, (void*)&CTimeCycle::m_nPoleShadowStrength);
	Patch<void*>(0x55F603, (void*)&CTimeCycle::m_nLightShadowStrength);
	Patch<void*>(0x5BBE4C, (void*)&CTimeCycle::m_nLightShadowStrength);
	Patch<void*>(0x55F5F7, (void*)&CTimeCycle::m_nShadowStrength);
	Patch<void*>(0x5BBE3B, (void*)&CTimeCycle::m_nShadowStrength);
	Patch<void*>(0x55F5E4, (void*)&CTimeCycle::m_fSpriteBrightness);
	Patch<void*>(0x5BBE2E, (void*)&CTimeCycle::m_fSpriteBrightness);
	Patch<void*>(0x55F5D2, (void*)&CTimeCycle::m_fSpriteSize);
	Patch<void*>(0x5BBE19, (void*)&CTimeCycle::m_fSpriteSize);
	Patch<void*>(0x55F5C0, (void*)&CTimeCycle::m_fSunSize);
	Patch<void*>(0x5BBDFE, (void*)&CTimeCycle::m_fSunSize);
	Patch<void*>(0x55F5B5, (void*)&CTimeCycle::m_nSunCoronaBlue);
	Patch<void*>(0x5BBDE6, (void*)&CTimeCycle::m_nSunCoronaBlue);
	Patch<void*>(0x55F5A9, (void*)&CTimeCycle::m_nSunCoronaGreen);
	Patch<void*>(0x5BBDE0, (void*)&CTimeCycle::m_nSunCoronaGreen);
	Patch<void*>(0x55F59D, (void*)&CTimeCycle::m_nSunCoronaRed);
	Patch<void*>(0x5BBDDA, (void*)&CTimeCycle::m_nSunCoronaRed);
	Patch<void*>(0x55F591, (void*)&CTimeCycle::m_nSunCoreBlue);
	Patch<void*>(0x5BBDC7, (void*)&CTimeCycle::m_nSunCoreBlue);
	Patch<void*>(0x55F585, (void*)&CTimeCycle::m_nSunCoreGreen);
	Patch<void*>(0x5BBDBA, (void*)&CTimeCycle::m_nSunCoreGreen);
	Patch<void*>(0x55F579, (void*)&CTimeCycle::m_nSunCoreRed);
	Patch<void*>(0x5BBDAD, (void*)&CTimeCycle::m_nSunCoreRed);
	Patch<void*>(0x55F56D, (void*)&CTimeCycle::m_nSkyBottomBlue);
	Patch<void*>(0x560BCA, (void*)&CTimeCycle::m_nSkyBottomBlue);
	Patch<void*>(0x5BBDA0, (void*)&CTimeCycle::m_nSkyBottomBlue);
	Patch<void*>(0x55F561, (void*)&CTimeCycle::m_nSkyBottomGreen);
	Patch<void*>(0x560BA0, (void*)&CTimeCycle::m_nSkyBottomGreen);
	Patch<void*>(0x5BBD93, (void*)&CTimeCycle::m_nSkyBottomGreen);
	Patch<void*>(0x55F555, (void*)&CTimeCycle::m_nSkyBottomRed);
	Patch<void*>(0x560B6D, (void*)&CTimeCycle::m_nSkyBottomRed);
	Patch<void*>(0x5BBD86, (void*)&CTimeCycle::m_nSkyBottomRed);
	Patch<void*>(0x55F549, (void*)&CTimeCycle::m_nSkyTopBlue);
	Patch<void*>(0x560B47, (void*)&CTimeCycle::m_nSkyTopBlue);
	Patch<void*>(0x560FD8, (void*)&CTimeCycle::m_nSkyTopBlue);
	Patch<void*>(0x561197, (void*)&CTimeCycle::m_nSkyTopBlue);
	Patch<void*>(0x5BBD79, (void*)&CTimeCycle::m_nSkyTopBlue);
	Patch<void*>(0x55F53D, (void*)&CTimeCycle::m_nSkyTopGreen);
	Patch<void*>(0x560B19, (void*)&CTimeCycle::m_nSkyTopGreen);
	Patch<void*>(0x560FCE, (void*)&CTimeCycle::m_nSkyTopGreen);
	Patch<void*>(0x56118D, (void*)&CTimeCycle::m_nSkyTopGreen);
	Patch<void*>(0x5BBD6C, (void*)&CTimeCycle::m_nSkyTopGreen);
	Patch<void*>(0x55F531, (void*)&CTimeCycle::m_nSkyTopRed);
	Patch<void*>(0x560AEA, (void*)&CTimeCycle::m_nSkyTopRed);
	Patch<void*>(0x560FC4, (void*)&CTimeCycle::m_nSkyTopRed);
	Patch<void*>(0x561181, (void*)&CTimeCycle::m_nSkyTopRed);
	Patch<void*>(0x5BBD5F, (void*)&CTimeCycle::m_nSkyTopRed);
	Patch<void*>(0x55F51E, (void*)&CTimeCycle::m_nAmbientBlue_Obj);
	Patch<void*>(0x560CF0, (void*)&CTimeCycle::m_nAmbientBlue_Obj);
	Patch<void*>(0x5BBD52, (void*)&CTimeCycle::m_nAmbientBlue_Obj);
	Patch<void*>(0x55F50C, (void*)&CTimeCycle::m_nAmbientGreen_Obj);
	Patch<void*>(0x560CD5, (void*)&CTimeCycle::m_nAmbientGreen_Obj);
	Patch<void*>(0x5BBD45, (void*)&CTimeCycle::m_nAmbientGreen_Obj);
	Patch<void*>(0x55F4FA, (void*)&CTimeCycle::m_nAmbientRed_Obj);
	Patch<void*>(0x560CB5, (void*)&CTimeCycle::m_nAmbientRed_Obj);
	Patch<void*>(0x5BBD38, (void*)&CTimeCycle::m_nAmbientRed_Obj);
	Patch<void*>(0x55F4E8, (void*)&CTimeCycle::m_nAmbientBlue);
	Patch<void*>(0x560C9A, (void*)&CTimeCycle::m_nAmbientBlue);
	Patch<void*>(0x5BBD2B, (void*)&CTimeCycle::m_nAmbientBlue);
	Patch<void*>(0x55F4D6, (void*)&CTimeCycle::m_nAmbientGreen);
	Patch<void*>(0x560C7F, (void*)&CTimeCycle::m_nAmbientGreen);
	Patch<void*>(0x5BBD1E, (void*)&CTimeCycle::m_nAmbientGreen);
	Patch<void*>(0x55F4C5, (void*)&CTimeCycle::m_nAmbientRed);
	Patch<void*>(0x560C61, (void*)&CTimeCycle::m_nAmbientRed);
	Patch<void*>(0x5BBD11, (void*)&CTimeCycle::m_nAmbientRed);

	Patch<uchar*>(0x560572, timecycleHours + 0x0);
	Patch<uchar*>(0x56051E, timecycleHours + 0x1);
	Patch<uchar*>(0x560579, timecycleHours + 0x1);
	Patch<uchar*>(0x560543, timecycleHours + 0x2);

	Patch<uchar*>(0x5613AD, timecycleHorizon);
	Patch<uchar*>(0x5613B8, timecycleHorizon);

	InjectHook(0x560562, mod24, PATCH_JUMP);
	InjectHook(0x5605DA, mod24_1, PATCH_JUMP);
	InjectHook(0x561158, mod24_2, PATCH_JUMP);
	InjectHook(0x55FEC0, CTimeCycle::StartExtraColour, PATCH_JUMP);

#ifdef REPLACE
	// replace functions!
	InjectHook(0x55F4B0, &CColourSet::ctor, PATCH_JUMP);
	InjectHook(0x55F870, &CColourSet::Interpolate, PATCH_JUMP);
	InjectHook(0x5603D0, CTimeCycle::CalcColoursForPoint, PATCH_JUMP);
	InjectHook(0x5616E0, CTimeCycle::FindFarClipForCoors, PATCH_JUMP);
	InjectHook(0x561760, CTimeCycle::Update, PATCH_JUMP);
#endif
}

static std::wstring
ModuleDirectory(HMODULE module)
{
	wchar_t path[MAX_PATH];
	const DWORD length = GetModuleFileNameW(module, path, _countof(path));
	if(length == 0 || length >= _countof(path))
		return {};
	const std::wstring filename(path, length);
	return filename.substr(0, filename.find_last_of(L"\\") + 1);
}

static bool
Load24HourFile(const wchar_t *path, FILE *log, bool &found)
{
	FILE *file = _wfopen(path, L"rb");
	if(!file){
		if(errno != ENOENT && errno != ENOTDIR){
			found = true;
			if(log)
				fwprintf(log, L"Could not open \"%ls\" (error %d).\n", path, errno);
		}
		return false;
	}

	found = true;
	const auto result = CTimeCycle::Load24HourData(file);
	fclose(file);
	if(log){
		switch(result.status){
		case TimecycleDataResult::Loaded:
			fwprintf(log, L"Loaded timecyc_24h.dat from \"%ls\".\n", path);
			break;
		case TimecycleDataResult::StandardLayout:
			fwprintf(log, L"\"%ls\" uses the standard 8-slot timecycle layout (%u data rows). Expected 24 rows per weather.\n", path, result.rows);
			break;
		case TimecycleDataResult::InvalidRow:
			fwprintf(log, L"\"%ls\": line %u has an invalid format. Expected 52 numeric fields.\n", path, result.line);
			break;
		case TimecycleDataResult::WrongRowCount:
			fwprintf(log, L"\"%ls\": line %u: %ls. Found %u data rows, expected %u.\n",
				path, result.line, result.rows < NUMHOURS * NUMWEATHERS ? L"unexpected end of file" : L"unexpected additional data row",
				result.rows, static_cast<unsigned>(NUMHOURS * NUMWEATHERS));
			break;
		case TimecycleDataResult::ReadError:
			fwprintf(log, L"\"%ls\": read error at line %u.\n", path, result.line);
			break;
		}
	}
	return result.status == TimecycleDataResult::Loaded;
}

static std::wstring
ModLoaderTimecyclePath()
{
	HMODULE plugin;
	if(!GetModuleHandleExW(0, L"timecycle24.dll", &plugin))
		return {};

	using GetTimecycle24Path = BOOL (*)(wchar_t *, size_t);
	const auto getPath = reinterpret_cast<GetTimecycle24Path>(
		GetProcAddress(plugin, "GetTimecycle24Path"));
	wchar_t path[2 * MAX_PATH];
	const bool selected = getPath && getPath(path, _countof(path));
	FreeLibrary(plugin);
	return selected ? path : L"";
}

static FILE *
OpenDiagnosticLog(const std::wstring &moduleDir)
{
	if(moduleDir.empty())
		return nullptr;

	const std::wstring ini = moduleDir + L"timecycle24.ini";
	wchar_t setting[8];
	GetPrivateProfileStringW(L"Diagnostics", L"Logging", L"0", setting, _countof(setting), ini.c_str());
	if(wcscmp(setting, L"1") != 0)
		return nullptr;

	return _wfopen((moduleDir + L"timecycle24.log").c_str(), L"w, ccs=UTF-8");
}

static bool
Load24HourCycle()
{
	const std::wstring moduleDir = ModuleDirectory(dllModule);
	const std::unique_ptr<FILE, decltype(&fclose)> log(OpenDiagnosticLog(moduleDir), &fclose);
	bool found = false;
	const auto loadIn = [&](const std::wstring &directory){
		return !directory.empty() && Load24HourFile((directory + L"timecyc_24h.dat").c_str(), log.get(), found);
	};

	const std::wstring selected = ModLoaderTimecyclePath();
	if(!selected.empty() && Load24HourFile(selected.c_str(), log.get(), found))
		return true;

	if(!moduleDir.empty() && (loadIn(moduleDir) || loadIn(moduleDir + L"data\\")))
		return true;

	// Also allow a mod layout with scripts\timecycle24.asi and data\timecyc_24h.dat.
	const size_t parent = moduleDir.find_last_of(L'\\', moduleDir.size() - 2);
	if(parent != std::wstring::npos && _wcsicmp(moduleDir.c_str() + parent + 1, L"scripts\\") == 0){
		const std::wstring modDir = moduleDir.substr(0, parent + 1);
		if(loadIn(modDir) || loadIn(modDir + L"data\\"))
			return true;
	}

	const std::wstring gameDir = ModuleDirectory(nullptr);
	if(!gameDir.empty() && loadIn(gameDir + L"data\\"))
		return true;

	if(log)
		fwprintf(log.get(), L"%ls. Falling back to timecyc.dat.\n",
			found ? L"No usable timecyc_24h.dat" : L"timecyc_24h.dat not found");
	return false;
}

static void __declspec(naked)
InitialiseOriginalCycle()
{
	_asm{
		sub esp, 0E0h
		push 0x5BBAC6
		retn
	}
}

static void
InitialiseCycle()
{
	// Reloads of timecyc.dat leave a loaded 24-hour table in use.
	static const bool use24Hours = Load24HourCycle();
	if(!use24Hours){
		InitialiseOriginalCycle();
		return;
	}

	static const bool patched = (Patch24HourCycle(), true);
	CTimeCycle::ResetAfterLoad();
}

BOOL WINAPI
DllMain(HINSTANCE hInst, DWORD reason, LPVOID)
{
	if(reason == DLL_PROCESS_ATTACH){
		// TODO: is this correct?
		if(*(DWORD*)DynBaseAddress(0x82457C) != 0x94BF &&
		   *(DWORD*)DynBaseAddress(0x8245BC) == 0x94BF)
			return FALSE;
		dllModule = hInst;
		// The original prologue is replayed by InitialiseOriginalCycle.
		const unsigned char prologue[] = {0x81, 0xEC, 0xE0, 0x00, 0x00, 0x00};
		if(memcmp(reinterpret_cast<const void*>(0x5BBAC0), prologue, sizeof(prologue)) != 0)
			return FALSE;
		InjectHook(0x5BBAC0, InitialiseCycle, PATCH_JUMP);
	}
	return TRUE;
}
