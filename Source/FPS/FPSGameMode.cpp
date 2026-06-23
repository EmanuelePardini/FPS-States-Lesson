// Copyright Epic Games, Inc. All Rights Reserved.

#include "FPSGameMode.h"

#include "BoneProxy.h"
#include "FPSCharacter.h"
#include "MyGameState.h"
#include "UObject/ConstructorHelpers.h"

AFPSGameMode::AFPSGameMode()
	: Super()
{
	// set default pawn class to our Blueprinted character
	PlayerStateClass = AMyPlayerState::StaticClass();
	GameStateClass = AMyGameState::StaticClass();
	static ConstructorHelpers::FClassFinder<APawn> PlayerPawnClassFinder(TEXT("/Game/FirstPerson/Blueprints/BP_FirstPersonCharacter"));
	DefaultPawnClass = PlayerPawnClassFinder.Class;
}

void AFPSGameMode::BeginPlay()
{
	Super::BeginPlay();
	if (AMyGameState* GS = GetGameState<AMyGameState>())
	{
		GS->ResetRemainingTime(MatchDuration);
		GS->StartMatch();
	}
}

void AFPSGameMode::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	if (AMyGameState* GS = GetGameState<AMyGameState>())
	{
		if (!GS || !GS->IsMatchInProgress()) return;
		
		GS->UpdateRemainingTime(DeltaSeconds);
		if (GS->GetRemainingTime() <= 0.0f)
		{
			
			EndMatch(GS->GetWinner());
		}
		
	}
}

void AFPSGameMode::OnPlayerKill(AController* Killer, AController* Victim)
{
	if (AMyGameState* GS = GetGameState<AMyGameState>())
	{
		if (!GS || !GS->IsMatchInProgress()) return;
		
		if (Killer == Victim) return;
		
		if (AMyPlayerState* KillerPS =  Killer->GetPlayerState<AMyPlayerState>())
		{
			KillerPS->AddKill();
			CheckWinCondition(KillerPS);
		}
		if (AMyPlayerState* VictimPS =  Victim->GetPlayerState<AMyPlayerState>())
		{
			VictimPS->AddDeath();
		}
	}
}

void AFPSGameMode::CheckWinCondition(AMyPlayerState* PS)
{
	if (!PS) return;
	if (PS->GetKills() >= KillLimit)
		EndMatch(PS);
}

void AFPSGameMode::EndMatch(AMyPlayerState* PS)
{
	if (AMyGameState* GS = GetGameState<AMyGameState>())
	{
		if (!GS || !GS->IsMatchInProgress()) return;
		{
			GS->StopMatch();
			GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Red, TEXT("Match End"));
		}
	}
}
