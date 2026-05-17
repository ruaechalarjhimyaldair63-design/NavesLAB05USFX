#pragma once

#include "CoreMinimal.h"
#include "EnemigoTerrestre.h"
#include "ETSoldado.generated.h"

UCLASS()
class AETSoldado : public AEnemigoTerrestre
{
	GENERATED_BODY()

public:
	AETSoldado();

protected:
	virtual void IniciarComportamiento() override;
};
