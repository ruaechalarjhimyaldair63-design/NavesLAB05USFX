// Copyright Epic Games, Inc. All Rights Reserved.

#include "FachadaEnemigos.h"
#include "Enemigo.h"
#include "EADron.h"
#include "EAAvion.h"
#include "EAHelicoptero.h"
#include "ETSoldado.h"
#include "ETTanque.h"
#include "ETCamion.h"
#include "ETBlindado.h"
#include "EABarco.h"
#include "EALancha.h"
#include "EAMotoAcuatica.h"
#include "NavigationSystem.h"
#include "TimerManager.h"

namespace
{
	constexpr float MediaAlturaCapsulaEnemigo = 95.f;
	constexpr int32 MiembrosCuadrilla1 = 4;
	constexpr int32 MiembrosCuadrilla2 = 6;
}

FFachadaEnemigos* FFachadaEnemigos::InstanciaActiva = nullptr;

FFachadaEnemigos::FFachadaEnemigos(UWorld* InMundo)
	: Mundo(InMundo)
{
	InstanciaActiva = this;
}

FFachadaEnemigos::~FFachadaEnemigos()
{
	if (Mundo)
	{
		Mundo->GetTimerManager().ClearTimer(TimerReintento);
	}

	if (InstanciaActiva == this)
	{
		InstanciaActiva = nullptr;
	}
}

void FFachadaEnemigos::Inicializar()
{
	SpawnCuadrilla1();

	if (Mundo)
	{
		FTimerDelegate Del;
		Del.BindRaw(this, &FFachadaEnemigos::IntentarSpawnCuadrilla1);
		Mundo->GetTimerManager().SetTimer(TimerReintento, Del, 0.5f, true);
	}

	UE_LOG(LogTemp, Warning, TEXT("=== [FachadaEnemigos] Cuadrilla 1 spawneada ==="));
}

void FFachadaEnemigos::NotificarDestruccion(AEnemigo* Enemigo)
{
	Cuadrilla1.RemoveAll([Enemigo](const TWeakObjectPtr<AEnemigo>& Elemento)
	{
		return !Elemento.IsValid() || Elemento.Get() == Enemigo;
	});

	VerificarCuadrilla1();
}

int32 FFachadaEnemigos::ObtenerActivosCuadrilla1() const
{
	int32 Activos = 0;
	for (const TWeakObjectPtr<AEnemigo>& Elemento : Cuadrilla1)
	{
		if (Elemento.IsValid())
		{
			++Activos;
		}
	}
	return Activos;
}

FVector FFachadaEnemigos::GenerarUbicacionSpawnCuadrilla(int32 IdCuadrilla) const
{
	if (IdCuadrilla == 1)
	{
		return FVector(
			FMath::RandRange(300.f, 800.f),
			FMath::RandRange(500.f, 2500.f),
			MediaAlturaCapsulaEnemigo);
	}

	return FVector(
		FMath::RandRange(1800.f, 2700.f),
		FMath::RandRange(500.f, 2500.f),
		MediaAlturaCapsulaEnemigo);
}

bool FFachadaEnemigos::BuscarUbicacionSpawnSegura(const FVector& Preferida, FVector& OutSpawn) const
{
	if (!Mundo)
	{
		return false;
	}

	const UNavigationSystemV1* NavSys = UNavigationSystemV1::GetCurrent(Mundo);

	TArray<FVector> Candidatos;
	Candidatos.Add(Preferida);
	for (int32 i = 0; i < 12; ++i)
	{
		const float Angulo = (2.f * PI * i) / 12.f;
		Candidatos.Add(Preferida + FVector(FMath::Cos(Angulo) * 300.f, FMath::Sin(Angulo) * 300.f, 0.f));
	}

	FCollisionQueryParams Params(SCENE_QUERY_STAT(SpawnEnemigo), false);

	for (const FVector& Candidato : Candidatos)
	{
		const FVector Inicio(Candidato.X, Candidato.Y, 800.f);
		const FVector Fin(Candidato.X, Candidato.Y, -200.f);

		FHitResult Impacto;
		if (!Mundo->LineTraceSingleByChannel(Impacto, Inicio, Fin, ECC_Visibility, Params))
		{
			continue;
		}

		OutSpawn = Impacto.ImpactPoint + FVector(0.f, 0.f, MediaAlturaCapsulaEnemigo);

		if (NavSys)
		{
			FNavLocation NavLocation;
			if (NavSys->ProjectPointToNavigation(Impacto.ImpactPoint, NavLocation, FVector(500.f, 500.f, 500.f)))
			{
				OutSpawn = NavLocation.Location + FVector(0.f, 0.f, MediaAlturaCapsulaEnemigo);
			}
		}

		return true;
	}

	return false;
}

