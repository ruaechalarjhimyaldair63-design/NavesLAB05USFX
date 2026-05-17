// Copyright Epic Games, Inc. All Rights Reserved.

#include "FachadaNaves.h"
#include "Nave.h"
#include "NaveRapida.h"
#include "NaveMedia.h"
#include "NavePesada.h"
#include "NaveEspia.h"
#include "NaveExploradora.h"
#include "GameFramework/PlayerController.h"
#include "TimerManager.h"

namespace
{
	constexpr int32 TotalNaves = 20;
	constexpr int32 NavesPorTipo = 4;
	constexpr float IntervaloCicloNaves = 5.f;
}

FFachadaNaves::FFachadaNaves(UWorld* InMundo)
	: Mundo(InMundo)
{
}

FFachadaNaves::~FFachadaNaves()
{
	if (Mundo)
	{
		Mundo->GetTimerManager().ClearTimer(TimerCiclo);
	}
}

void FFachadaNaves::Inicializar()
{
	SpawnNaves();
	UE_LOG(LogTemp, Warning, TEXT("=== [FachadaNaves] 20 naves inicializadas ==="));
}

void FFachadaNaves::IniciarCiclo()
{
	if (!Mundo)
	{
		return;
	}

	FTimerDelegate Del;
	Del.BindRaw(this, &FFachadaNaves::ModoFormacion);
	Mundo->GetTimerManager().SetTimer(TimerCiclo, Del, IntervaloCicloNaves, false);
}

void FFachadaNaves::ModoAutonomo()
{
	UE_LOG(LogTemp, Warning, TEXT("=== MODO AUTONOMO ==="));

	for (ANave* Nave : ContenedorNaves)
	{
		if (IsValid(Nave))
		{
			Nave->IniciarModoAutonomo();
		}
	}

	if (Mundo)
	{
		FTimerDelegate Del;
		Del.BindRaw(this, &FFachadaNaves::ModoFormacion);
		Mundo->GetTimerManager().SetTimer(TimerCiclo, Del, IntervaloCicloNaves, false);
	}
}

void FFachadaNaves::ModoFormacion()
{
	FormacionPentagono();
}

int32 FFachadaNaves::ObtenerTotal() const
{
	return ContenedorNaves.Num();
}

void FFachadaNaves::SpawnNaves()
{
	ContenedorNaves.Empty();

	if (!Mundo)
	{
		return;
	}

	const TArray<TSubclassOf<ANave>> TiposNave = {
		ANaveRapida::StaticClass(),
		ANaveMedia::StaticClass(),
		ANavePesada::StaticClass(),
		ANaveEspia::StaticClass(),
		ANaveExploradora::StaticClass()
	};

	FActorSpawnParameters SpawnParams;
	SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

	int32 IdNave = 0;

	for (const TSubclassOf<ANave>& ClaseNave : TiposNave)
	{
		for (int32 i = 0; i < NavesPorTipo; ++i)
		{
			const FVector PosSpawn(
				FMath::RandRange(200.f, 2800.f),
				FMath::RandRange(200.f, 3300.f),
				200.f);

			ANave* Nave = Mundo->SpawnActor<ANave>(
				ClaseNave,
				PosSpawn,
				FRotator::ZeroRotator,
				SpawnParams);

			if (!Nave)
			{
				continue;
			}

			Nave->NaveID = IdNave++;
			Nave->IniciarModoAutonomo();
			ContenedorNaves.Add(Nave);

			UE_LOG(LogTemp, Warning, TEXT("Nave %d spawneada en %s"),
				Nave->NaveID, *PosSpawn.ToString());
		}
	}

	UE_LOG(LogTemp, Warning, TEXT("=== SPAWN: %d naves creadas ==="), ContenedorNaves.Num());
}

void FFachadaNaves::FormacionPentagono()
{
	UE_LOG(LogTemp, Warning, TEXT("=== MODO FORMACION PENTAGONO ==="));

	APawn* PawnJugador = nullptr;
	if (APlayerController* Controlador = Mundo ? Mundo->GetFirstPlayerController() : nullptr)
	{
		PawnJugador = Controlador->GetPawn();
	}

	if (!PawnJugador)
	{
		if (Mundo)
		{
			FTimerDelegate Del;
			Del.BindRaw(this, &FFachadaNaves::ModoAutonomo);
			Mundo->GetTimerManager().SetTimer(TimerCiclo, Del, IntervaloCicloNaves, false);
		}
		return;
	}

	const FVector PawnLocation = PawnJugador->GetActorLocation();

	for (int32 i = 0; i < ContenedorNaves.Num(); ++i)
	{
		ANave* Nave = ContenedorNaves[i];
		if (!IsValid(Nave))
		{
			continue;
		}

		const int32 Vertice = i % 5;
		const float Nivel = FMath::FloorToFloat(static_cast<float>(i) / 5.f);
		const float Angulo = (2.f * PI * Vertice / 5.f) - (PI / 2.f);
		const float Radio = 400.f + (Nivel * 100.f);

		const FVector PosRelativa(
			FMath::Cos(Angulo) * Radio,
			FMath::Sin(Angulo) * Radio,
			150.f + (Nivel * 80.f));

		const FVector PosFormacion = PawnLocation + PosRelativa;
		Nave->IniciarModoFormacion(PosFormacion);
	}

	if (Mundo)
	{
		FTimerDelegate Del;
		Del.BindRaw(this, &FFachadaNaves::ModoAutonomo);
		Mundo->GetTimerManager().SetTimer(TimerCiclo, Del, IntervaloCicloNaves, false);
	}
}
