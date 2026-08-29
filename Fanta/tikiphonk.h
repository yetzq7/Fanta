#pragma once
#include "framework.h"
#include "Funcs.h"
#include "aura.h"

namespace Tick {
	
	inline void (*TickFlush_OG)(UNetDriver* Driver, float DeltaSeconds);
	inline void TickFlush(UNetDriver* Driver, float DeltaSeconds)
	{
		if (Driver->ReplicationDriver)
		{
			Funcs::ServerReplicateActors(Driver->ReplicationDriver, DeltaSeconds);
		}

		return TickFlush_OG(Driver, DeltaSeconds);
	}

	//inline void (*TickFlush_OG)(UNetDriver* Driver, float DeltaSeconds);
	//inline void TickFlush(UNetDriver* Driver, float DeltaSeconds)
	//{
	//	ServerReplicateActors(Driver->ReplicationDriver, DeltaSeconds);
	//	return TickFlush_OG(Driver, DeltaSeconds);
	//}

	inline float GetMaxTickRate()
	{
		return FantaConfig::Tickrate;
	}

	void Hooks() 
	{
		MH_CreateHook((LPVOID)(ImageBase + Addresses::TickFlush), TickFlush, (LPVOID*)&TickFlush_OG);
		MH_CreateHook((LPVOID)(ImageBase + Addresses::GetMaxTickRate), GetMaxTickRate, nullptr);
	}
}