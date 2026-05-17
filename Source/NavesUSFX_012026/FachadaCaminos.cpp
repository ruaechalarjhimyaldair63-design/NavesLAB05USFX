// Copyright Epic Games, Inc. All Rights Reserved.

#include "FachadaCaminos.h"
#include "AdminCaminos.h"
#include "BloqueCamino.h"
#include "ListaEnlazada.h"

FFachadaCaminos::FFachadaCaminos(UWorld* InMundo)
	: Mundo(InMundo)
	, AdminCaminos(nullptr)
{
}

void FFachadaCaminos::Inicializar()
{
	if (!Mundo)
	{
		return;
	}

	AdminCaminos = Mundo->SpawnActor<AAdminCaminos>(
		AAdminCaminos::StaticClass(),
		FVector::ZeroVector,
		FRotator::ZeroRotator);

	const int32 Total = ObtenerTotalBloques();
	UE_LOG(LogTemp, Warning, TEXT("=== [FachadaCaminos] %d bloques inicializados ==="), Total);

	ImprimirBloques();
}

int32 FFachadaCaminos::ObtenerTotalBloques() const
{
	return AdminCaminos ? AdminCaminos->ObtenerTotalBloques() : 0;
}

void FFachadaCaminos::ImprimirBloques() const
{
	if (!AdminCaminos)
	{
		return;
	}

	for (TNodo<FBloqueCamino>* Nodo = AdminCaminos->ObtenerLista().ObtenerCabeza(); Nodo; Nodo = Nodo->Siguiente)
	{
		UE_LOG(
			LogTemp,
			Warning,
			TEXT("Bloque [%s] en %s | Cruce: %s"),
			*Nodo->Dato.NombreBloque,
			*Nodo->Dato.Posicion.ToString(),
			Nodo->Dato.bEsCruce ? TEXT("SI") : TEXT("NO"));
	}
}
