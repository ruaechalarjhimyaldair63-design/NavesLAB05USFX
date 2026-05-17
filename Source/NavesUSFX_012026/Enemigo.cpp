// Copyright Epic Games, Inc. All Rights Reserved.

#include "Enemigo.h"
#include "FachadaEnemigos.h"
#include "AIController.h"
#include "Components/CapsuleComponent.h"
#include "Components/StaticMeshComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Navigation/PathFollowingComponent.h"
#include "NavigationSystem.h"
#include "UObject/ConstructorHelpers.h"

AEnemigo::AEnemigo()
{
	PrimaryActorTick.bCanEverTick = true;

	AutoPossessAI = EAutoPossessAI::PlacedInWorldOrSpawned;
	AIControllerClass = AAIController::StaticClass();

	GetCapsuleComponent()->InitCapsuleSize(75.f, 75.f);
	GetCapsuleComponent()->SetCollisionProfileName(TEXT("Pawn"));
	GetCapsuleComponent()->SetGenerateOverlapEvents(false);

	GetMesh()->SetVisibility(false);
	GetMesh()->SetCollisionEnabled(ECollisionEnabled::NoCollision);

	MeshEsfera = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MeshEsfera"));
	MeshEsfera->SetupAttachment(GetCapsuleComponent());
	MeshEsfera->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	MeshEsfera->SetGenerateOverlapEvents(false);

	static ConstructorHelpers::FObjectFinder<UStaticMesh> MeshAsset(
		TEXT("/Engine/BasicShapes/Sphere.Sphere"));
	if (MeshAsset.Succeeded())
	{
		MeshEsfera->SetStaticMesh(MeshAsset.Object);
	}
	MeshEsfera->SetRelativeScale3D(FVector(1.5f));

	UCharacterMovementComponent* Movimiento = GetCharacterMovement();
	Movimiento->MaxWalkSpeed = VelocidadBase;
	Movimiento->bOrientRotationToMovement = false;
	Movimiento->bUseControllerDesiredRotation = false;
	Movimiento->bCanWalkOffLedges = true;
	Movimiento->NavAgentProps.bCanWalk = true;
	Movimiento->NavAgentProps.AgentRadius = 75.f;
	Movimiento->NavAgentProps.AgentHeight = 150.f;

	bUseControllerRotationPitch = false;
	bUseControllerRotationYaw = false;
	bUseControllerRotationRoll = false;
}

void AEnemigo::BeginPlay()
{
	Super::BeginPlay();

	if (!GetController())
	{
		SpawnDefaultController();
	}

	if (UCharacterMovementComponent* Movimiento = GetCharacterMovement())
	{
		Movimiento->MaxWalkSpeed = VelocidadBase;
	}

	DestinoAnterior = GetActorLocation();
	IniciarComportamiento();

	GetWorldTimerManager().SetTimer(
		TimerInicioPatrullaHandle, this, &AEnemigo::EsperarNavMeshYPatrullar, 0.25f, true);
}

void AEnemigo::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (!bPatrullaActiva)
	{
		return;
	}

	if (bUsarMovimientoRespaldo || !EstaNavMeshListo())
	{
		ActualizarMovimientoRespaldo();
		return;
	}

	if (EstaMoviendoseConNav())
	{
		TiempoDesdeUltimoDestino = 0.f;
		return;
	}

	TiempoDesdeUltimoDestino += DeltaTime;
	if (TiempoDesdeUltimoDestino >= 0.1f)
	{
		TiempoDesdeUltimoDestino = 0.f;
		MoverADestinoAleatorio();
	}
}

void AEnemigo::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	GetWorldTimerManager().ClearTimer(TimerInicioPatrullaHandle);
	GetWorldTimerManager().ClearTimer(TimerDesaparicion);

	if (CuadrillaID == 1 && EndPlayReason == EEndPlayReason::Destroyed)
	{
		NotificarSalidaCuadrilla();
	}

	Super::EndPlay(EndPlayReason);
}

void AEnemigo::IniciarComportamiento()
{
}

void AEnemigo::IniciarTemporizadorDesaparicion(float Segundos)
{
	GetWorldTimerManager().SetTimer(
		TimerDesaparicion, this, &AEnemigo::Desaparecer, Segundos, false);
}

void AEnemigo::Desaparecer()
{
	Destroy();
}

