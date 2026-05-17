#pragma once

#include "CoreMinimal.h"
#include "EnemigoTerrestre.h"
#include "ETTanque.generated.h"

UCLASS()
class AETTanque : public AEnemigoTerrestre
{
	GENERATED_BODY()

public:
	AETTanque();

protected:
	virtual void IniciarComportamiento() override;
};
