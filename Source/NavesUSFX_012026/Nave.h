// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "Nave.generated.h"

class UStaticMeshComponent;

UENUM(BlueprintType)
enum class EComportamientoNave : uint8
{
	Autonomo,
	Formacion
};

UCLASS()
class ANave : public APawn
{
	GENERATED_BODY()

public:
	ANave();

	UPROPERTY(EditAnywhere, Category = "Nave")
	int32 NaveID = 0;

	UPROPERTY(EditAnywhere, Category = "Nave")
	float VelocidadMovimiento = 300.f;

	EComportamientoNave Comportamiento = EComportamientoNave::Autonomo;

	FVector DestinoAutonomo = FVector::ZeroVector;
	FVector DestinoFormacion = FVector::ZeroVector;

	void IniciarModoAutonomo();
	void IniciarModoFormacion(FVector PosicionEnPentagono);

	virtual void Tick(float DeltaTime) override;
	virtual void BeginPlay() override;

protected:
	UPROPERTY(VisibleAnywhere, Category = "Visual")
	UStaticMeshComponent* MeshNave;

	bool bDestinoAutonomoValido = false;

	void ElegirNuevoDestinoAutonomo();
};
