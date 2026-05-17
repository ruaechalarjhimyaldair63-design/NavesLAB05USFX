// Copyright Epic Games, Inc. All Rights Reserved.

#include "EnemigoAcuatico.h"

AEnemigoAcuatico::AEnemigoAcuatico()
{
	Calado = 2.f;
}

void AEnemigoAcuatico::IniciarComportamiento()
{
	Super::IniciarComportamiento();
	UE_LOG(LogTemp, Log, TEXT("AEnemigoAcuatico - Calado: %.1f"), Calado);
}
