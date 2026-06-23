// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerState.h"
#include "MyPlayerState.generated.h"

/**
 * 
 */
UCLASS()
class FPS_API AMyPlayerState : public APlayerState
{
	GENERATED_BODY()
	private:
	UPROPERTY()
	int32 Kills = 0;
	UPROPERTY()
	int32 Deaths = 0;
	
	public:
	void AddKill();
	void AddDeath();
	int32 GetKills();
	int32 GetDeaths();
};
