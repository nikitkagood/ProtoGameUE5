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
	using DataTableType = FMassAmmoTable;
public:
	UAmmoBase() = default;

	virtual bool Initialize(FDataTableRowHandle handle) override;

	virtual FItemThumbnailInfo GetItemThumbnailInfoFromDT() override;

	//UFUNCTION(BlueprintCallable)
	//FGameplayTag GetCaliber() const { return ammo_info.Caliber; };

	//UFUNCTION(BlueprintCallable)
	//TSubclassOf<AProjectile> GetProjectileClass() const { return ammo_info.projectile_class; };

	//UAmmoBase* StackGet(int32 amount, UObject* new_outer);

	//Note: could be a bottleneck for FireSystem
	const FMassProjectileInfo* GetMassProjectileInfoPtrFromDT() const;

	UFUNCTION(BlueprintCallable)
	FMassProjectileInfo GetMassProjectileInfoFromDT(bool& OutIsValid) const;

protected:
	FDataTableRowHandle CachedDataTableHandle;
};
