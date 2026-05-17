#pragma once

#include "CoreMinimal.h"
#include "EnemigoAereo.h"
#include "EADron.generated.h"

UCLASS()
class AEADron : public AEnemigoAereo
{
	GENERATED_BODY()

public:
	AEADron();

protected:
	virtual void IniciarComportamiento() override;
};
