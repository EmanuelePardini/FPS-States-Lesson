// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "MyPlayerState.h"
#include "GameFramework/GameModeBase.h"
#include "FPSGameMode.generated.h"

UCLASS(minimalapi)
class AFPSGameMode : public AGameModeBase
{
	GENERATED_BODY()

public:
	AFPSGameMode();
	void OnPlayerKill(AController* Killer, AController* Victim);
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Match")
	int32 KillLimit = 10;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Match")
	float MatchDuration = 180.f;
	
	protected:
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;
	
private:

	void CheckWinCondition(AMyPlayerState* PS);
	void EndMatch(AMyPlayerState* PS);
	
};



