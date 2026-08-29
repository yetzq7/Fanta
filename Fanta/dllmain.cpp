// dllmain.cpp : Defines the entry point for the DLL application.
#include "pch.h"
#include "framework.h"
#include "Gamemode.h"
#include "aura.h"
#include "tikiphonk.h"
#include "Misc.h"
#include "Addresses.h"

void Main() {
	AllocConsole();
	FILE* f = nullptr;
	freopen_s(&f, "CONOUT$", "w+", stdout);
	SetConsoleTitleA("Fanta | Loading..");
	MH_Initialize();
	Sleep(5000);

	Gamemode::Hooks();
	Tick::Hooks();
	Misc::Hooks();
	
	MH_EnableHook(MH_ALL_HOOKS);
	*(bool*)(ImageBase + Addresses::GIsClient) = false;

	UEngine::GetEngine()->GameViewport->World->OwningGameInstance->LocalPlayers.Remove(0);

	// same goes for here
	if (FantaConfig::CreativeTestingSigma)
	{
		UKismetSystemLibrary::ExecuteConsoleCommand(UWorld::GetWorld(), L"open NoApollo_Terrain", nullptr);
	}
	else {
		UKismetSystemLibrary::ExecuteConsoleCommand(UWorld::GetWorld(), L"open Apollo_Terrain", nullptr);
	}
}

// properproper 100% jew israel
void ReturnHook()
{
	for (auto Offset : Addresses::NullFuncs)
		Hook(ImageBase + Offset, ReturnHook, nullptr);
}

BOOL APIENTRY DllMain(HMODULE hModule,
	DWORD  ul_reason_for_call,
	LPVOID lpReserved
)
{
	switch (ul_reason_for_call)
	{
	case DLL_PROCESS_ATTACH:
		//std::thread bc void so yea jew israel
		std::thread(Main).detach();
		break;
	}
	return TRUE;
}