// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"

struct FBloqueCamino
{
	FVector Posicion;
	FVector Escala;
	FString NombreBloque;
	bool bEsCruce;
	int32 ID;

	FBloqueCamino()
		: Posicion(FVector::ZeroVector)
		, Escala(FVector(1.f))
		, NombreBloque(TEXT("Bloque"))
		, bEsCruce(false)
		, ID(0)
	{
	}

	FBloqueCamino(int32 InID, FVector InPos, FVector InEscala, const FString& InNombre, bool InEsCruce)
		: Posicion(InPos)
		, Escala(InEscala)
		, NombreBloque(InNombre)
		, bEsCruce(InEsCruce)
		, ID(InID)
	{
	}

	bool operator==(const FBloqueCamino& Otro) const
	{
		return ID == Otro.ID;
	}
};
