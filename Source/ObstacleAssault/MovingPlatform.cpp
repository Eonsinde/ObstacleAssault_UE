// Fill out your copyright notice in the Description page of Project Settings.


#include "MovingPlatform.h"

// Sets default values
AMovingPlatform::AMovingPlatform()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

}

// Called when the game starts or when spawned
void AMovingPlatform::BeginPlay()
{
	Super::BeginPlay();

	StartLocation = GetActorLocation();
	bGoingForward = true;

	// check to see if the velocity is above Zero, meaning the platform can move
	if (PlatformVelocity.SizeSquared() > 0.0f)
	{
		PlatformDirection = PlatformVelocity.GetSafeNormal();
		PlatformSpeed = PlatformVelocity.Size();
	}
	else {
		UE_LOG(LogTemp, Display, TEXT("Platform's velocity is zero. Platform won't move"));
	}
}

// Called every frame
void AMovingPlatform::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	// trigger move platform here
	MovePlatform(DeltaTime);
}

void AMovingPlatform::MovePlatform(float DeltaTime)
{
	// This is a more concise solution to handling movement & overshooting:
	// This clamps the the overshoot after setting the location, meaning it still happens
	// but is clamped down after occurrence only
	FVector CurrentLocation = GetActorLocation();

	// Do the movement logic here, and not at the end of the func
	// else, in the first/starting frame, the following executions would mean anything
	// In short, setting the actor's location here, would allow it move in the first/starting frame
	CurrentLocation += PlatformDirection * PlatformSpeed * DeltaTime;
	
	SetActorLocation(CurrentLocation);

	float MovedDistance = FVector::Dist(CurrentLocation, StartLocation);

	UE_LOG(LogTemp, Display, TEXT("MovedDistance: %f"), MovedDistance);

	if (MovedDistance >= MAXIMUM_DISTANCE)
	{
		UE_LOG(LogTemp, Display, TEXT("Platform past the MAX_DIST by: %f"), MovedDistance - MAXIMUM_DISTANCE);
  
		// prevent overshooting here
		// clamp the overshooting using the MAX_DISTANCE
		FVector ClampedEndPoint = StartLocation + PlatformDirection * MAXIMUM_DISTANCE;
		SetActorLocation(ClampedEndPoint);

		// negate the platform direction vector
		PlatformDirection = -PlatformDirection;
		// change the start location
		// use the clampedEP vector to ensure the overshoot isn't include
		StartLocation = ClampedEndPoint;
	}
}

//void AMovingPlatform::MovePlatform(float DeltaTime)
//{
//  // This is a more profound solution to handling movement & overshooting:
//  // This clamps the overshoot before updating the actor's location, meaning
//  //  the overshoot doesn't occur at all
//	FVector CurrentLocation = GetActorLocation();
//
//	FVector Offset = CurrentLocation - StartLocation;
//	float MovedDistance = Offset.Dot(PlatformDirection);
//
//	float TargetDistance = bGoingForward ? MAXIMUM_DISTANCE : 0.0f;
//	float DistanceToTarget = TargetDistance - MovedDistance;
//
//	UE_LOG(LogTemp, Display, TEXT("MovedDistance: %f"), MovedDistance);
//	UE_LOG(LogTemp, Display, TEXT("DistanceToTarget: %f"), DistanceToTarget);
//
//	// get how much movement is intended for the given frame
//	float IntendedMoveDist = PlatformSpeed * DeltaTime;
//	// never go past the target
//	float AllowedMoveDist = FMath::Abs(DistanceToTarget);
//
//	if (IntendedMoveDist > AllowedMoveDist)
//	{
//		// clamp the IntendedMoveDist
//		IntendedMoveDist = AllowedMoveDist;
//		// optionally, flip direction immediately we hit the target
//		bGoingForward = !bGoingForward;
//	}
//
//	FVector MoveDir = bGoingForward ? PlatformDirection : -PlatformDirection;
//	FVector FrameMovement = MoveDir * IntendedMoveDist
//
//	CurrentLocation += FrameMovement;
//	// update the actor's location
//	SetActorLocation(CurrentLocation);
//}

//void AMovingPlatform::MovePlatform(float DeltaTime)
//{
// // this doesn't handle overshooting
//	FVector CurrentLocation = GetActorLocation();
//
//	FVector Offset = CurrentLocation - StartLocation;
//	// distance moved along the platform's direction
//	DistanceMoved = Offset.Dot(PlatformDirection);
//
//	if (bGoingForward) {
//		if (DistanceMoved >= MAXIMUM_DISTANCE) {
//			bGoingForward = false;
//			UE_LOG(LogTemp, Display, TEXT("Is moving back towards start pos; overshot by: %f"), (DistanceMoved - MAXIMUM_DISTANCE));
//		}
//	}
//	else {
//		if (DistanceMoved <= 0.0f) {
//			bGoingForward = true;
//			UE_LOG(LogTemp, Display, TEXT("Is moving away from start pos, overshot by: %f"), (0.0f - DistanceMoved));
//		}
//	} 
//
//	// NB: PlatformDirection * PlatformSpeed = PlatformVelocity
//	// this method is safer and works for other use cases like: 
//	// having the direction constant, but the speed changing
//	FVector FrameMovement = PlatformDirection * PlatformSpeed * DeltaTime;
//	
//	if (bGoingForward) {
//		CurrentLocation += FrameMovement;
//	}
//	else {
//		CurrentLocation -= FrameMovement;
//	}
//
//	SetActorLocation(CurrentLocation);
//}

