#pragma once

#include "CoreMinimal.h"
#include "EnemigoAcuatico.h"
#include "EALancha.generated.h"

UCLASS()
class AEALancha : public AEnemigoAcuatico
{
	GENERATED_BODY()

public:
	AEALancha();

protected:
	virtual void IniciarComportamiento() override;
};
