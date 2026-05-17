#pragma once

#include "CoreMinimal.h"
#include "EnemigoTerrestre.h"
#include "ETBlindado.generated.h"

UCLASS()
class AETBlindado : public AEnemigoTerrestre
{
	GENERATED_BODY()

public:
	AETBlindado();

protected:
	virtual void IniciarComportamiento() override;
};
