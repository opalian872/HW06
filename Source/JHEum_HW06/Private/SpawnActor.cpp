// Fill out your copyright notice in the Description page of Project Settings.


#include "SpawnActor.h"
#include "Components/BoxComponent.h"
#include "DrawDebugHelpers.h"
#include "Engine/World.h"

// Sets default values
ASpawnActor::ASpawnActor()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;

	SpawnVolume = CreateDefaultSubobject<UBoxComponent>(TEXT("SpawnVolume"));
	RootComponent = SpawnVolume;

	SpawnVolume->SetBoxExtent(FVector(1000.f, 1000.f, 300.f));
	SpawnVolume->SetCollisionEnabled(ECollisionEnabled::NoCollision);


}

// Called when the game starts or when spawned
void ASpawnActor::BeginPlay()
{
	Super::BeginPlay();
	
	if (bSpawnOnBeginPlay)
	{
		SpawnActors();
	}
}

void ASpawnActor::OnConstruction(const FTransform& Transform)
{
	Super::OnConstruction(Transform);
	FixRotation();
}

#if WITH_EDITOR
void ASpawnActor::PostEditMove(bool bFinished)
{
	Super::PostEditMove(bFinished);
	FixRotation();
}
#endif

void ASpawnActor::FixRotation()
{
	FRotator CurrentRotation = GetActorRotation();

	if (!FMath::IsNearlyZero(CurrentRotation.Pitch) || !FMath::IsNearlyZero(CurrentRotation.Roll))
	{
		SetActorRotation(FRotator(0.f, CurrentRotation.Yaw, 0.f));
	}
}
FVector ASpawnActor::GetRandomPointInVolume() const
{
	const FVector Extent = SpawnVolume->GetScaledBoxExtent();

	const FVector LocalPoint(
		FMath::FRandRange(-Extent.X, Extent.X),
		FMath::FRandRange(-Extent.Y, Extent.Y),
		FMath::FRandRange(-Extent.Z, Extent.Z));

	// 로컬 좌표를 월드 좌표로 변환
	// 스포너가 회전되어 있어도 그 회전을 반영함
	return SpawnVolume->GetComponentTransform().TransformPosition(LocalPoint);
}

void ASpawnActor::SpawnSingleActor(const FSpawnEntry& Entry)
{
	if (!Entry.ActorClass)
	{
		return;
	}

	UWorld* World = GetWorld();
	if (!World)
	{
		return;
	}

	const FVector SpawnLocation = GetRandomPointInVolume();

	FRotator SpawnRotation = FRotator::ZeroRotator;

	if (Entry.bRandomYaw)
	{
		SpawnRotation.Yaw = FMath::FRandRange(0.f, 360.f);
	}

	FActorSpawnParameters Params;
	Params.Owner = this;
	Params.SpawnCollisionHandlingOverride =
		ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButDontSpawnIfColliding;

	AActor* SpawnedActor = World->SpawnActor<AActor>(
		Entry.ActorClass,
		SpawnLocation,
		SpawnRotation,
		Params
	);	
}

void ASpawnActor::SpawnActors()
{
	for (const FSpawnEntry& Entry : SpawnEntries)
	{
		for (int32 i = 0; i < Entry.SpawnCount; ++i)
		{
			SpawnSingleActor(Entry);
		}
	}
}
