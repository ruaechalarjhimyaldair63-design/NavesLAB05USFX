// Copyright Epic Games, Inc. All Rights Reserved.

#include "FachadaNavMesh.h"
#include "Kismet/GameplayStatics.h"
#include "NavMesh/NavMeshBoundsVolume.h"
#include "NavigationSystem.h"

FFachadaNavMesh::FFachadaNavMesh(UWorld* InMundo)
	: Mundo(InMundo)
{
}

void FFachadaNavMesh::AsegurarNavMesh()
{
	if (!Mundo)
	{
		return;
	}

	if (!UNavigationSystemV1::GetCurrent(Mundo))
	{
		FNavigationSystem::AddNavigationSystemToWorld(*Mundo, FNavigationSystemRunMode::GameMode);
	}

	UNavigationSystemV1* NavSys = UNavigationSystemV1::GetCurrent(Mundo);
	if (!NavSys)
	{
		return;
	}

	TArray<AActor*> VolumenesNav;
	UGameplayStatics::GetAllActorsOfClass(Mundo, ANavMeshBoundsVolume::StaticClass(), VolumenesNav);
	if (VolumenesNav.Num() == 0)
	{
		FActorSpawnParameters NavParams;
		NavParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
		if (ANavMeshBoundsVolume* NavBounds = Mundo->SpawnActor<ANavMeshBoundsVolume>(
			FVector(1500.f, 1700.f, 300.f), FRotator::ZeroRotator, NavParams))
		{
			NavBounds->SetActorScale3D(FVector(14.f, 16.f, 6.f));
		}
	}

	NavSys->Build();

	UE_LOG(LogTemp, Warning, TEXT("=== [FachadaNavMesh] NavMesh asegurado ==="));
}
