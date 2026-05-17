#include "EALancha.h"

AEALancha::AEALancha() {}

void AEALancha::IniciarComportamiento()
{
	Super::IniciarComportamiento();
	UE_LOG(LogTemp, Log, TEXT("AEALancha"));
}
