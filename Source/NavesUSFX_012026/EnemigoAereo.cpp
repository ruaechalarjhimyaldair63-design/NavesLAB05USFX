// Copyright Epic Games, Inc. All Rights Reserved.

#include "EnemigoAereo.h"

AEnemigoAereo::AEnemigoAereo()
{
	Altitud = 500.f;
}

void AEnemigoAereo::IniciarComportamiento()
{
	Super::IniciarComportamiento();
	UE_LOG(LogTemp, Log, TEXT("AEnemigoAereo - Altitud: %.1f"), Altitud);
}
