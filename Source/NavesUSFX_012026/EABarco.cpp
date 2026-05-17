#include "EABarco.h"

AEABarco::AEABarco() {}

void AEABarco::IniciarComportamiento()
{
	Super::IniciarComportamiento();
	UE_LOG(LogTemp, Log, TEXT("AEABarco"));
}
