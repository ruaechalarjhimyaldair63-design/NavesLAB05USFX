#include "ETTanque.h"

AETTanque::AETTanque() {}

void AETTanque::IniciarComportamiento()
{
	Super::IniciarComportamiento();
	UE_LOG(LogTemp, Log, TEXT("AETTanque"));
}
