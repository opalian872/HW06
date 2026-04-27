// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "SpawnActor.generated.h"

class UBoxComponent;

USTRUCT(BlueprintType)
struct FSpawnEntry
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Spawn")
	TSubclassOf<AActor> ActorClass;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Spawn", meta = (ClampMin = "1"))
	int32 SpawnCount = 1;

	// 이 항목이 true면 Yaw를 랜덤하게 줌
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Spawn")
	bool bRandomYaw = false;
};

UCLASS()
class JHEUM_HW06_API ASpawnActor : public AActor
{
	GENERATED_BODY()
	
public:	
	ASpawnActor();


protected:
	virtual void BeginPlay() override;	
	virtual void OnConstruction(const FTransform& Transform) override;
#if WITH_EDITOR
	virtual void PostEditMove(bool bFinished) override;
#endif
public:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Spawner")
	TObjectPtr<UBoxComponent> SpawnVolume;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Spawner")
	TArray<FSpawnEntry> SpawnEntries;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Spawner")
	bool bSpawnOnBeginPlay = true;

	// 에디터 버튼으로도 실행 가능
	UFUNCTION(CallInEditor, Category = "Spawner")
	void SpawnActors();

	FVector GetRandomPointInVolume() const;

private:
	
	void SpawnSingleActor(const FSpawnEntry& Entry);

	void FixRotation();
};
