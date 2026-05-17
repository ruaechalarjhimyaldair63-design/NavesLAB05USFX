// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"

class ANave;

class FFachadaNaves
{
public:
	explicit FFachadaNaves(UWorld* InMundo);
	~FFachadaNaves();

	void Inicializar();
	void IniciarCiclo();
	void ModoAutonomo();
	void ModoFormacion();
	int32 ObtenerTotal() const;

private:
	UWorld* Mundo;
	TArray<ANave*> ContenedorNaves;
	FTimerHandle TimerCiclo;

	void SpawnNaves();
	void FormacionPentagono();
};
