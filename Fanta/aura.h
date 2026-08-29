#pragma once

class FantaConfig
{
public:
	constexpr static int Tickrate = 120;
	constexpr static int PlayersNeededToStartMatch = 1;
	constexpr static int WarmupStartTime = 50.f;
	constexpr static int FantaPort = 7777;

	constexpr static bool bShowdownSolo = false;

	// ofc it dosent work but its there!! (terrain and playlist) :>
	constexpr static bool CreativeTestingSigma = false;
};