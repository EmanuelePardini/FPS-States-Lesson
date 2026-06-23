// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "MyPlayerState.h"
#include "GameFramework/GameState.h"
#include "MyGameState.generated.h"

/**
 * 
 */
UCLASS()
class FPS_API AMyGameState : public AGameStateBase
{
	GENERATED_BODY()
private:
	UPROPERTY()
	bool MatchInProgress = false;
	UPROPERTY()
	float RemainingTime = 0.f;
	
	public:
	FORCEINLINE bool IsMatchInProgress() {return MatchInProgress;}
	FORCEINLINE float GetRemainingTime() {return RemainingTime;}
	
	void ResetRemainingTime(float Duration);
	void UpdateRemainingTime(float DeltaTime);
	AMyPlayerState* GetWinner();
	void StartMatch();
	void StopMatch();
	// protected:
	// virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProperties) const override;
	//
	// UFUNCTION()
	// void OnRep_MatchInProgress();
};
