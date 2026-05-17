// Copyright Epic Games, Inc. All Rights Reserved.

#include "AdminCaminos.h"
#include "Engine/StaticMeshActor.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "NavigationSystem.h"

AAdminCaminos::AAdminCaminos()
{
	PrimaryActorTick.bCanEverTick = false;
}

void AAdminCaminos::BeginPlay()
{
	Super::BeginPlay();

	ConstruirCaminos();
	SpawnarBloquesDesdeLista();

	if (UNavigationSystemV1* NavSys = FNavigationSystem::GetCurrent<UNavigationSystemV1>(GetWorld()))
	{
		NavSys->Build();
	}
}

void AAdminCaminos::ConstruirCaminos()
{
	for (int32 i = 0; i < 10; ++i)
	{
		FBloqueCamino B(
			i,
			FVector(1500.f, 200.f + i * 300.f, 0.f),
			FVector(2.f, 2.f, 0.25f),
			FString::Printf(TEXT("BloqueH_%02d"), i),
			i == 4 || i == 9);
		ListaBloques.AgregarAlFinal(B);
	}

	for (int32 i = 0; i < 10; ++i)
	{
		FBloqueCamino B(
			10 + i,
			FVector(200.f + i * 300.f, 1400.f, 0.f),
			FVector(2.f, 2.f, 0.25f),
			FString::Printf(TEXT("BloqueV_%02d"), i),
			i == 4 || i == 9);
		ListaBloques.AgregarAlFinal(B);
	}

	for (int32 i = 0; i < 5; ++i)
	{
		FBloqueCamino B(
			20 + i,
			FVector(500.f + i * 300.f, 500.f + i * 300.f, 0.f),
			FVector(2.f, 2.f, 0.25f),
			FString::Printf(TEXT("BloqueDiag_%02d"), i),
			false);
		ListaBloques.AgregarAlFinal(B);
	}

	UE_LOG(LogTemp, Warning, TEXT("=== AdminCaminos: %d bloques en lista ==="), ListaBloques.ObtenerTamano());
}

void AAdminCaminos::SpawnarBloquesDesdeLista()
{
	for (TNodo<FBloqueCamino>* Nodo = ListaBloques.ObtenerCabeza(); Nodo; Nodo = Nodo->Siguiente)
	{
		SpawnBloqueFisico(Nodo->Dato);
	}
}

void AAdminCaminos::SpawnBloqueFisico(const FBloqueCamino& Bloque)
{
	UWorld* World = GetWorld();
	if (!World)
	{
		return;
	}

	UStaticMesh* CubeMesh = LoadObject<UStaticMesh>(nullptr, TEXT("/Engine/BasicShapes/Cube.Cube"));
	if (!CubeMesh)
	{
		return;
	}

	const float HalfHeightZ = Bloque.Escala.Z * 50.f;
	const FVector SpawnLocation = Bloque.Posicion + FVector(0.f, 0.f, HalfHeightZ);

	FActorSpawnParameters Params;
	Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

	AStaticMeshActor* BloqueActor = World->SpawnActor<AStaticMeshActor>(
		AStaticMeshActor::StaticClass(),
		SpawnLocation,
		FRotator::ZeroRotator,
		Params);

	if (!BloqueActor)
	{
		return;
	}

	UStaticMeshComponent* MeshComp = BloqueActor->GetStaticMeshComponent();
	if (!MeshComp)
	{
		return;
	}

	MeshComp->SetStaticMesh(CubeMesh);
	BloqueActor->SetActorScale3D(Bloque.Escala);
	BloqueActor->SetActorLabel(Bloque.NombreBloque);

	UMaterialInterface* BaseMat = LoadObject<UMaterialInterface>(
		nullptr,
		TEXT("/Engine/BasicShapes/BasicShapeMaterial.BasicShapeMaterial"));

	if (BaseMat)
	{
		UMaterialInstanceDynamic* MID = UMaterialInstanceDynamic::Create(BaseMat, BloqueActor);
		if (MID)
		{
			const FLinearColor Color = Bloque.bEsCruce
				? FLinearColor(0.15f, 0.15f, 0.15f)
				: FLinearColor(0.35f, 0.55f, 0.35f);
			MID->SetVectorParameterValue(TEXT("Color"), Color);
			MeshComp->SetMaterial(0, MID);
		}
	}

	MeshComp->SetMobility(EComponentMobility::Static);
	MeshComp->SetCanEverAffectNavigation(true);

	BloquesSpawneados.Add(BloqueActor);
}
