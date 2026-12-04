workspace "timecycle24"
	configurations { "Release", "Debug" }
	architecture "x86"
	location "build"

	filter "configurations:Debug"
		defines { "DEBUG" }
		symbols "On"

	filter "configurations:Release"
		defines { "NDEBUG" }
		optimize "On"
		flags { "StaticRuntime" }

	filter {}

project "timecycle24"
	kind "SharedLib"
	language "C++"
	files { "src/*.*" }
	includedirs { "src", os.getenv("RWSDK36") }
	targetdir "bin/%{cfg.buildcfg}"
	targetextension ".asi"
	postbuildcommands { [[copy /Y "$(ProjectDir)..\timecycle24.ini" "$(TargetDir)timecycle24.ini"]] }
	characterset "MBCS"

project "timecycle24-modloader"
	kind "SharedLib"
	language "C++"
	files { "modloader/*.*" }
	targetdir "bin/%{cfg.buildcfg}"
	targetname "timecycle24"
	postbuildcommands { [[copy /Y "$(ProjectDir)..\modloader\timecycle24.md" "$(TargetDir)timecycle24.md"]] }
