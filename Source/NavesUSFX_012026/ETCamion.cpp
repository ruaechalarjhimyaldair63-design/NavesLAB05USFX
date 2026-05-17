#include "ETCamion.h"

AETCamion::AETCamion() {}

void AETCamion::IniciarComportamiento()
{
	Super::IniciarComportamiento();
	UE_LOG(LogTemp, Log, TEXT("AETCamion"));
}
