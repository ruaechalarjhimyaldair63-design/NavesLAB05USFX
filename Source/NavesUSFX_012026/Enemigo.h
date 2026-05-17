// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "Enemigo.generated.h"

class UStaticMeshComponent;

UCLASS()
class AEnemigo : public ACharacter
{
	GENERATED_BODY()

public:
	AEnemigo();

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Cuadrilla")
	int32 CuadrillaID = 0;

	UPROPERTY(EditAnywhere, Category = "Movimiento")
	float VelocidadBase = 250.f;

	void IniciarTemporizadorDesaparicion(float Segundos);

	virtual void IniciarComportamiento();

protected:
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Visual")
	UStaticMeshComponent* MeshEsfera;

	UPROPERTY(EditAnywhere, Category = "Movimiento")
	float DistanciaLlegada = 75.f;

	UPROPERTY(EditAnywhere, Category = "Movimiento")
	float RadioPatrulla = 1200.f;

	FTimerHandle TimerDesaparicion;

private:
	FTimerHandle TimerInicioPatrullaHandle;
	FVector DestinoAnterior = FVector::ZeroVector;
	FVector DestinoRespaldo = FVector::ZeroVector;
	bool bPatrullaActiva = false;
	bool bUsarMovimientoRespaldo = false;
	int32 IntentosEsperaNav = 0;
	float TiempoDesdeUltimoDestino = 0.f;

	static constexpr float AreaMinX = 200.f;
	static constexpr float AreaMaxX = 2800.f;
	static constexpr float AreaMinY = 200.f;
	static constexpr float AreaMaxY = 3300.f;

	void Desaparecer();
	void NotificarSalidaCuadrilla();
	bool EstaNavMeshListo() const;
	bool EstaMoviendoseConNav() const;
	bool GenerarDestinoAleatorio(FVector& OutDestino) const;
	void EsperarNavMeshYPatrullar();
	void IniciarPatrulla();
	void IniciarPatrullaConRespaldo();
	void ActualizarMovimientoRespaldo();
	void ElegirDestinoRespaldo();
	void MoverADestinoAleatorio();
};
