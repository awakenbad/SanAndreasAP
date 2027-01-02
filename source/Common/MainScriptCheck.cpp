#include "MainScriptCheck.h"
#include <CFileMgr.h>
#include <windows.h>
#include <cstdint>
#include <cstdio>
#include <filesystem>

namespace
{
	using OpenFileFn = FILESTREAM(__cdecl*)(const char*, const char*);

	// Following this call because modloader can swap main.scm
	constexpr uintptr_t OPEN_MAIN_SCM_CALL_SITE = 0x468EC9;
	constexpr int CALL_SIZE = 5;

	constexpr uint32_t MAIN_SCRIPT_SIZE_10US = 194146;

	constexpr uint32_t NEXT_SEGMENT_FIELD = 3;
	constexpr uint32_t MAIN_SIZE_FIELD = 8;

	FILESTREAM openMainScript()
	{
		char gamePath[MAX_PATH]{};
		if (GetModuleFileNameA(nullptr, gamePath, MAX_PATH) == 0) return 0;

		std::string path = (std::filesystem::path(gamePath).parent_path() / "data" / "script" / "main.scm").string();

		int offset = *reinterpret_cast<int*>(OPEN_MAIN_SCM_CALL_SITE + 1);
		auto openFile = reinterpret_cast<OpenFileFn>(OPEN_MAIN_SCM_CALL_SITE + CALL_SIZE + offset);
		return openFile(path.c_str(), "rb");
	}

	uint32_t readAt(FILESTREAM t_file, uint32_t t_offset)
	{
		uint32_t value = 0;
		CFileMgr::Seek(t_file, t_offset, SEEK_SET);
		if (CFileMgr::Read(t_file, reinterpret_cast<char*>(&value), sizeof(value)) != sizeof(value)) return 0;
		return value;
	}

	bool detectWrongVersion()
	{
		FILESTREAM file = openMainScript();
		if (!file) return false;

		uint32_t objectSegment = readAt(file, NEXT_SEGMENT_FIELD);
		uint32_t missionSegment = readAt(file, objectSegment + NEXT_SEGMENT_FIELD);
		uint32_t size = readAt(file, missionSegment + MAIN_SIZE_FIELD);
		CFileMgr::CloseFile(file);

		return size != 0 && size != MAIN_SCRIPT_SIZE_10US;
	}
}

bool MainScriptCheck::isWrongVersion()
{
	static const bool wrong = detectWrongVersion();
	return wrong;
}
