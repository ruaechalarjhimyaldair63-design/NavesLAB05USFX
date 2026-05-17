// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"

class FFachadaNavMesh
{
public:
	explicit FFachadaNavMesh(UWorld* InMundo);

	void AsegurarNavMesh();

private:
	UWorld* Mundo;
};
