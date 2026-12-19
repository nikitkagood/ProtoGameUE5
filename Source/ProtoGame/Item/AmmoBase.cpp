// Nikita Belov, All rights reserved


#include "AmmoBase.h"


bool UAmmoBase::Initialize(FDataTableRowHandle handle)
{
	if (IsInitialized())
	{
		checkf(false, TEXT("Double initalization isn't allowed"))
		return false;
	}

	auto* ptr_row = handle.GetRow<DataTableType>(__FUNCTION__);

	if(ptr_row != nullptr)
	{
		CachedDataTableHandle = handle;
		SetInitialized();
		return true;
	}

	check(false)

	return false;
}

FItemThumbnailInfo UAmmoBase::GetItemThumbnailInfoFromDT()
{
	return GetItemThumbnailInfoFromDT_Impl<DataTableType>();
}

const FMassProjectileInfo* UAmmoBase::GetMassProjectileInfoPtrFromDT() const
{
	auto* ptr_row = CachedDataTableHandle.GetRow<DataTableType>(__FUNCTION__);

	if (ptr_row == nullptr)
	{
		check(false)
		return nullptr;
	}

	return &ptr_row->mass_projectile_info;
}

FMassProjectileInfo UAmmoBase::GetMassProjectileInfoFromDT(bool& OutIsValid) const
{
	auto* ptr_row = CachedDataTableHandle.GetRow<DataTableType>(__FUNCTION__);

	if (ptr_row == nullptr)
	{
		check(false)
		OutIsValid = false;
		return FMassProjectileInfo{};
	}

	OutIsValid = true;

	return ptr_row->mass_projectile_info;
}