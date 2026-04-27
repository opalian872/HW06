// Fill out your copyright notice in the Description page of Project Settings.


#include "SpawnRandTpActor.h"
#include "SpawnActor.h"

FVector ASpawnRandTpActor::GetRandomTeleportLocation() const
{
	if (!SpawnActor)
	{
		return Super::GetRandomTeleportLocation();
	}
	return SpawnActor->GetRandomPointInVolume();
}
