// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "ListaEnlazada.h"
#include "BloqueCamino.h"
#include "AdminCaminos.generated.h"

UCLASS()
class AAdminCaminos : public AActor
{
	GENERATED_BODY()

public:
	AAdminCaminos();

	virtual void BeginPlay() override;

	TListaEnlazada<FBloqueCamino> ListaBloques;

	const TListaEnlazada<FBloqueCamino>& ObtenerLista() const { return ListaBloques; }
	int32 ObtenerTotalBloques() const { return ListaBloques.ObtenerTamano(); }

private:
	void ConstruirCaminos();
	void SpawnBloqueFisico(const FBloqueCamino& Bloque);
	void SpawnarBloquesDesdeLista();

	UPROPERTY()
	TArray<AActor*> BloquesSpawneados;
};
