#pragma once

#include "CoreMinimal.h"
#include "EnemigoAereo.h"
#include "EAAvion.generated.h"

UCLASS()
class AEAAvion : public AEnemigoAereo
{
	GENERATED_BODY()

public:
	AEAAvion();

protected:
	virtual void IniciarComportamiento() override;
};
