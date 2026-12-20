// © Skillbox, 2026

#include "StealthCue.h"
#include "Camera/PlayerCameraManager.h"
#include "Components/SkeletalMeshComponent.h"
#include "Engine/Texture.h"
#include "GameFramework/Character.h"
#include "GameFramework/PlayerController.h"
#include "Kismet/GameplayStatics.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "PlayerAttributeSet.h"
#include "Sound/SoundBase.h"

void UStealthCameraModifier::ModifyPostProcess(float DeltaTime, float& Weight, FPostProcessSettings& Settings)
{
	Weight = Strength;
	Settings.bOverride_VignetteIntensity = true;
	Settings.VignetteIntensity = 0.58f;
	Settings.bOverride_SceneColorTint = true;
	Settings.SceneColorTint = FLinearColor(0.88f, 0.97f, 1.f);
}

bool AStealthCue::WhileActive_Implementation(AActor* Target, const FGameplayCueParameters& Parameters)
{
	ACharacter* Character = Cast<ACharacter>(Target);
	// GAS can reuse a notify spawned before its Blueprint defaults were updated.
	// Configuration belongs to GCN_Stealth; only transient fade state belongs to the actor.
	const auto* Settings = GetClass()->GetDefaultObject<AStealthCue>();
	if (!Character || !Character->GetMesh() || !Settings->CloakMaterial)
	{
		return false;
	}
	if (bCloaking)
	{
		return true;
	}

	// A quick re-press reverses the current fade. Never save our own MIDs as originals.
	if (!Body.IsValid())
	{
		Body = Character->GetMesh();
		for (int32 Index = 0; Index < Body->GetNumMaterials(); ++Index)
		{
			Originals.Add(Body->GetMaterial(Index));
			auto* MID = UMaterialInstanceDynamic::Create(Settings->CloakMaterial, this);
			if (Settings->BodyTextures.IsValidIndex(Index) && Settings->BodyTextures[Index])
			{
				MID->SetTextureParameterValue(TEXT("BodyColor"), Settings->BodyTextures[Index]);
			}
			MID->SetScalarParameterValue(TEXT("Cloak"), 0.f);
			Cloaks.Add(MID);
			Body->SetMaterial(Index, MID);
		}
		auto* PC = Cast<APlayerController>(Character->GetController());
		if (PC && PC->IsLocalController() && PC->PlayerCameraManager)
		{
			Camera = PC->PlayerCameraManager;
			Modifier = Cast<UStealthCameraModifier>(Camera->AddNewCameraModifier(UStealthCameraModifier::StaticClass()));
		}
	}

	bHasHandledOnRemoveEvent = false;
	bCloaking = true;
	SetActorTickEnabled(true);
	if (Settings->EnterSound && Character->IsLocallyControlled())
	{
		UGameplayStatics::PlaySound2D(Character, Settings->EnterSound, 0.22f, 1.2f);
	}
	return true;
}

bool AStealthCue::OnRemove_Implementation(AActor* Target, const FGameplayCueParameters& Parameters)
{
	bCloaking = false;
	if (!Target)
	{
		Restore();
		return true;
	}
	const auto* Settings = GetClass()->GetDefaultObject<AStealthCue>();
	if (Settings->ExitSound && Camera.IsValid())
	{
		UGameplayStatics::PlaySound2D(Target, Settings->ExitSound, 0.18f, 0.85f);
	}
	// Death may pause the world before the next tick.
	const UPlayerAttributeSet* Attributes = UPlayerAttributeSet::GetPlayerAttributeSet(Target);
	if (!Body.IsValid() || (Attributes && Attributes->GetHealth() <= 0.f))
	{
		Restore();
		K2_EndGameplayCue();
		return true;
	}
	SetActorTickEnabled(true);
	return true;
}

void AStealthCue::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	const float Duration = GetClass()->GetDefaultObject<AStealthCue>()->FadeSeconds;
	Alpha = FMath::FInterpConstantTo(Alpha, bCloaking ? 1.f : 0.f, DeltaSeconds, 1.f / FMath::Max(Duration, 0.01f));
	const float Strength = FMath::SmoothStep(0.f, 1.f, Alpha);
	for (UMaterialInstanceDynamic* MID : Cloaks)
	{
		MID->SetScalarParameterValue(TEXT("Cloak"), Strength);
	}
	if (Modifier)
	{
		Modifier->Strength = Strength;
	}
	if (Alpha == 1.f)
	{
		SetActorTickEnabled(false); // The scan band is animated by material time.
	}
	else if (Alpha == 0.f && !bCloaking)
	{
		Restore();
		K2_EndGameplayCue();
	}
}

void AStealthCue::Restore()
{
	SetActorTickEnabled(false);
	if (Body.IsValid())
	{
		for (int32 Index = 0; Index < Originals.Num(); ++Index)
		{
			if (Body->GetMaterial(Index) == Cloaks[Index])
			{
				Body->SetMaterial(Index, Originals[Index]);
			}
		}
	}
	if (Camera.IsValid() && Modifier)
	{
		Camera->RemoveCameraModifier(Modifier);
	}
	Modifier = nullptr;
	Camera.Reset();
	Body.Reset();
	Originals.Reset();
	Cloaks.Reset();
	bCloaking = false;
	Alpha = 0.f;
}

bool AStealthCue::Recycle()
{
	Restore();
	return Super::Recycle();
}

void AStealthCue::EndPlay(const EEndPlayReason::Type Reason)
{
	Restore();
	Super::EndPlay(Reason);
}
