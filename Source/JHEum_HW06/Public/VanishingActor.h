// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "VanishingActor.generated.h"

DECLARE_LOG_CATEGORY_EXTERN(LogVanishing, Warning, All);

UCLASS()
class JHEUM_HW06_API AVanishingActor : public AActor
{
	GENERATED_BODY()
	
public:	
	AVanishingActor();

	virtual void Tick(float DeltaTime) override;

	void VanishReappear();

protected:
	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason);
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Item|Components")
	USceneComponent* SceneRoot;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Item|Components")
	UStaticMeshComponent* StaticMeshComp;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Item|Properties")
	float VanishTime;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Item|Properties")
	float ReappearTime;
	
	bool bCanVanish;

	FTimerHandle MyTimerHandle;


};
