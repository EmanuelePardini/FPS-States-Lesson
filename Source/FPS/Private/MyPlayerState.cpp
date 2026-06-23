// Fill out your copyright notice in the Description page of Project Settings.


#include "MyPlayerState.h"

void AMyPlayerState::AddKill()
{
	Kills++;
	SetScore(GetScore() + 100.f);
	
	if(GEngine) GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Green, FString::FromInt(Kills));
	//if(GEngine) GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Green, FString::Printf(TEXT("%f", GetScore())));
}

void AMyPlayerState::AddDeath()
{
	Deaths++;
	if(GEngine) GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Red, FString::FromInt(Deaths));
}

int32 AMyPlayerState::GetKills()
{
	return Kills;
}

int32 AMyPlayerState::GetDeaths()
{
	return Deaths;
}