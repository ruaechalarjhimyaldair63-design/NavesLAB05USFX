#include "EADron.h"

AEADron::AEADron() {}

void AEADron::IniciarComportamiento()
{
	Super::IniciarComportamiento();
	UE_LOG(LogTemp, Log, TEXT("AEADron"));
}
