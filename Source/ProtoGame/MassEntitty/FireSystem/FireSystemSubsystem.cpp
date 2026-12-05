#include "FireSystemSubsystem.h"
#include "FireSystemFragments.h"

#include "MassEntitySubsystem.h"
#include "MassCommandBuffer.h"
#include "Engine/World.h"

#include "NiagaraDataChannelAccessor.h"
#include "NiagaraDataChannelAsset.h"

UFireSystemSubsystem* UFireSystemSubsystem::Instance = nullptr; 

void UFireSystemSubsystem::SpawnEntity(const FTransform& transform) const
{
    FTransformFragment TransformFragment = transform;

    const int32 MUZZLE_VELOCITY_PLACEHOLDER = 500;

    FBalisticVelocityFragment VelocityFragment = transform.GetRotation().GetForwardVector() * MUZZLE_VELOCITY_PLACEHOLDER;

    auto VisualFragment = FBallisticVisualFragment(true);

    //CommandBuffer.PushCommand<FMassCommandAddFragmentsTransitional>(BulletEntity, FBalisticVelocityFragment::StaticStruct(), FInstancedStruct::Make(InitialVelocity));

     //Example:
    //Context.Defer().PushCommand<FMassCommandBuildEntity>(Entity, FMyFragmentA(42), FMyTag())

    FMassEntityHandle Entity = CachedEntityManager->ReserveEntity();

    CachedEntityManager->Defer().PushCommand<FMassCommandBuildEntity>(Entity, TransformFragment, VelocityFragment, VisualFragment);

}

void UFireSystemSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
    Super::Initialize(Collection);

    UWorld* World = GetWorld();

    if (!IsValid(World) || World->GetNetMode() == NM_Client)
    {
        return;
    }

    if (Instance != nullptr && World->WorldType == EWorldType::Game && World->WorldType == EWorldType::PIE)
    {
        checkf(false, TEXT("Double initialization isn't allowed")); //might occur when multiple worlds running
    }

    Instance = this;

    check(Instance);

    UMassEntitySubsystem* EntitySubsystem = Collection.InitializeDependency<UMassEntitySubsystem>();

    check(EntitySubsystem);

    CachedEntityManager = &EntitySubsystem->GetMutableEntityManager();
   

    //currently hardoded, unsure how to do it dynamically
    UNiagaraDataChannelAsset* ProjectileChannelAsset = LoadObject<UNiagaraDataChannelAsset>(
        nullptr, TEXT("/Game/Particles/NDC_MassProjectile.NDC_MassProjectile"));

    ProjectileNDC = IsValid(ProjectileChannelAsset) ? ProjectileChannelAsset->Get() : nullptr;

    checkf(ProjectileNDC, TEXT("Couldn't load /Game/Particles/NDC_MassProjectile.NDC_MassProjectile"));
}
