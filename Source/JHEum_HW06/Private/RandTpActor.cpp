// Fill out your copyright notice in the Description page of Project Settings.

#include "RandTpActor.h"

#include "Kismet/KismetMathLibrary.h"

DEFINE_LOG_CATEGORY(LogTp);

// Sets default values
ARandTpActor::ARandTpActor()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	SceneRoot = CreateDefaultSubobject<USceneComponent>(TEXT("SceneRoot"));
	SetRootComponent(SceneRoot);

	StaticMeshComp = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMesh"));
	StaticMeshComp->SetupAttachment(SceneRoot);
	TpTime = 5.0f;
	DefaultHalfRadius = FVector(500.0f, 500.0f, 200.0f);
}

// Called when the game starts or when spawned
void ARandTpActor::BeginPlay()
{
	Super::BeginPlay();
	GetWorld()->GetTimerManager().SetTimer(MyTimerHandle, this,
		&ARandTpActor::Teleport, TpTime, true);
}

// Called every frame
void ARandTpActor::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void ARandTpActor::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	GetWorldTimerManager().ClearTimer(MyTimerHandle);
	UE_LOG(LogTp, Warning, TEXT("Timer Handle cleared"));
	Super::EndPlay(EndPlayReason);
}

FVector ARandTpActor::GetRandomTeleportLocation() const
{
	FVector Center = GetActorLocation();
	FVector RandomHalfRadius = DefaultHalfRadius;
	FVector RandomLocation = UKismetMathLibrary::RandomPointInBoundingBox(Center, RandomHalfRadius);
	return RandomLocation;
}

void ARandTpActor::Teleport()
{
	
	UE_LOG(LogTp, Warning, TEXT("Teleport Called"));
	SetActorLocation(GetRandomTeleportLocation());
}