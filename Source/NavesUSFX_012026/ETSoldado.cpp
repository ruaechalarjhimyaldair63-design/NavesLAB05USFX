#include "ETSoldado.h"

AETSoldado::AETSoldado() {}

void AETSoldado::IniciarComportamiento()
{
	Super::IniciarComportamiento();
	UE_LOG(LogTemp, Log, TEXT("AETSoldado"));
}
