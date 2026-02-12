// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "MovingPlatform.generated.h"

UCLASS()
class OBSTACLEASSAULT_API AMovingPlatform : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for thi s actor's properties
	AMovingPlatform();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// custom functions
	void MovePlatform(float DeltaTime);

	UPROPERTY(EditAnywhere)
	FVector PlatformVelocity = FVector(150.0f, 0.0f, 0.0f);

	UPROPERTY(EditAnywhere)
	float MAXIMUM_DISTANCE = 1000.0f;
	
	UPROPERTY(VisibleAnywhere)
	float DistanceMoved = 0.0f;

	FVector StartLocation;
	bool bGoingForward;

	FVector PlatformDirection;
	float PlatformSpeed;
};
