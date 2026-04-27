// Fill out your copyright notice in the Description page of Project Settings.


#include "MovingActor.h"

DEFINE_LOG_CATEGORY(LogSparta);

// Sets default values
AMovingActor::AMovingActor()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	SceneRoot = CreateDefaultSubobject<USceneComponent>(TEXT("SceneRoot"));
	SetRootComponent(SceneRoot);

	StaticMeshComp = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMesh"));
	StaticMeshComp->SetupAttachment(SceneRoot);
	MoveSpeed = FVector(1.0f, 1.0f, 1.0f);
	MaxRange = 100.0f;

	StartLocation = FVector(0.0f, 0.0f, 0.0f);
	Destination = FVector(0.0f, 0.0f, 0.0f);
	TargetLocation = FVector(0.0f, 0.0f, 0.0f);

}

// Called when the game starts or when spawned
void AMovingActor::BeginPlay()
{
	Super::BeginPlay();
	StartLocation = GetActorLocation();
	Destination = MoveSpeed.GetSafeNormal() * MaxRange + StartLocation;
	TargetLocation = Destination;
	//UE_LOG(LogSparta, Warning, TEXT("Start: %s"), *StartLocation.ToString());
	//UE_LOG(LogSparta, Warning, TEXT("Destination: %s"), *Destination.ToString());
	//UE_LOG(LogSparta, Warning, TEXT("Target: %s"), *TargetLocation.ToString());
	//UE_LOG(LogSparta, Warning, TEXT("MoveSpeed: %s"), *MoveSpeed.ToString());
}

// Called every frame
void AMovingActor::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	float Distance = FVector::Dist(TargetLocation, GetActorLocation());
	// 아래 부분은 결국 ReverseMovement() 호출 못하고 지나쳐 버리는 문제가 생긴다.
	//if (!FMath::IsNearlyZero(Distance))
	//{
	//	AddActorWorldOffset(MoveSpeed * DeltaTime);
	//}
	//else
	//{
	//	SetActorLocation(TargetLocation);
	//	ReverseMovement();
	//	UE_LOG(LogSparta, Warning, TEXT("Reached Target"));
	//}
	//UE_LOG(LogSparta, Warning, TEXT("Distance: %f"), Distance);
	float StepDistance = MoveSpeed.Size() * DeltaTime;
	if (Distance <= StepDistance)
	{
		UE_LOG(LogSparta, Warning, TEXT("Reached Target at %s"), *GetActorLocation().ToString());
		SetActorLocation(TargetLocation);
		ReverseMovement();
		return;
	}
	AddActorWorldOffset(MoveSpeed * DeltaTime);
	//플래그 세워서 플래그 처리 bool로
	//폰, 캐릭터 부모 클래스 컴포넌트로 처리
	//정답은 어차피 읎다. 
}

void AMovingActor::ReverseMovement()
{
	MoveSpeed *= -1.f;
	UE_LOG(LogSparta, Warning, TEXT("Before Reverse - Target: %s"), *TargetLocation.ToString());
	UE_LOG(LogSparta, Warning, TEXT("Before Reverse - MoveSpeed: %s"), *MoveSpeed.ToString());
	if (TargetLocation.Equals(Destination, 1.0f))
	{
		TargetLocation = StartLocation;
	}
	else
	{
		TargetLocation = Destination;
	}	
	UE_LOG(LogSparta, Warning, TEXT("Movement Reversed"));
	UE_LOG(LogSparta, Warning, TEXT("After Reverse - Target: %s"), *TargetLocation.ToString());
	UE_LOG(LogSparta, Warning, TEXT("After Reverse - MoveSpeed: %s"), *MoveSpeed.ToString());

}

