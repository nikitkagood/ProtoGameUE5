// Nikita Belov, All rights reserved

#pragma once

#include "Item/ItemBase.h"
#include "Item/AmmoInfo.h"

#include "AmmoBase.generated.h"

//Ammo item
UCLASS(Blueprintable, BlueprintType, meta=(BlueprintSpawnableComponent), ClassGroup=Item)
class PROTOGAME_API UAmmoBase : public UItemBase
{
	GENERATED_BODY()
private:
	using DataTableType = FAmmoTable;
public:
	UAmmoBase() = default;

	virtual bool Initialize(FDataTableRowHandle handle) override;

	virtual FItemThumbnailInfo GetItemThumbnailInfoFromDT() override;

	UFUNCTION(BlueprintCallable)
	FGameplayTag GetCaliber() const { return ammo_info.Caliber; };

	//UFUNCTION(BlueprintCallable)
	//TSubclassOf<AProjectile> GetProjectileClass() const { return ammo_info.projectile_class; };

	//UAmmoBase* StackGet(int32 amount, UObject* new_outer);

	UFUNCTION(BlueprintCallable)
	const FAmmoInfo& GetAmmoInfo() const { return ammo_info; };

private:
	FAmmoInfo ammo_info;
};
