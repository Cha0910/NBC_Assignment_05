// Fill out your copyright notice in the Description page of Project Settings.


#include "MyActor.h"

// Sets default values
AMyActor::AMyActor()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

}

// Called when the game starts or when spawned
void AMyActor::BeginPlay()
{
	Super::BeginPlay();

	// 2초마다 RandomEvent 함수를 반복적으로 실행하는 타이머 설정
	GetWorld()->GetTimerManager().SetTimer(
		TimerHandle, this, &AMyActor::RandomEvent, 2.0f, true
	);
}

// Called every frame
void AMyActor::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

// 랜덤으로 움직이는 함수
double AMyActor::RandomMoveAndGetDistance()
{
	// 액터의 현재 위치
	FVector CurrentLocation = GetActorLocation();
	
	// x, y, z 랜덤 방향
	TArray<FVector> AxisVectors = { FVector::ForwardVector, FVector::RightVector, FVector::UpVector };
	int32 RandomIndex = FMath::RandRange(0, 2);
	
	// 랜덤 이동 거리
	double MoveDistance = FMath::RandRange(0.0, MaxMoveDistance);

	// 액터의 최종 위치
	FVector NewLocation = CurrentLocation + (AxisVectors[RandomIndex] * MoveDistance);

	SetActorLocation(NewLocation, false, nullptr, ETeleportType::TeleportPhysics);

	// 이동 거리를 반환
	return MoveDistance;
}

// 랜덤으로 각도 변경
double AMyActor::RandomTurnAndGetAngle()
{
	// 랜덤 축과 회전 각도
	int32 RandomIndex = FMath::RandRange(0, 2);
	float RandomAngle = FMath::RandRange(-90.0, 90.0);

	FRotator AddRotation = FRotator::ZeroRotator;

	if (RandomIndex == 1) AddRotation.Pitch = RandomAngle;
	else if (RandomIndex == 2) AddRotation.Yaw = RandomAngle; 
	else AddRotation.Roll = RandomAngle;

	AddActorLocalRotation(AddRotation);

	// 회전 각도를 반환
	return FMath::Abs(RandomAngle);
}

// 랜덤으로 무브와 턴을 실행하는 함수
void AMyActor::RandomEvent()
{
	EventCount++;
	int32 RandomIndex = FMath::RandRange(0, 1);

	if (RandomIndex == 0) 
	{
		TotalMoveDistance += RandomMoveAndGetDistance();
		MoveCount++;
	}
	else
	{
		TotalTurnAngle += RandomTurnAndGetAngle();
		TurnCount++;
	}

	// 이벤트가 10회 실행되면 타이머를 멈추고 결과를 출력
	if (EventCount == 10) {
		GetWorld()->GetTimerManager().ClearTimer(TimerHandle);

		GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Yellow,
			FString::Printf(TEXT("Total Move Distance: %f, Total Turn Angle: %f"), TotalMoveDistance, TotalTurnAngle));

		GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Yellow,
			FString::Printf(TEXT("Total Move Events: %d, Total Turn Events: %d"), MoveCount, TurnCount));	
	}

	// 현재 각도를 화면에 출력
	GEngine->AddOnScreenDebugMessage(-1, 1.0f, FColor::Green,
		FString::Printf(TEXT("%d : Current Rotation: %s"), EventCount, *GetActorRotation().ToString()));

	// 현재 위치를 화면에 출력
	GEngine->AddOnScreenDebugMessage(-1, 1.0f, FColor::Green,
		FString::Printf(TEXT("%d : Current Location: %s"), EventCount, *GetActorLocation().ToString()));	
}

