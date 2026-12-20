// © Skillbox, 2024

#include "PlayerAttributeSet.h"
#include "AbilitySystemBlueprintLibrary.h"
#include "GameplayEffectExtension.h"

UPlayerAttributeSet* UPlayerAttributeSet::GetPlayerAttributeSet(const AActor* Actor)
{
    const UAbilitySystemComponent* AbilitySystem = UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(const_cast<AActor*>(Actor));
    return AbilitySystem ? const_cast<UPlayerAttributeSet*>(AbilitySystem->GetSet<UPlayerAttributeSet>()) : nullptr;
}

void UPlayerAttributeSet::PostGameplayEffectExecute(const FGameplayEffectModCallbackData& Data)
{
    Super::PostGameplayEffectExecute(Data);

    if (Data.EvaluatedData.Attribute == GetHealthAttribute())
    {
        // The depleted event was already sent for this drop to zero.
        if (bOutOfHealth || GetHealth() > 0.f)
        {
            return;
        }

        bOutOfHealth = true;
        OnHealthDepleted.Broadcast();
        return;
    }

    if (Data.EvaluatedData.Attribute != GetStaminaAttribute())
    {
        return;
    }

    // Regen brought stamina back, so the next drop to zero can fire again.
    if (GetStamina() > 0.f)
    {
        bOutOfStamina = false;
        return;
    }

    if (bOutOfStamina)
    {
        return;
    }

    bOutOfStamina = true;
    OnStaminaDepleted.Broadcast();
}

void UPlayerAttributeSet::PreAttributeBaseChange(const FGameplayAttribute& Attribute, float& NewValue) const
{
    Super::PreAttributeBaseChange(Attribute, NewValue);

    // Called only when the base value changes, not when the attribute is read.
    if (Attribute == GetHealthAttribute())
    {
        NewValue = FMath::Clamp(NewValue, 0.0f, GetMaxHealth());
    }
    else if (Attribute == GetStaminaAttribute())
    {
        NewValue = FMath::Clamp(NewValue, 0.0f, GetMaxStamina());
    }
}

void UPlayerAttributeSet::PreAttributeChange(const FGameplayAttribute& Attribute, float& NewValue)
{
    Super::PreAttributeChange(Attribute, NewValue);

    // Called only when the current value changes, not when the attribute is read.
    if (Attribute == GetHealthAttribute())
    {
        NewValue = FMath::Clamp(NewValue, 0.0f, GetMaxHealth());
    }
    else if (Attribute == GetStaminaAttribute())
    {
        NewValue = FMath::Clamp(NewValue, 0.0f, GetMaxStamina());
    }
}
