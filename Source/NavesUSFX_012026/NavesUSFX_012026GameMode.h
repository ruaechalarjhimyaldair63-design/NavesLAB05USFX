// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "FachadaNaves.h"
#include "FachadaEnemigos.h"
#include "FachadaCaminos.h"
#include "FachadaNavMesh.h"
#include "NavesUSFX_012026GameMode.generated.h"

UCLASS()
class ANavesUSFX_012026GameMode : public AGameModeBase
{
	GENERATED_BODY()

public:
	ANavesUSFX_012026GameMode();

protected:
	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

private:
	FFachadaNavMesh* FNavMesh = nullptr;
	FFachadaCaminos* FCaminos = nullptr;
	FFachadaEnemigos* FEnemigos = nullptr;
	FFachadaNaves* FNaves = nullptr;
};
