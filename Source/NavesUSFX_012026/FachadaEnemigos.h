// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"

class AEnemigo;

class FFachadaEnemigos
{
public:
	explicit FFachadaEnemigos(UWorld* InMundo);
	~FFachadaEnemigos();

	static FFachadaEnemigos* ObtenerInstancia() { return InstanciaActiva; }

	void Inicializar();
	void NotificarDestruccion(AEnemigo* Enemigo);
	int32 ObtenerActivosCuadrilla1() const;

private:
	static FFachadaEnemigos* InstanciaActiva;

	UWorld* Mundo;
	TArray<TWeakObjectPtr<AEnemigo>> Cuadrilla1;
	TArray<TWeakObjectPtr<AEnemigo>> Cuadrilla2;
	FTimerHandle TimerReintento;
	bool bCuadrilla1Spawneada = false;
	bool bCuadrilla2Spawneada = false;

	void SpawnCuadrilla1();
	void SpawnCuadrilla2();
	void VerificarCuadrilla1();
	void IntentarSpawnCuadrilla1();

	FVector GenerarUbicacionSpawnCuadrilla(int32 IdCuadrilla) const;
	bool BuscarUbicacionSpawnSegura(const FVector& Preferida, FVector& OutSpawn) const;
	bool SpawnMiembroCuadrilla(TSubclassOf<AEnemigo> Clase, int32 IdCuadrilla, bool bConTemporizadorDesaparicion);
};