void AEnemigo::NotificarSalidaCuadrilla()
{
	if (CuadrillaID != 1)
	{
		return;
	}

	if (FFachadaEnemigos* Fachada = FFachadaEnemigos::ObtenerInstancia())
	{
		Fachada->NotificarDestruccion(this);
	}
}

bool AEnemigo::EstaNavMeshListo() const
{
	const UNavigationSystemV1* NavSys = UNavigationSystemV1::GetCurrent(GetWorld());
	if (!NavSys)
	{
		return false;
	}

	FNavLocation NavLocation;
	const FVector PuntoPrueba(900.f, 1100.f, 0.f);
	return NavSys->ProjectPointToNavigation(PuntoPrueba, NavLocation, FVector(500.f, 500.f, 500.f));
}

bool AEnemigo::EstaMoviendoseConNav() const
{
	const AAIController* AIController = Cast<AAIController>(GetController());
	if (!AIController)
	{
		return false;
	}

	const UPathFollowingComponent* PathComp = AIController->GetPathFollowingComponent();
	return PathComp && PathComp->GetStatus() == EPathFollowingStatus::Moving;
}

bool AEnemigo::GenerarDestinoAleatorio(FVector& OutDestino) const
{
	const UNavigationSystemV1* NavSys = UNavigationSystemV1::GetCurrent(GetWorld());
	if (!NavSys)
	{
		return false;
	}

	const float DistanciaMinima = 200.f;

	for (int32 Intento = 0; Intento < 16; ++Intento)
	{
		FNavLocation NavLocation;
		if (!NavSys->GetRandomReachablePointInRadius(GetActorLocation(), RadioPatrulla, NavLocation))
		{
			continue;
		}

		if (FVector::Dist2D(NavLocation.Location, DestinoAnterior) >= DistanciaMinima)
		{
			OutDestino = NavLocation.Location;
			return true;
		}
	}

	FNavLocation NavLocation;
	if (NavSys->GetRandomReachablePointInRadius(GetActorLocation(), RadioPatrulla, NavLocation))
	{
		OutDestino = NavLocation.Location;
		return true;
	}

	return false;
}

void AEnemigo::EsperarNavMeshYPatrullar()
{
	if (!GetController())
	{
		SpawnDefaultController();
		return;
	}

	if (!EstaNavMeshListo())
	{
		++IntentosEsperaNav;
		if (IntentosEsperaNav >= 8)
		{
			GetWorldTimerManager().ClearTimer(TimerInicioPatrullaHandle);
			IniciarPatrullaConRespaldo();
		}
		return;
	}

	GetWorldTimerManager().ClearTimer(TimerInicioPatrullaHandle);
	IniciarPatrulla();
}

void AEnemigo::IniciarPatrulla()
{
	bPatrullaActiva = true;
	bUsarMovimientoRespaldo = false;
	MoverADestinoAleatorio();
}

void AEnemigo::IniciarPatrullaConRespaldo()
{
	bPatrullaActiva = true;
	bUsarMovimientoRespaldo = true;
	ElegirDestinoRespaldo();
}

void AEnemigo::ElegirDestinoRespaldo()
{
	DestinoRespaldo = FVector(
		FMath::RandRange(AreaMinX, AreaMaxX),
		FMath::RandRange(AreaMinY, AreaMaxY),
		GetActorLocation().Z);
}

void AEnemigo::ActualizarMovimientoRespaldo()
{
	if (FVector::Dist2D(GetActorLocation(), DestinoRespaldo) < DistanciaLlegada)
	{
		ElegirDestinoRespaldo();
	}

	const FVector Direccion = (DestinoRespaldo - GetActorLocation()).GetSafeNormal2D();
	if (!Direccion.IsNearlyZero())
	{
		AddMovementInput(Direccion, 1.f);
	}
}

void AEnemigo::MoverADestinoAleatorio()
{
	AAIController* AIController = Cast<AAIController>(GetController());
	if (!AIController)
	{
		return;
	}

	FVector Destino;
	if (!GenerarDestinoAleatorio(Destino))
	{
		bUsarMovimientoRespaldo = true;
		ElegirDestinoRespaldo();
		return;
	}

	DestinoAnterior = Destino;

	const EPathFollowingRequestResult::Type Resultado = AIController->MoveToLocation(
		Destino,
		DistanciaLlegada,
		true,
		true,
		true,
		true,
		nullptr,
		true);

	if (Resultado == EPathFollowingRequestResult::Failed)
	{
		bUsarMovimientoRespaldo = true;
		ElegirDestinoRespaldo();
	}
}
