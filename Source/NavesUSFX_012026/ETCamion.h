#pragma once

#include "CoreMinimal.h"
#include "EnemigoTerrestre.h"
#include "ETCamion.generated.h"

UCLASS()
class AETCamion : public AEnemigoTerrestre
{
	GENERATED_BODY()

public:
	AETCamion();

protected:
	virtual void IniciarComportamiento() override;
};
