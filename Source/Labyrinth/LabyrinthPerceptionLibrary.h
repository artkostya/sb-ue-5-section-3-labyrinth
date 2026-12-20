// © Skillbox, 2026

#pragma once

#include "CoreMinimal.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "LabyrinthPerceptionLibrary.generated.h"

class UAIPerceptionComponent;

UCLASS()
class LABYRINTH_API ULabyrinthPerceptionLibrary : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()

public:
	/** Writes the sight and lose-sight radii, then refreshes the perception listener. */
	UFUNCTION(BlueprintCallable, Category = "Perception")
	static void SetSightRadius(UAIPerceptionComponent* Perception, float Radius);
};
