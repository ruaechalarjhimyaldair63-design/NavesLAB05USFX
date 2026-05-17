#pragma once

#include "CoreMinimal.h"
#include "EnemigoAereo.h"
#include "EAHelicoptero.generated.h"

UCLASS()
class AEAHelicoptero : public AEnemigoAereo
{
	GENERATED_BODY()

public:
	AEAHelicoptero();

protected:
	virtual void IniciarComportamiento() override;
};
