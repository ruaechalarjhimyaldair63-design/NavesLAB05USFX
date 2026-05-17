// Copyright Epic Games, Inc. All Rights Reserved.

#include "EnemigoTerrestre.h"

AEnemigoTerrestre::AEnemigoTerrestre()
{
	Peso = 1000.f;
}

void AEnemigoTerrestre::IniciarComportamiento()
{
	Super::IniciarComportamiento();
	UE_LOG(LogTemp, Log, TEXT("AEnemigoTerrestre - Peso: %.1f"), Peso);
}
