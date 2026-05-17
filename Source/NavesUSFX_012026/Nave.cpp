// Copyright Epic Games, Inc. All Rights Reserved.

#include "Nave.h"
#include "Components/StaticMeshComponent.h"
#include "UObject/ConstructorHelpers.h"

namespace
{
	constexpr float DistanciaLlegadaAutonomo = 50.f;
	constexpr float VelocidadFormacion = 400.f;
	constexpr float AlturaAutonoma = 200.f;
}

ANave::ANave()
{
	PrimaryActorTick.bCanEverTick = true;

	MeshNave = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MeshNave"));
	RootComponent = MeshNave;

	static ConstructorHelpers::FObjectFinder<UStaticMesh> MeshAsset(
		TEXT("/Engine/BasicShapes/Sphere.Sphere"));
	if (MeshAsset.Succeeded())
	{
		MeshNave->SetStaticMesh(MeshAsset.Object);
	}

	MeshNave->SetWorldScale3D(FVector(1.2f));
	MeshNave->SetCollisionEnabled(ECollisionEnabled::NoCollision);
}

void ANave::BeginPlay()
{
	Super::BeginPlay();
	IniciarModoAutonomo();
}

void ANave::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	FVector UbicacionActual = GetActorLocation();
	FVector UbicacionObjetivo = DestinoAutonomo;
	float VelocidadActual = VelocidadMovimiento;

	if (Comportamiento == EComportamientoNave::Formacion)
	{
		UbicacionObjetivo = DestinoFormacion;
		VelocidadActual = VelocidadFormacion;
	}
	else if (!bDestinoAutonomoValido)
	{
		ElegirNuevoDestinoAutonomo();
	}

	const FVector NuevaUbicacion = FMath::VInterpConstantTo(
		UbicacionActual,
		UbicacionObjetivo,
		DeltaTime,
		VelocidadActual);

	SetActorLocation(NuevaUbicacion);

	if (Comportamiento == EComportamientoNave::Autonomo
		&& FVector::Dist(NuevaUbicacion, DestinoAutonomo) < DistanciaLlegadaAutonomo)
	{
		ElegirNuevoDestinoAutonomo();
	}
}

void ANave::IniciarModoAutonomo()
{
	Comportamiento = EComportamientoNave::Autonomo;

	if (!bDestinoAutonomoValido)
	{
		ElegirNuevoDestinoAutonomo();
	}
}

void ANave::IniciarModoFormacion(FVector PosicionEnPentagono)
{
	Comportamiento = EComportamientoNave::Formacion;
	DestinoFormacion = PosicionEnPentagono;
}

void ANave::ElegirNuevoDestinoAutonomo()
{
	DestinoAutonomo = FVector(
		FMath::RandRange(200.f, 2800.f),
		FMath::RandRange(200.f, 3300.f),
		AlturaAutonoma);
	bDestinoAutonomoValido = true;
}
