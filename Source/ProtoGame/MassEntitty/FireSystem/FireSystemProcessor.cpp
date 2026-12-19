#include "FireSystemProcessor.h"

UFireSystemProcessor::UFireSystemProcessor() : Query(*this)
{
    //Might be needed:
    //Executes only on Clients and Standalone
    //ExecutionFlags = (int32)(EProcessorExecutionFlags::Client | EProcessorExecutionFlags::Standalone);

    //Execution order matters WITHIN one frame
    ExecutionOrder.ExecuteInGroup = UE::Mass::ProcessorGroupNames::UpdateWorldFromMass; 
    //ExecutionOrder.ExecuteBefore.Add(TEXT("UBallisticProcessor"));

    bAutoRegisterWithProcessingPhases = true;
    SetProcessingPhase(EMassProcessingPhase::PrePhysics);
    bRequiresGameThreadExecution = true;
}

bool UFireSystemProcessor::CheckNetMode(FMassEntityManager& EntityManager)
{
    //UWorld* World = EntityManager.GetWorld();
    //if (!World || World->GetNetMode() == NM_Client)
    //{
    //    return;
    //}

    return false;
}

void UFireSystemProcessor::InitializeInternal(UObject& obj, const TSharedRef<FMassEntityManager>& EntityManager)
{

    //TArray<UScriptStruct*> BulletFragments;
    //BulletFragments.Add(FTransformFragment::StaticStruct()); //transform
    //BulletFragments.Add(FProjectileVelocityFragment::StaticStruct()); //velocity
    //BulletFragments.Add(FBulletDamageFragment::StaticStruct()); //damage

    //BulletArchetype = EntityManager.Get().CreateArchetype(BulletFragments); 

    FireSubsystem = UFireSystemSubsystem::GetSubsystem(*GetWorld());

    check(FireSubsystem);

    AccessContext = &UNiagaraDataChannelLibrary::GetUsableAccessContextFromNDC(FireSubsystem->GetProjectileNDC()->GetAsset());

}

void UFireSystemProcessor::ConfigureQueries(const TSharedRef<FMassEntityManager>& EntityManager)
{
    //WeaponQuery.AddTagRequirement<FMEFireTag>(EMassFragmentPresence::All);

    Query.AddRequirement<FTransformFragment>(EMassFragmentAccess::ReadWrite);
    Query.AddRequirement<FBallisticVelocityFragment>(EMassFragmentAccess::ReadWrite);

    Query.AddRequirement<FBallisticVisualFragment>(EMassFragmentAccess::ReadWrite);
    Query.AddConstSharedRequirement<FBallisticVisualFragment_ConstShared>(EMassFragmentPresence::All);
}

void UFireSystemProcessor::Execute(FMassEntityManager& EntityManager, FMassExecutionContext& GlobalContext)
{
    const float DeltaTime = GlobalContext.GetDeltaTimeSeconds();

    UWorld* World = EntityManager.GetWorld();

    if (World == nullptr)
    {
        return;
    }

    Query.ForEachEntityChunk(GlobalContext, [DeltaTime, World, this](FMassExecutionContext& ChunkContext)
        {
            const int32 NumEntities = ChunkContext.GetNumEntities();

            if (NumEntities < 1)
            {
                return;
            }

            WriteToNDC(World, FireSubsystem->GetProjectileNDC(), ChunkContext);
        });
}

//void UFireSystemProcessor::DestroyEntityProjectile(FMassCommandBuffer& CommandBuffer)
//{
//    //CommandBuffer->DestroyEntity(Entity);
//}

