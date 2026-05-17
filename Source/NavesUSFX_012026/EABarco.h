#pragma once

#include "CoreMinimal.h"
#include "EnemigoAcuatico.h"
#include "EABarco.generated.h"

UCLASS()
class AEABarco : public AEnemigoAcuatico
{
	GENERATED_BODY()

public:
	AEABarco();

protected:
	virtual void IniciarComportamiento() override;
};
