// Fill out your copyright notice in the Description page of Project Settings.


#include "GA/Attributes/WeaponDataAsset.h"
#include "AbilitySystemComponent.h"
#include "Abilities/GameplayAbility.h"
#include "GameplayAbilitySpec.h"

TArray<FGameplayAbilitySpecHandle> UWeaponDataAsset::GiveToAbilitySystem(UAbilitySystemComponent* ASC, UObject* SourceObject) const
{
	TArray<FGameplayAbilitySpecHandle> Handles;

	if (!ASC || !ASC->IsOwnerActorAuthoritative())
	{
		return Handles;
	}

	for (const TSubclassOf<UGameplayAbility>& AbilityClass : GrantedAbilities)
	{
		if (!AbilityClass)
		{
			continue; // empty slot in the array
		}
		const FGameplayAbilitySpec Spec(AbilityClass, 1, INDEX_NONE, SourceObject);
		Handles.Add(ASC->GiveAbility(Spec));
	}

	return Handles;
}

void UWeaponDataAsset::RemoveFromAbilitySystem(UAbilitySystemComponent* ASC, TArray<FGameplayAbilitySpecHandle>& Handles)
{
	if (ASC && ASC->IsOwnerActorAuthoritative())
	{
		for (const FGameplayAbilitySpecHandle& Handle : Handles)
		{
			if (Handle.IsValid())
			{
				ASC->ClearAbility(Handle);
			}
		}
	}

	Handles.Reset();
}