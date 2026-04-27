// Fill out your copyright notice in the Description page of Project Settings.


#include "SpawnMovingActor.h"


// Sets default values
ASpawnMovingActor::ASpawnMovingActor()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	SceneRoot = CreateDefaultSubobject<USceneComponent>(TEXT("SceneRoot"));
	SetRootComponent(SceneRoot);

	StaticMeshComp = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMesh"));
	StaticMeshComp->SetupAttachment(SceneRoot);
	MoveSpeed = 100.f;
	MaxRange = 500.f;
}

// Called when the game starts or when spawned
void ASpawnMovingActor::BeginPlay()
{
	Super::BeginPlay();
	StartLocation = GetActorLocation();
	int32 RandomXYZ = FMath::RandRange(0, 2);
	switch (RandomXYZ)
	{
	case 0:
		if (FMath::RandBool())
		{
			RealMoveVector = FVector(MoveSpeed, 0.f, 0.f);
			Destination = StartLocation + MaxRange * FVector(1.f, 0.f, 0.f);
			break;
		}
		RealMoveVector = FVector(-MoveSpeed, 0.f, 0.f);
		Destination = StartLocation + MaxRange * FVector(-1.f, 0.f, 0.f);
		break;
		
		
	case 1:
		if (FMath::RandBool())
		{
			RealMoveVector = FVector(0.f, MoveSpeed, 0.f);
			Destination = StartLocation + MaxRange * FVector(0.f, 1.f, 0.f);
			break;
		}
		RealMoveVector = FVector(0.f, -MoveSpeed, 0.f);
		Destination = StartLocation + MaxRange * FVector(0.f, -1.f, 0.f);
		break;
	case 2:
		RealMoveVector = FVector(0.f, 0.f, MoveSpeed);
		Destination = StartLocation + MaxRange * FVector(0.f, 0.f, 1.f);
		break;
	default:
		break;
	}
	TargetLocation = Destination;
}

// Called every frame
void ASpawnMovingActor::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	float Distance = FVector::Dist(TargetLocation, GetActorLocation());
	float StepDistance = MoveSpeed * DeltaTime;
	if (Distance <= StepDistance)
	{
		UE_LOG(LogTemp, Warning, TEXT("Reached Target at %s"), *GetActorLocation().ToString());
		SetActorLocation(TargetLocation);
		ReverseMovement();
		return;
	}
	AddActorWorldOffset(RealMoveVector * DeltaTime);
}

void ASpawnMovingActor::ReverseMovement()
{
	RealMoveVector *= -1.f;
	if (TargetLocation.Equals(Destination, 1.0f))
	{
		TargetLocation = StartLocation;
	}
	else
	{
		TargetLocation = Destination;
	}
}
