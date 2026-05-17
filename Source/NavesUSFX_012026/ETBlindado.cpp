#include "ETBlindado.h"

AETBlindado::AETBlindado() {}

void AETBlindado::IniciarComportamiento()
{
	Super::IniciarComportamiento();
	UE_LOG(LogTemp, Log, TEXT("AETBlindado"));
}
