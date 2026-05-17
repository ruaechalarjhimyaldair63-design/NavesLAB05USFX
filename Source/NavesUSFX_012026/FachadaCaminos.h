// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"

class AAdminCaminos;

class FFachadaCaminos
{
public:
	explicit FFachadaCaminos(UWorld* InMundo);

	void Inicializar();
	int32 ObtenerTotalBloques() const;
	void ImprimirBloques() const;

private:
	UWorld* Mundo;
	AAdminCaminos* AdminCaminos;
};
