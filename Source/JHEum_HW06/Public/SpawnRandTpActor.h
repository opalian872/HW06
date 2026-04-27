// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "RandTpActor.h"
#include "SpawnRandTpActor.generated.h"

/**
 * 
 */
UCLASS()
class JHEUM_HW06_API ASpawnRandTpActor : public ARandTpActor
{
	GENERATED_BODY()

protected:
	virtual FVector GetRandomTeleportLocation() const override;

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Teleport")
	class ASpawnActor* SpawnActor;
};

