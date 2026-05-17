// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Enemigo.h"
#include "EnemigoAereo.generated.h"

UCLASS()
class AEnemigoAereo : public AEnemigo
{
	GENERATED_BODY()

public:
	AEnemigoAereo();

protected:
	UPROPERTY(EditAnywhere, Category = "Aereo")
	float Altitud = 500.f;

	virtual void IniciarComportamiento() override;
};
