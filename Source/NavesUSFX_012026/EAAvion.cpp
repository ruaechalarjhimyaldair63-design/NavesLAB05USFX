#include "EAAvion.h"

AEAAvion::AEAAvion() {}

void AEAAvion::IniciarComportamiento()
{
	Super::IniciarComportamiento();
	UE_LOG(LogTemp, Log, TEXT("AEAAvion"));
}
