// © Skillbox, 2024

#pragma once

#include "CoreMinimal.h"
#include "AttributeSet.h"
#include "AbilitySystemComponent.h"
#include "PlayerAttributeSet.generated.h"

#define ATTRIBUTE_ACCESSORS(ClassName, PropertyName) \
    GAMEPLAYATTRIBUTE_PROPERTY_GETTER(ClassName, PropertyName) \
    GAMEPLAYATTRIBUTE_VALUE_GETTER(PropertyName) \
    GAMEPLAYATTRIBUTE_VALUE_SETTER(PropertyName) \
    GAMEPLAYATTRIBUTE_VALUE_INITTER(PropertyName)

UCLASS()
class LABYRINTH_API UPlayerAttributeSet : public UAttributeSet
{
	GENERATED_BODY()

public:
    /** Current health. Gameplay effects change it. The health bar reads this value. */
    UPROPERTY(BlueprintReadOnly, Category = "Attributes")
    FGameplayAttributeData Health;
    ATTRIBUTE_ACCESSORS(UPlayerAttributeSet, Health)

    /** Upper bound of health. The starting value comes from DT_PlayerAttributes. */
    UPROPERTY(BlueprintReadOnly, Category = "Attributes")
    FGameplayAttributeData MaxHealth;
    ATTRIBUTE_ACCESSORS(UPlayerAttributeSet, MaxHealth)

    /** Current stamina. Stealth and sprint spend it. Regen adds it. */
    UPROPERTY(BlueprintReadOnly, Category = "Attributes")
    FGameplayAttributeData Stamina;
    ATTRIBUTE_ACCESSORS(UPlayerAttributeSet, Stamina)

    /** Upper bound of stamina. The starting value comes from DT_PlayerAttributes. */
    UPROPERTY(BlueprintReadOnly, Category = "Attributes")
    FGameplayAttributeData MaxStamina;
    ATTRIBUTE_ACCESSORS(UPlayerAttributeSet, MaxStamina)

    DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnHealthDepleted);
    DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnStaminaDepleted);

    /** Returns this attribute set from the actor's Ability System. */
    UFUNCTION(BlueprintCallable, Category = "Attributes", meta = (DefaultToSelf = "Actor"))
    static UPlayerAttributeSet* GetPlayerAttributeSet(const AActor* Actor);

    /** Fires once when health reaches 0 after an effect. */
    UPROPERTY(BlueprintAssignable, Category = "Attributes")
    FOnHealthDepleted OnHealthDepleted;

    /** Fires once when an effect leaves stamina at 0. */
    UPROPERTY(BlueprintAssignable, Category = "Attributes")
    FOnStaminaDepleted OnStaminaDepleted;

    /** Broadcasts OnHealthDepleted or OnStaminaDepleted once, after an effect leaves that attribute at 0. */
    void PostGameplayEffectExecute(const FGameplayEffectModCallbackData& Data) override;

    /** Clamps Health to 0..MaxHealth and Stamina to 0..MaxStamina before the base value is written. */
    void PreAttributeBaseChange(const FGameplayAttribute& Attribute, float& NewValue) const override;

    /** Clamps Health to 0..MaxHealth and Stamina to 0..MaxStamina before the current value is written. */
    void PreAttributeChange(const FGameplayAttribute& Attribute, float& NewValue) override;

private:
    /** Blocks a second OnHealthDepleted while health stays at 0. */
    bool bOutOfHealth = false;

    /** Blocks a second OnStaminaDepleted while stamina stays at 0. */
    bool bOutOfStamina = false;
};