void UFireSystemProcessor::WriteToNDC(UWorld* World, UNiagaraDataChannel* ProjectileStateChannel, FMassExecutionContext& LocalContext)
{
    TRACE_CPUPROFILER_EVENT_SCOPE(UBallisticProcessor::WriteToNDC);

    auto NumEntities = LocalContext.GetNumEntities();

    if (!IsValid(ProjectileStateChannel))
    {
        return;
    }

    check(ProjectileStateChannel->GetAsset());

    TConstArrayView<FTransformFragment> TransformList = LocalContext.GetFragmentView<FTransformFragment>();
    TConstArrayView<FBallisticVelocityFragment> VelocityList = LocalContext.GetFragmentView<FBallisticVelocityFragment>();
    TArrayView<FBallisticVisualFragment> VisualList = LocalContext.GetMutableFragmentView<FBallisticVisualFragment>();
    const auto& VisualShared = LocalContext.GetConstSharedFragment<FBallisticVisualFragment_ConstShared>();

    check(TransformList.Num() == NumEntities);
    check(VelocityList.Num() == NumEntities);
    check(VisualList.Num() == NumEntities);

    //Typed writer
    FNDCScopedWriter<FProjectileTypedNDCWriter> Writer(ProjectileWriter);

    check(Writer->BeginWrite(World, ProjectileStateChannel, *AccessContext, NumEntities, true, true, true));

    for (int32 Index = 0; Index < NumEntities; ++Index)
    {
        if (VisualList[Index].WriteNDC == false)
        {
            continue;
        }

        Writer->WriteSpawnEnabled(Index, VisualList[Index].VisualTracer);
        Writer->WritePosition(Index, TransformList[Index].GetTransform().GetLocation());
        Writer->WriteVelocity(Index, VelocityList[Index].Velocity);
        Writer->WriteColor(Index, VisualShared.TracerColor);

        UE_LOG(LogTemp, Warning, TEXT("Written projectile: %d"), Index);
        GEngine->AddOnScreenDebugMessage(103, 1.f, FColor::Orange, FString::Printf(TEXT("Written projectile: %d"), Index));
    }

}

//void UFireSystemProcessor::WriteToNDC(UWorld* World, UNiagaraDataChannel* ProjectileStateChannel, FMassExecutionContext& LocalContext)
//{
//    TRACE_CPUPROFILER_EVENT_SCOPE(UBallisticProcessor::WriteToNDC);
//
//    auto NumEntities = LocalContext.GetNumEntities();
//
//    if (NumEntities < 1)
//    {
//        //there is nothing to write
//        return;
//    }
//
//    //if (TestWriteCounter >= 1) //TODO
//    //{
//    //    return;
//    //}
//    //else TestWriteCounter++;
//
//    if (!IsValid(ProjectileStateChannel))
//    {
//        return;
//    }
//
//    check(ProjectileStateChannel->GetAsset());
//
//    TConstArrayView<FTransformFragment> TransformList = LocalContext.GetFragmentView<FTransformFragment>();
//    TConstArrayView<FBallisticVelocityFragment> VelocityList = LocalContext.GetFragmentView<FBallisticVelocityFragment>();
//    TArrayView<FBallisticVisualFragment> VisualList = LocalContext.GetMutableFragmentView<FBallisticVisualFragment>();
//
//    check(TransformList.Num() == NumEntities);
//    check(VelocityList.Num() == NumEntities);
//
//    UNiagaraDataChannelWriter* Writer = UNiagaraDataChannelLibrary::WriteToNiagaraDataChannel_WithContext(World, ProjectileStateChannel->GetAsset(), *AccessContext,
//        NumEntities, true, true, true, TEXT("MassProjectileUpdate"));
//
//
//
//
//    checkf(Writer, TEXT("UNiagaraDataChannelWriter is null"));
//
//    for (int32 Index = 0; Index < NumEntities; ++Index)
//    {
//        //if (VisualList[Index].WriteNDC_DrawTracer == true)
//        //{
//        //    VisualList[Index].WriteNDC_DrawTracer = false;
//        //}
//
//        //auto EntityID = LocalContext.GetEntity(Index).;
//
//
//        //Writer->WriteID(TEXT("Test"), 0, )
//
//        //Writer->WritePosition(TEXT("Position"), Index, Index);
//        //Writer->WriteInt(TEXT("SpawnCount"), Index, 1);
//        Writer->WritePosition(TEXT("Position"), Index, TransformList[Index].GetTransform().GetLocation());
//        Writer->WriteVector(TEXT("Velocity"), Index, VelocityList[Index].Velocity);
//        Writer->WriteBool(TEXT("SpawnEnabled"), Index, VisualList[Index].WriteNDC_DrawTracer);
//        //Writer->WriteInt(TEXT("NDCIndex"), Index, Index);
//
//        VisualList[Index].WriteNDC_DrawTracer = false;
//
//        UE_LOG(LogTemp, Warning, TEXT("Written projectile: %d"), Index);
//        GEngine->AddOnScreenDebugMessage(103, 1.f, FColor::Orange, FString::Printf(TEXT("Written projectile: %d"), Index));
//    }
//
//
//
//}