// Fill out your copyright notice in the Description page of Project Settings.


#include "VanishingActor.h"

DEFINE_LOG_CATEGORY(LogVanishing);

// Sets default values
AVanishingActor::AVanishingActor()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	SceneRoot = CreateDefaultSubobject<USceneComponent>(TEXT("SceneRoot"));
	SetRootComponent(SceneRoot);

	StaticMeshComp = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMesh"));
	StaticMeshComp->SetupAttachment(SceneRoot);
	VanishTime = 10.0f;
	ReappearTime = 10.0f;
	bCanVanish = true;
}

// Called when the game starts or when spawned
void AVanishingActor::BeginPlay()
{
	Super::BeginPlay();
    GetWorld()->GetTimerManager().SetTimer(MyTimerHandle, this,
		&AVanishingActor::VanishReappear, VanishTime, false);
}

// Called every frame
void AVanishingActor::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void AVanishingActor::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	GetWorldTimerManager().ClearTimer(MyTimerHandle);
	UE_LOG(LogVanishing, Warning, TEXT("Timer Handle cleared"));
	Super::EndPlay(EndPlayReason);
}

void AVanishingActor::VanishReappear()
{
	UE_LOG(LogVanishing, Warning, TEXT("VanishReappear Called"));
	if (bCanVanish)
	{
		SetActorHiddenInGame(true);
		SetActorEnableCollision(false);
		bCanVanish = false;
		GetWorld()->GetTimerManager().SetTimer(MyTimerHandle, this,
			&AVanishingActor::VanishReappear, ReappearTime, false);
	}
	else
	{
		SetActorHiddenInGame(false);
		SetActorEnableCollision(true);
		bCanVanish = true;
		GetWorld()->GetTimerManager().SetTimer(MyTimerHandle, this,
			&AVanishingActor::VanishReappear, VanishTime, false);
	}

}

