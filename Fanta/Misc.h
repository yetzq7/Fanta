#pragma once
#include "framework.h"
#include "Addresses.h"
#include "Funcs.h"
namespace Misc {

	int (*GetNetMode_OG)(void*);

	int GetNetMode(void* a1)
	{
		return GetNetMode_OG(a1);
	}

	static inline void (*KickPlayerOG)(AGameSession*, AController*);
	static void KickPlayer(AGameSession*, AController*) {
		return;
	}
	void (*DispatchRequestOG)(__int64 a1, unsigned __int64* a2, int a3);
	void DispatchRequest(__int64 a1, unsigned __int64* a2, int a3)
	{
		return DispatchRequestOG(a1, a2, 3);
	}
	
	static int ReturnTrue()
	{
		return 1;
	}
	static void ReturnHook()
	{}

	void Hooks()
	{
		MH_CreateHook((LPVOID)(ImageBase + Addresses::KickPlayer), KickPlayer, (LPVOID*)&KickPlayerOG);
		MH_CreateHook((LPVOID)(ImageBase + Addresses::DispatchRequest), DispatchRequest, (LPVOID*)&DispatchRequestOG);
		//MH_CreateHook((LPVOID)(ImageBase + Yetz::TickFlush), Yetz::TickFlush, (LPVOID*)&TickFlushOG);
		//MH_CreateHook((LPVOID)(ImageBase + Yetz::GetMaxTickRate), Tick::GetMaxTickRate, nullptr);
		MH_CreateHook((LPVOID)(ImageBase + Addresses::GetNetMode), GetNetMode, (LPVOID*)&GetNetMode_OG);
	}

}

	
	