#include "BallisticProcessor.h"

#include "Engine/DamageEvents.h"

#include "Mass/EntityFragments.h"
#include "MassMovementFragments.h"

#include "NiagaraDataChannelFunctionLibrary.h"
#include "NiagaraDataChannelAccessor.h"
#include "MassEntitty/FireSystem/FireSystemSubsystem.h"

UBallisticProcessor::UBallisticProcessor() : BallisticQuery(*this)
{
    //Execution order matters WITHIN one frame
    ExecutionOrder.ExecuteInGroup = UE::Mass::ProcessorGroupNames::Movement;
    //ExecutionOrder.ExecuteBefore.Add(TEXT("UBallisticProcessor"));

    bAutoRegisterWithProcessingPhases = true;
    SetProcessingPhase(EMassProcessingPhase::PrePhysics);
    bRequiresGameThreadExecution = false;
}

float UBallisticProcessor::GetMachMultiplier(float Speed)
{
    constexpr float SubsonicMachLimit = 0.8f;
    constexpr float TransonicMachCenter = 1.0f;
    constexpr float SupersonicMachLimit = 1.2f;

    const float MachNumber = Speed / SpeedOfSound;

    if (MachNumber < SubsonicMachLimit)
    {
        return SubsonicMultiplier;
    }

    if (MachNumber < TransonicMachCenter)
    {
        const float Alpha = (MachNumber - SubsonicMachLimit) /
            (TransonicMachCenter - SubsonicMachLimit);

        return FMath::Lerp(SubsonicMultiplier, TransonicMultiplier, Alpha);
    }

    if (MachNumber < SupersonicMachLimit)
    {
        const float Alpha = (MachNumber - TransonicMachCenter) /
            (SupersonicMachLimit - TransonicMachCenter);

        return FMath::Lerp(TransonicMultiplier, SupersonicMultiplier, Alpha);
    }

    return SupersonicMultiplier;
}

void UBallisticProcessor::InitializeInternal(UObject& obj, const TSharedRef<FMassEntityManager>& EntityManager)
{
    AccessContext = &UNiagaraDataChannelLibrary::GetUsableAccessContextFromNDC(UFireSystemSubsystem::GetSubsystem(*GetWorld())->GetProjectileNDC()->GetAsset());
}

void UBallisticProcessor::ConfigureQueries(const TSharedRef<FMassEntityManager>& EntityManager)
{
    //BallisticQuery.AddRequirement<FBallisticEntityFragment>(EMassFragmentAccess::ReadWrite);
    //BallisticQuery.AddSharedRequirement<FBallisticSharedFragment>(EMassFragmentAccess::ReadOnly);

    BallisticQuery.AddRequirement<FTransformFragment>(EMassFragmentAccess::ReadWrite);
    BallisticQuery.AddRequirement<FBallisticVelocityFragment>(EMassFragmentAccess::ReadWrite);
    BallisticQuery.AddConstSharedRequirement<FBallisticParametersFragment_ConstShared>(EMassFragmentPresence::All);

}

void UBallisticProcessor::Execute(FMassEntityManager& EntityManager, FMassExecutionContext& GlobalContext)
{
    constexpr auto AddOnScreenDebugMessage_CODE = 100;

    ProcessorDeltaTime = GlobalContext.GetDeltaTimeSeconds();

    auto CommandBuffer = GlobalContext.GetSharedDeferredCommandBuffer().Get();

    UWorld* World = EntityManager.GetWorld();

    if (World == nullptr)
    {
        return;
    }

    //FCollisionQueryParams TraceParams(SCENE_QUERY_STAT(MassBulletTrace), true);

    FMassExecutionContext* CachedLocalContext = nullptr;

    //Note that Context is different for each Query
    BallisticQuery.ForEachEntityChunk(GlobalContext, [this, World, &CommandBuffer](FMassExecutionContext& ChunkContext)
        {
            const int32 NumEntities = ChunkContext.GetNumEntities();

            if (NumEntities < 1)
            {
                return;
            }

            TArrayView<FTransformFragment> TransformList = ChunkContext.GetMutableFragmentView<FTransformFragment>();
            TArrayView<FBallisticVelocityFragment> VelocityList = ChunkContext.GetMutableFragmentView<FBallisticVelocityFragment>();
            const auto& BallisticParameters = ChunkContext.GetConstSharedFragment<FBallisticParametersFragment_ConstShared>();

            for (int32 i = 0; i < NumEntities; ++i)
            {
                auto Entity = ChunkContext.GetEntity(i);

                FTransform& Transform = TransformList[i].GetMutableTransform();
                FVector& Velocity = VelocityList[i].Velocity;

                Velocity += Gravity * ProcessorDeltaTime;

                ApplyAirDrag(Velocity, BallisticParameters.DragCoefficient, ProcessorDeltaTime);

                FVector OldLocation = Transform.GetLocation();
                FVector NewLocation = OldLocation + (Velocity * ProcessorDeltaTime);

                Transform.SetLocation(NewLocation);

                GEngine->AddOnScreenDebugMessage(AddOnScreenDebugMessage_CODE, 2.0f, FColor::Yellow, FString::Printf(TEXT("Velocity: %s NewLocation: %s"), *Velocity.ToString(), *NewLocation.ToString()));

                FHitResult HitResult;
                FCollisionQueryParams QueryParams(SCENE_QUERY_STAT(BulletTrace), true);

                //TODO: different shape traces, async trace or GPU compute
                //World->LineTraceSingleByChannel(HitResult, OldLocation, NewLocation, ECollisionChannel::ECC_WorldDynamic, QueryParams);

                if (Velocity.SizeSquared() <= FMath::Square (NearlyZeroVelocity))
                {
                    GEngine->AddOnScreenDebugMessage(AddOnScreenDebugMessage_CODE + 1, 2.0f, FColor::Yellow, TEXT("Removed projectile: speed nearly zero"));

                    CommandBuffer->DestroyEntity(Entity);

                }
            }
        });
}

void UBallisticProcessor::HandleProjectileHit(const FHitResult& HitResult, const FMassEntityHandle& Entity)
{
    FVector HitLocation = HitResult.ImpactPoint;
    FVector HitNormal = HitResult.ImpactNormal;
    AActor* HitActor = HitResult.GetActor();

    //Damage
    //if (HitActor && HitActor->Implements<UDamageInterface>())
    //{
    //    IDAMageInterface::Execute_TakeDamage(HitActor, DamageAmount, HitLocation);
    //}

    //Effect on hit
    //UNiagaraFunctionLibrary::SpawnSystemAtLocation(
    //    World, 
    //    ImpactEffectNiagara,
    //    HitLocation,
    //    HitNormal.Rotation()
    //);

    //Sound
    //UGameplayStatics::PlaySoundAtLocation(World, ImpactSound, HitLocation);
}

void UBallisticProcessor::ApplyAirDrag(FVector& Velocity, float DragCoefficient, float DeltaTime)
{
    if (DragCoefficient < 0)
    {
        DragCoefficient = 0;
    }
    const float Speed = Velocity.Size();

    if (Speed > KINDA_SMALL_NUMBER)
    {
        float Factor = DragCoefficient * Speed * DeltaTime;

        if (UseMachApproximate)
        {
            Factor *= GetMachMultiplier(Speed);
        }

        Velocity *= 1.0f / (1.0f + Factor);
    }

}
    