// Nikita Belov, All rights reserved

#pragma once

#include "Engine/DataTable.h"
#include "InventoryItemInfo.h"

#include <MassEntitty/FireSystem/FireSystemFragments.h>


#include "AmmoInfo.generated.h"


//UENUM(BlueprintType)
//enum class EAmmoCaliber : uint8
//{
//	None = 0				UMETA(DisplayName = "None"),
//	//rifle
//	a5_56_45		 		UMETA(DisplayName = "5.56x45"),
//	a5_45_39		 		UMETA(DisplayName = "5.45x39"),
//	a7_62_39				UMETA(DisplayName = "7.62x39"),
//	a7_62_51				UMETA(DisplayName = "7.62x51"),
//	a6_8_51					UMETA(DisplayName = "6.8x51"),
//	a9_39					UMETA(DisplayName = "9x39"),
//	//pistol
//	a9_19					UMETA(DisplayName = "9x19"),
//	a45_acp					UMETA(DisplayName = ".45 ACP"),
//	a5_7_28					UMETA(DisplayName = "5.7x28"),
//	//heavy mg
//	a12_7_99				UMETA(DisplayName = "12.7x99"),
//
//};

//USTRUCT(BlueprintType)
//struct PROTOGAME_API FAmmoInfo : public FTableRowBase
//{
//	GENERATED_BODY()
//
//	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, meta = (AllowPrivateAccess = true))
//	FGameplayTag Caliber;
//
//	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, meta = (AllowPrivateAccess = true))
//	float Damage;
//
//	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, meta = (AllowPrivateAccess = true))
//	float Penetration;
//
//	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, meta = (AllowPrivateAccess = true))
//	float InitialVelocity;
//	
//	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, meta = (AllowPrivateAccess = true))
//	float DragCoefficient;
//
//	//angle when maximum ricochet chance is achieved
//	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, meta = (AllowPrivateAccess = true))
//	float RicochetAngle;
//
//	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, meta = (AllowPrivateAccess = true))
//	bool IsTracer = false;
//
//	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, meta = (AllowPrivateAccess = true))
//	FLinearColor TracerColor;
//};

USTRUCT(BlueprintType)
struct PROTOGAME_API FMassProjectileInfo : public FTableRowBase
{
	GENERATED_BODY()

	FMassProjectileInfo()
	{
		//Minimal requirements

		Fragments.Add(FInstancedStruct::Make<FBallisticVisualFragment>());

		ConstSharedFragments.Add(FInstancedStruct::Make<FBallisticParametersFragment_ConstShared>());
		ConstSharedFragments.Add(FInstancedStruct::Make<FBallisticVisualFragment_ConstShared>());
	}

	//Per projectile instance
	UPROPERTY(EditAnywhere, meta = (BaseStruct = "/Script/MassEntity.MassFragment", ExcludeBaseStruct))
	TArray<FInstancedStruct> Fragments;

	//Mutable per projectile model
	UPROPERTY(EditAnywhere, meta = (BaseStruct = "/Script/MassEntity.FMassSharedFragment", ExcludeBaseStruct))
	TArray<FInstancedStruct> SharedFragments;

	//Const per projectile model
	UPROPERTY(EditAnywhere, meta = (BaseStruct = "/Script/MassEntity.FMassConstSharedFragment", ExcludeBaseStruct))
	TArray<FInstancedStruct> ConstSharedFragments;

	UPROPERTY(EditAnywhere, meta = (BaseStruct = "/Script/MassEntity.FMassTag", ExcludeBaseStruct))
	TArray<FInstancedStruct> Tags;
};

//USTRUCT(BlueprintType)
//struct PROTOGAME_API FAmmoTable : public FTableRowBase
//{
//	GENERATED_BODY()
//
//	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, meta = (AllowPrivateAccess = true))
//	FInventoryItemInfo inventory_item_info;
//
//	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, meta = (AllowPrivateAccess = true))
//	FItemThumbnailInfo item_thumbnail_info;
//
//	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, meta = (AllowPrivateAccess = true))
//	FAmmoInfo ammo_info;
//};

//Fragments are per-entity
//Shared fragments are reused among many entities
USTRUCT(BlueprintType)
struct FMassAmmoTable : public FTableRowBase
{
	GENERATED_BODY()

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, meta = (AllowPrivateAccess = true))
	FInventoryItemInfo inventory_item_info;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, meta = (AllowPrivateAccess = true))
	FItemThumbnailInfo item_thumbnail_info;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, meta = (AllowPrivateAccess = true))
	FMassProjectileInfo mass_projectile_info;
};