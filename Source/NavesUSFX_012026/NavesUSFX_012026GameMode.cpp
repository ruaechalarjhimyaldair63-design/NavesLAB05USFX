// Copyright Epic Games, Inc. All Rights Reserved.

#include "NavesUSFX_012026GameMode.h"
#include "UObject/ConstructorHelpers.h"

ANavesUSFX_012026GameMode::ANavesUSFX_012026GameMode()
{
	static ConstructorHelpers::FClassFinder<APawn> PlayerPawnBPClass(TEXT("/Game/ThirdPerson/Blueprints/BP_ThirdPersonCharacter"));
	if (PlayerPawnBPClass.Class != NULL)
	{
		DefaultPawnClass = PlayerPawnBPClass.Class;
	}
}

void ANavesUSFX_012026GameMode::BeginPlay()
{
	Super::BeginPlay();

	FNavMesh = new FFachadaNavMesh(GetWorld());
	FCaminos = new FFachadaCaminos(GetWorld());
	FEnemigos = new FFachadaEnemigos(GetWorld());
	FNaves = new FFachadaNaves(GetWorld());

	FNavMesh->AsegurarNavMesh();
	FCaminos->Inicializar();
	FEnemigos->Inicializar();
	FNaves->Inicializar();
	FNaves->IniciarCiclo();
}

void ANavesUSFX_012026GameMode::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	delete FNaves;
	FNaves = nullptr;
	delete FEnemigos;
	FEnemigos = nullptr;
	delete FCaminos;
	FCaminos = nullptr;
	delete FNavMesh;
	FNavMesh = nullptr;

	Super::EndPlay(EndPlayReason);
}
