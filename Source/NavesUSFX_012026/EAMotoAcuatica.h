#pragma once

#include "CoreMinimal.h"
#include "EnemigoAcuatico.h"
#include "EAMotoAcuatica.generated.h"

UCLASS()
class AEAMotoAcuatica : public AEnemigoAcuatico
{
	GENERATED_BODY()

public:
	AEAMotoAcuatica();

protected:
	virtual void IniciarComportamiento() override;
};
