#include <windows.h>
#include <string.h>
#include <wchar.h>

#include "modloader.h"

static SRWLOCK pathLock = SRWLOCK_INIT;
static wchar_t selectedPath[2 * MAX_PATH];

static int
GetBehaviour(modloader_plugin_t *, modloader_file_t *file)
{
	if((file->flags & MODLOADER_FF_IS_DIRECTORY) ||
	   _stricmp(file->buffer + file->pos_filename, "timecyc_24h.dat") != 0)
		return MODLOADER_BEHAVIOUR_NO;

	// A single behaviour lets Mod Loader select one replacement by profile and priority.
	file->behaviour = 1;
	return MODLOADER_BEHAVIOUR_YES;
}

static int
InstallFile(modloader_plugin_t *plugin, const modloader_file_t *file)
{
	wchar_t path[_countof(selectedPath)];
	const int rootLength = MultiByteToWideChar(CP_ACP, 0, plugin->loader->gamepath,
		-1, path, _countof(path));
	if(rootLength == 0 || !MultiByteToWideChar(CP_ACP, 0, file->buffer, -1,
		path + rootLength - 1, _countof(path) - rootLength + 1))
		return 1;

	AcquireSRWLockExclusive(&pathLock);
	wcscpy_s(selectedPath, path);
	ReleaseSRWLockExclusive(&pathLock);
	return 0;
}

static int
ClearSelection()
{
	AcquireSRWLockExclusive(&pathLock);
	selectedPath[0] = L'\0';
	ReleaseSRWLockExclusive(&pathLock);
	return 0;
}

extern "C" __declspec(dllexport) void
GetLoaderVersion(uint8_t *major, uint8_t *minor, uint8_t *revision)
{
	*major = MODLOADER_VERSION_MAJOR;
	*minor = MODLOADER_VERSION_MINOR;
	*revision = MODLOADER_VERSION_REVISION;
}

extern "C" __declspec(dllexport) void
GetPluginData(modloader_plugin_t *plugin)
{
	static const char *extensions[] = {"dat"};
	plugin->extable = extensions;
	plugin->extable_len = _countof(extensions);
	plugin->GetVersion = [](modloader_plugin_t *) { return "1.0"; };
	plugin->GetAuthor = [](modloader_plugin_t *) { return "shchpln"; };
	plugin->GetBehaviour = GetBehaviour;
	plugin->InstallFile = InstallFile;
	plugin->ReinstallFile = InstallFile;
	plugin->UninstallFile = [](modloader_plugin_t *, const modloader_file_t *) { return ClearSelection(); };
	plugin->OnShutdown = [](modloader_plugin_t *) { return ClearSelection(); };
}

extern "C" __declspec(dllexport) BOOL
GetTimecycle24Path(wchar_t *path, size_t capacity)
{
	AcquireSRWLockShared(&pathLock);
	const size_t length = wcslen(selectedPath);
	const bool copied = length != 0 && length < capacity;
	if(copied)
		wmemcpy(path, selectedPath, length + 1);
	ReleaseSRWLockShared(&pathLock);
	return copied;
}