bool FFachadaEnemigos::SpawnMiembroCuadrilla(
	TSubclassOf<AEnemigo> Clase,
	int32 IdCuadrilla,
	bool bConTemporizadorDesaparicion)
{
	if (!Mundo || !Clase)
	{
		UE_LOG(LogTemp, Error, TEXT("SpawnMiembroCuadrilla fallo: World o Clase invalidos"));
		return false;
	}

	const FVector Preferencia = GenerarUbicacionSpawnCuadrilla(IdCuadrilla);
	FVector UbicacionSpawn = Preferencia;

	if (!BuscarUbicacionSpawnSegura(
		FVector(Preferencia.X, Preferencia.Y, 0.f),
		UbicacionSpawn))
	{
		UbicacionSpawn = Preferencia;
	}

	FActorSpawnParameters SpawnParams;
	SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

	AEnemigo* Enemigo = Mundo->SpawnActor<AEnemigo>(
		Clase,
		UbicacionSpawn,
		FRotator::ZeroRotator,
		SpawnParams);

	if (!Enemigo)
	{
		UE_LOG(LogTemp, Error, TEXT("SpawnMiembroCuadrilla fallo al crear %s"), *Clase->GetName());
		return false;
	}

	Enemigo->CuadrillaID = IdCuadrilla;

	if (bConTemporizadorDesaparicion)
	{
		Enemigo->IniciarTemporizadorDesaparicion(FMath::RandRange(8.f, 15.f));
	}

	if (IdCuadrilla == 1)
	{
		Cuadrilla1.Add(Enemigo);
	}
	else if (IdCuadrilla == 2)
	{
		Cuadrilla2.Add(Enemigo);
	}

	UE_LOG(LogTemp, Log, TEXT("Spawn OK: %s en %s (Cuadrilla %d)"),
		*Clase->GetName(), *UbicacionSpawn.ToString(), IdCuadrilla);

	return true;
}

void FFachadaEnemigos::SpawnCuadrilla1()
{
	Cuadrilla1.RemoveAll([](const TWeakObjectPtr<AEnemigo>& Elemento)
	{
		return !Elemento.IsValid();
	});

	if (Cuadrilla1.Num() >= MiembrosCuadrilla1)
	{
		bCuadrilla1Spawneada = true;
		return;
	}

	const TArray<TSubclassOf<AEnemigo>> ClasesCuadrilla1 = {
		AEADron::StaticClass(),
		AETSoldado::StaticClass(),
		AETTanque::StaticClass(),
		AEABarco::StaticClass()
	};

	for (int32 i = Cuadrilla1.Num(); i < MiembrosCuadrilla1; ++i)
	{
		SpawnMiembroCuadrilla(ClasesCuadrilla1[i], 1, true);
	}

	Cuadrilla1.RemoveAll([](const TWeakObjectPtr<AEnemigo>& Elemento)
	{
		return !Elemento.IsValid();
	});

	if (Cuadrilla1.Num() >= MiembrosCuadrilla1)
	{
		bCuadrilla1Spawneada = true;
		UE_LOG(LogTemp, Log, TEXT("Cuadrilla 1 completa: %d miembros"), Cuadrilla1.Num());
	}
	else
	{
		UE_LOG(LogTemp, Warning, TEXT("Cuadrilla 1 incompleta: %d/%d miembros"), Cuadrilla1.Num(), MiembrosCuadrilla1);
	}
}

void FFachadaEnemigos::SpawnCuadrilla2()
{
	if (bCuadrilla2Spawneada)
	{
		return;
	}

	Cuadrilla2.Empty();

	const TArray<TSubclassOf<AEnemigo>> ClasesCuadrilla2 = {
		AEAHelicoptero::StaticClass(),
		AEAAvion::StaticClass(),
		AETCamion::StaticClass(),
		AETBlindado::StaticClass(),
		AEALancha::StaticClass(),
		AEAMotoAcuatica::StaticClass()
	};

	for (const TSubclassOf<AEnemigo>& Clase : ClasesCuadrilla2)
	{
		SpawnMiembroCuadrilla(Clase, 2, false);
	}

	Cuadrilla2.RemoveAll([](const TWeakObjectPtr<AEnemigo>& Elemento)
	{
		return !Elemento.IsValid();
	});

	if (Cuadrilla2.Num() >= MiembrosCuadrilla2)
	{
		bCuadrilla2Spawneada = true;
		UE_LOG(LogTemp, Log, TEXT("Cuadrilla 2 completa: %d miembros"), Cuadrilla2.Num());
	}
}

void FFachadaEnemigos::VerificarCuadrilla1()
{
	Cuadrilla1.RemoveAll([](const TWeakObjectPtr<AEnemigo>& Elemento)
	{
		return !Elemento.IsValid();
	});

	if (Cuadrilla1.Num() == 0 && bCuadrilla1Spawneada && !bCuadrilla2Spawneada)
	{
		UE_LOG(LogTemp, Log, TEXT("Cuadrilla 1 eliminada. Spawneando Cuadrilla 2..."));
		SpawnCuadrilla2();
	}
}

void FFachadaEnemigos::IntentarSpawnCuadrilla1()
{
	if (bCuadrilla1Spawneada && Cuadrilla1.Num() >= MiembrosCuadrilla1)
	{
		if (Mundo)
		{
			Mundo->GetTimerManager().ClearTimer(TimerReintento);
		}
		return;
	}

	SpawnCuadrilla1();

	if (bCuadrilla1Spawneada && Mundo)
	{
		Mundo->GetTimerManager().ClearTimer(TimerReintento);
	}
}
