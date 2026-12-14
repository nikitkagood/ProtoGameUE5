#include "FireSystemSubsystem.h"
#include "FireSystemFragments.h"

#include "MassEntitySubsystem.h"
#include "MassCommandBuffer.h"
#include "Engine/World.h"

#include "NiagaraDataChannelAccessor.h"
#include "NiagaraDataChannelAsset.h"

//UFireSystemSubsystem* UFireSystemSubsystem::Instance = nullptr; 

UFireSystemSubsystem* UFireSystemSubsystem::GetSubsystem(const UWorld& World)
{
    return UWorld::GetSubsystem<UFireSystemSubsystem>(&World);
}

void UFireSystemSubsystem::SpawnEntity(const FTransform& transform, UAmmoBase* Ammo) const
{
    FTransformFragment TransformFragment = transform;

    const int32 MUZZLE_VELOCITY_PLACEHOLDER = 1000;

    FBalisticVelocityFragment VelocityFragment = transform.GetRotation().GetForwardVector() * MUZZLE_VELOCITY_PLACEHOLDER;

    auto VisualFragment = FBallisticVisualFragment(true, true);

    auto& SharedBallisticParameters = CachedEntityManager->GetOrCreateConstSharedFragment<FBallisticParametersFragment_ConstShared>();
    auto& SharedVisual = CachedEntityManager->GetOrCreateConstSharedFragment<FBallisticVisualFragment_ConstShared>(FLinearColor{0, 0, 1});

    FMassArchetypeSharedFragmentValues SharedValues;
    SharedValues.Add(SharedBallisticParameters);
    SharedValues.Add(SharedVisual);

    FMassEntityHandle Entity = CachedEntityManager->ReserveEntity();

    //Context.Defer().PushCommand<FMassCommandBuildEntity>(Entity, FMyFragmentA(42), FMyTag())

    CachedEntityManager->Defer().PushCommand<FMassCommandBuildEntityWithSharedFragments>(Entity, MoveTemp(SharedValues), TransformFragment, VelocityFragment, VisualFragment);

}

void UFireSystemSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
    Super::Initialize(Collection);

    UWorld* World = GetWorld();

    if (!IsValid(World) || World->GetNetMode() == NM_Client)
    {
        return;
    }

    UMassEntitySubsystem* EntitySubsystem = Collection.InitializeDependency<UMassEntitySubsystem>();

    check(EntitySubsystem);

    CachedEntityManager = &EntitySubsystem->GetMutableEntityManager();
   

    //currently hardoded, unsure how to do it dynamically
    UNiagaraDataChannelAsset* ProjectileChannelAsset = LoadObject<UNiagaraDataChannelAsset>(
        nullptr, TEXT("/Game/Particles/NDC_MassProjectile.NDC_MassProjectile"));

    ProjectileNDC = IsValid(ProjectileChannelAsset) ? ProjectileChannelAsset->Get() : nullptr;

    checkf(ProjectileNDC, TEXT("Couldn't load /Game/Particles/NDC_MassProjectile.NDC_MassProjectile"));
}
