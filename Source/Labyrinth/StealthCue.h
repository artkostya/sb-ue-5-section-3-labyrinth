// © Skillbox, 2026

#pragma once

#include "CoreMinimal.h"
#include "Camera/CameraModifier.h"
#include "GameplayCueNotify_Actor.h"
#include "StealthCue.generated.h"

class UMaterialInstanceDynamic;
class UMaterialInterface;
class USoundBase;
class UTexture;

/** Adds a local post-process layer without overwriting the follow camera's settings. */
UCLASS()
class LABYRINTH_API UStealthCameraModifier : public UCameraModifier
{
	GENERATED_BODY()

public:
	float Strength = 0.f;
	virtual void ModifyPostProcess(float DeltaTime, float& Weight, FPostProcessSettings& Settings) override;
};

/** Presentation only. The gameplay effect controls the lifetime, not the stamina timer. */
UCLASS(Blueprintable)
class LABYRINTH_API AStealthCue : public AGameplayCueNotify_Actor
{
	GENERATED_BODY()

public:
	virtual bool WhileActive_Implementation(AActor* Target, const FGameplayCueParameters& Parameters) override;
	virtual bool OnRemove_Implementation(AActor* Target, const FGameplayCueParameters& Parameters) override;
	virtual void Tick(float DeltaSeconds) override;
	virtual bool Recycle() override;
	virtual void EndPlay(const EEndPlayReason::Type Reason) override;

	UPROPERTY(EditDefaultsOnly, Category="Stealth")
	TObjectPtr<UMaterialInterface> CloakMaterial;

	UPROPERTY(EditDefaultsOnly, Category="Stealth")
	TArray<TObjectPtr<UTexture>> BodyTextures;

	UPROPERTY(EditDefaultsOnly, Category="Stealth")
	TObjectPtr<USoundBase> EnterSound;

	UPROPERTY(EditDefaultsOnly, Category="Stealth")
	TObjectPtr<USoundBase> ExitSound;

	UPROPERTY(EditDefaultsOnly, Category="Stealth", meta=(ClampMin="0.01"))
	float FadeSeconds = 0.3f;

private:
	void Restore();
	TWeakObjectPtr<USkeletalMeshComponent> Body;
	TWeakObjectPtr<APlayerCameraManager> Camera;

	UPROPERTY(Transient)
	TObjectPtr<UStealthCameraModifier> Modifier;

	UPROPERTY(Transient)
	TArray<TObjectPtr<UMaterialInterface>> Originals;

	UPROPERTY(Transient)
	TArray<TObjectPtr<UMaterialInstanceDynamic>> Cloaks;

	float Alpha = 0.f;
	bool bCloaking = false;
};
