#include "FireSystemSubsystem.h"
#include "FireSystemFragments.h"

#include "MassEntitySubsystem.h"
#include "MassCommandBuffer.h"
#include "Engine/World.h"
#include "MassEntityBuilder.h"

#include "NiagaraDataChannelAccessor.h"
#include "NiagaraDataChannelAsset.h"

UFireSystemSubsystem* UFireSystemSubsystem::GetSubsystem(const UWorld& World)
{
    return UWorld::GetSubsystem<UFireSystemSubsystem>(&World);
}

//void UFireSystemSubsystem::SpawnEntity(FTransformFragment&& Transform, float Velocity, FBallisticVisualFragment&& BallisticVisual,
//    FBallisticParametersFragment_ConstShared&& SharedBallisticData, FBallisticVisualFragment_ConstShared&& SharedVisual) const
//{
//    auto& SharedBallisticParameters = CachedEntityManager->GetOrCreateConstSharedFragment<FBallisticParametersFragment_ConstShared>(SharedBallisticData.DragCoefficient);
//    auto& SharedVisualParameter = CachedEntityManager->GetOrCreateConstSharedFragment<FBallisticVisualFragment_ConstShared>(FLinearColor{0, 0, 1});
//
//    FMassArchetypeSharedFragmentValues SharedValues;
//    SharedValues.Add(SharedBallisticParameters);
//    SharedValues.Add(SharedVisualParameter);
//
//    FMassEntityHandle Entity = CachedEntityManager->ReserveEntity();
//
//    CachedEntityManager->Defer().PushCommand<FMassCommandBuildEntityWithSharedFragments>(Entity, MoveTemp(SharedValues), 
//        Transform, FBallisticVelocityFragment(Transform.GetTransform().GetRotation().GetForwardVector() * Velocity), BallisticVisual);
//
//}

//void UFireSystemSubsystem::SpawnEntityUniversal(TConstArrayView<FInstancedStruct> FragmentsView,
//    const FMassArchetypeSharedFragmentValues& SharedValues, TArray<TInstancedStruct<FMassTag>> Tags) const
//{
//    FMassEntityHandle Entity = CachedEntityManager->ReserveEntity();
//
//    //CachedEntityManager->BuildEntity(Entity, )
//
//    CachedEntityManager->Defer().PushCommand<FMassDeferredCreateCommand>(
//        [Entity, FragmentsView, SharedValues] (FMassEntityManager& EntityManager) mutable
//        {
//            EntityManager.BuildEntity(Entity, FragmentsView, SharedValues);
//        }
//    );
//
//}

//void UFireSystemSubsystem::SpawnEntity_Command(const FTransform& Transform, float Velocity) const
//{
//    FBallisticVelocityFragment VelocityFragment = Transform.GetRotation().GetForwardVector() * Velocity;
//
//    //auto VisualFragment = FBallisticVisualFragment(true, true);
//
//    auto& SharedBallisticParameters = CachedEntityManager->GetOrCreateConstSharedFragment<FBallisticParametersFragment_ConstShared>(0.0003f);
//    auto& SharedVisualParameter = CachedEntityManager->GetOrCreateConstSharedFragment<FBallisticVisualFragment_ConstShared>(FLinearColor{ 0, 0, 1 });
//
//    FMassArchetypeSharedFragmentValues SharedValues;
//    SharedValues.Add(SharedBallisticParameters);
//    SharedValues.Add(SharedVisualParameter);
//
//    FMassEntityHandle Entity = CachedEntityManager->ReserveEntity();
//
//    //CachedEntityManager->Defer().PushCommand<FMassCommandBuildEntityWithSharedFragments>(Entity, MoveTemp(SharedValues), FTransformFragment(Transform), VelocityFragment, VisualFragment);
//}

void UFireSystemSubsystem::SpawnEntity_Builder(const FTransform& Transform, TArray<FInstancedStruct> Fragments, TArray<FInstancedStruct> SharedFragments, TArray<FInstancedStruct> ConstSharedFragments, TArray<FInstancedStruct> Tags)
{
    UE::Mass::FEntityBuilder Builder(*CachedEntityManager);
    
    float InitialVelocity = 0;

    for (const FInstancedStruct& Fragment : ConstSharedFragments)
    {
        Builder.Add(Fragment);

        if (const FBallisticParametersFragment_ConstShared* BallisticParam = Fragment.GetPtr<FBallisticParametersFragment_ConstShared>())
        {
            InitialVelocity = BallisticParam->InitialVelocity;
        }
    }

    for (const FInstancedStruct& Fragment : SharedFragments)
    {
        Builder.Add(Fragment);
    }

    Builder.Add(FInstancedStruct::Make<FTransformFragment>(Transform));
    Builder.Add(FInstancedStruct::Make<FBallisticVelocityFragment>(Transform.GetRotation().GetForwardVector() * InitialVelocity));

    for (const FInstancedStruct& Fragment : Fragments)
    {
        Builder.Add(Fragment);
    }

    for (const FInstancedStruct& Tag : Tags)
    {
        Builder.Add(Tag.GetScriptStruct());
    }

    FMassEntityHandle Entity = Builder.Commit();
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
