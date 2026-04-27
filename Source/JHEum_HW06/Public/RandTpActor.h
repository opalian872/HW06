// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "RandTpActor.generated.h"

DECLARE_LOG_CATEGORY_EXTERN(LogTp, Warning, All);

UCLASS()
class JHEUM_HW06_API ARandTpActor : public AActor
{
	GENERATED_BODY()
	
public:		
	ARandTpActor();
	virtual void Tick(float DeltaTime) override;
	void Teleport();

protected:
	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

	virtual FVector GetRandomTeleportLocation() const;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Item|Components")
	USceneComponent* SceneRoot;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Item|Components")
	UStaticMeshComponent* StaticMeshComp;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Item|Properties")
	float TpTime;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Item|Properties")
	FVector DefaultHalfRadius;

	FTimerHandle MyTimerHandle;

};
