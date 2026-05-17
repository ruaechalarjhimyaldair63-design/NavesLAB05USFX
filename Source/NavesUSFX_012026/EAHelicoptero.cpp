#include "EAHelicoptero.h"

AEAHelicoptero::AEAHelicoptero() {}

void AEAHelicoptero::IniciarComportamiento()
{
	Super::IniciarComportamiento();
	UE_LOG(LogTemp, Log, TEXT("AEAHelicoptero"));
}
