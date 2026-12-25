// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "GameplayTagContainer.h"
#include "GameplayAbilitySpecHandle.h"
#include "WeaponDataAsset.generated.h"


class UGameplayAbility;
class UAbilitySystemComponent;

/**
 * 
 */
UCLASS()
class COMBAT_PHKH_API UWeaponDataAsset : public UPrimaryDataAsset
{
	GENERATED_BODY()
	
public:
	// Abilities given to the holder on equip, removed on unequip. 
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Weapon|Abilities")
	TArray<TSubclassOf<UGameplayAbility>> GrantedAbilities;
	
	// Distance at which the holder may start attacking. 
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Weapon|AI", meta = (ClampMin = "0", Units = "cm"))
	float AttackRange = 600.f;
	
	// Distance below which the holder retreats. 
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Weapon|AI", meta = (ClampMin = "0", Units = "cm"))
	float DangerZone = 300.f;
	
	// Classifies AI behavior (e.g. AI.Type.Range / AI.Type.Melee)
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Weapon|Tags")
	FGameplayTag WeaponTypeTag;
	
	// Gives every GrantedAbilities class to ASC. Store the returned handles. Server only.
	UFUNCTION(BlueprintCallable, Category = "Weapon|Abilities")
	TArray<FGameplayAbilitySpecHandle> GiveToAbilitySystem(UAbilitySystemComponent* ASC, UObject* SourceObject) const;
	
	// Clears the given handles from ASC and empties the array. Server only. 
	UFUNCTION(BlueprintCallable, Category = "Weapon|Abilities")
	static void RemoveFromAbilitySystem(UAbilitySystemComponent* ASC, UPARAM(ref) TArray<FGameplayAbilitySpecHandle>& Handles);
};
