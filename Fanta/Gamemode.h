#pragma once 
#include "framework.h"
#include "Funcs.h"
#include "aura.h"
#include "Addresses.h"
namespace Gamemode {
	inline bool (*ReadyToStartMatchOG)(AFortGameModeAthena* GameMode);
	inline bool ReadyToStartMatch(AFortGameModeAthena* GameMode)
	{
		static bool bInitPlaylist = false;
		auto GameState = (AFortGameStateAthena*)GameMode->GameState;
		if (!GameState || !GameState->MapInfo) return false;
		if (!bInitPlaylist)
		{
			SetConsoleTitleA("Fanta | Loading Playlist");
			static UFortPlaylistAthena* Playlist = nullptr;
			// not properium but easier for me bc gay
			if (FantaConfig::bShowdownSolo)
			{
				Playlist = UObject::FindObject<UFortPlaylistAthena>("FortPlaylistAthena Playlist_ShowdownAlt_Solo.Playlist_ShowdownAlt_Solo");
			}
			else if (FantaConfig::CreativeTestingSigma)
			{
				Playlist = UObject::FindObject<UFortPlaylistAthena>("FortPlaylistAthena Playlist_PlaygroundV2.Playlist_PlaygroundV2");
			}
			else
			{
				Playlist = UObject::FindObject<UFortPlaylistAthena>("FortPlaylistAthena Playlist_DefaultSolo.Playlist_DefaultSolo");
			}
				//Playlist = StaticLoadObject<UFortPlaylistAthena>(FantaConfig::Playlist); dk how to def static so yea

			GameState->CurrentPlaylistInfo.BasePlaylist = Playlist;
			GameState->CurrentPlaylistInfo.OverridePlaylist = Playlist;
			GameState->CurrentPlaylistInfo.PlaylistReplicationKey++;
			GameState->CurrentPlaylistInfo.MarkArrayDirty();

			GameState->WarmupCountdownStartTime = FantaConfig::WarmupStartTime;

			GameMode->CurrentPlaylistId = Playlist->PlaylistId;
			GameMode->CurrentPlaylistName = Playlist->PlaylistName;

			GameState->CurrentPlaylistId = Playlist->PlaylistId;

			GameState->AirCraftBehavior = Playlist->AirCraftBehavior;

			GameMode->WarmupRequiredPlayerCount = FantaConfig::PlayersNeededToStartMatch;

			bInitPlaylist = true;
		}

		static bool bBeaconGoBoom = false;
		if (bBeaconGoBoom == false) {
			auto BeaconHost = SpawnActor<AFortOnlineBeaconHost>(FVector{ 0, 0, 0 });
			BeaconHost->ListenPort = FantaConfig::FantaPort;
			InitHost(BeaconHost);
			PauseBeaconRequests(BeaconHost, false);
			UWorld* CurrentWorld = UWorld::GetWorld();
			CurrentWorld->NetDriver = BeaconHost->NetDriver;
			CurrentWorld->NetDriver->World = CurrentWorld;
			CurrentWorld->NetDriver->NetDriverName = UKismetStringLibrary::Conv_StringToName(L"GameNetDriver");
			FURL NetURL{};
			NetURL.Port = FantaConfig::FantaPort;
			FString ListenError;
			if (InitListen(CurrentWorld->NetDriver, CurrentWorld, NetURL, true, ListenError) == false) {
				std::cout << "ragebait";
				return false;
			}
			SetWorld(CurrentWorld->NetDriver, CurrentWorld);
			for (int LevelIndex = 0; LevelIndex < CurrentWorld->LevelCollections.Num(); LevelIndex++)
				CurrentWorld->LevelCollections[LevelIndex].NetDriver = CurrentWorld->NetDriver;
			GameMode->bWorldIsReady = true;
			GameState->OnRep_CurrentPlaylistInfo();
			GameState->OnRep_CurrentPlaylistId();
			bBeaconGoBoom = true;
		}

		if (bBeaconGoBoom)
		{
			SetConsoleTitleA("Fanta | Gameserver is ready!");
		}

		return GameMode->AlivePlayers.Num() > 0;
	}

	namespace Pwn {

		inline APawn* SpawnDefaultPawnFor(AFortGameModeAthena* GameMode, AFortPlayerControllerAthena* PC, AActor* StartSpot)
		{
			if (!GameMode || !PC || !StartSpot)
				return nullptr;

			return GameMode->SpawnDefaultPawnAtTransform(PC, StartSpot->GetTransform());
		}
	}

	inline void Hooks()
	{
		MH_CreateHook((LPVOID)(ImageBase + Addresses::ReadyToStartMatch), ReadyToStartMatch, (LPVOID*)&ReadyToStartMatchOG);
		MH_CreateHook((LPVOID)(ImageBase + Addresses::SpawnDefaultPawnFor), Pwn::SpawnDefaultPawnFor, nullptr);
	}
}