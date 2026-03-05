// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "MyActor.generated.h"

UCLASS()
class NBC_ASSIGNMENT_05_API AMyActor : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AMyActor();

	UPROPERTY(EditAnywhere, Category = "Movement")
	double MaxMoveDistance = 100.0f;

	// 타이머 핸들 생성
	FTimerHandle TimerHandle;

	// 이벤트 실행 횟수 카운트
	int32 EventCount = 0;
	int32 MoveCount = 0;
	int32 TurnCount = 0;

	// 총 이동 거리와 총 회전 각도
	double TotalMoveDistance = 0.0f;
	double TotalTurnAngle = 0.0f;

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// 랜덤으로 움직이고 이동 거리 반환
	double RandomMoveAndGetDistance();

	// 랜덤으로 각도를 변경하고 회전 각도 반환
	double RandomTurnAndGetAngle();

	// 랜덤으로 무브와 턴을 실행하는 함수
	void RandomEvent();
};
