// Fill out your copyright notice in the Description page of Project Settings.


#include "MyGameState.h"

#include "GeometryCollection/GeometryCollectionParticlesData.h"
//#include "Net/UnrealNetwork.h"

// void AMyGameState::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProperties) const
// {
// 	Super::GetLifetimeReplicatedProps(OutLifetimeProperties);
// 	
// 	DOREPLIFETIME(AMyGameState, RemainingTime);
// 	DOREPLIFETIME(AMyGameState, MatchInProgress);
// }
//
// void AMyGameState::OnRep_MatchInProgress()
// {
// 	if (GEngine && MatchInProgress)
// 		GEngine->AddOnScreenDebugMessage(-1, 15.0f, FColor::Red, "MatchInProgress");
// 	else GEngine->AddOnScreenDebugMessage(-1, 15.0f, FColor::Red, "MatchEnded");
// }

void AMyGameState::ResetRemainingTime(float Duration)
{
	RemainingTime = Duration;
}

void AMyGameState::UpdateRemainingTime(float DeltaTime)
{
	RemainingTime = FMath::Max(0.f, RemainingTime - DeltaTime);
}

AMyPlayerState* AMyGameState::GetWinner()
{
	AMyPlayerState* Winner = nullptr;
	
	for (APlayerState* PS : PlayerArray)
	{
		AMyPlayerState* MPS = Cast<AMyPlayerState>(PS);
		if (!MPS) continue;
		if (!Winner || MPS->GetKills() > Winner->GetKills())
		{
			Winner = MPS;
		}
	}
	
	return Winner;
}

void AMyGameState::StartMatch()
{
	MatchInProgress = true;
}

void AMyGameState::StopMatch()
{
	MatchInProgress = false;
}
