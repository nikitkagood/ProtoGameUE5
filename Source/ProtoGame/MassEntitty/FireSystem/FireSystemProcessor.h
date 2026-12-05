#pragma once

#include "FireSystemFragments.h"

//#include "CoreMinimal.h"
#include "Engine/EngineBaseTypes.h"
#include "MassProcessor.h"
#include "Mass/EntityFragments.h"
#include "MassEntityManager.h"
#include "MassCommonTypes.h"
#include "MassExecutionContext.h"
#include "NiagaraDataChannelFunctionLibrary.h"
#include "NiagaraDataChannelAccessor.h"
#include "MassEntitty/FireSystem/FireSystemSubsystem.h"

#include "FireSystemProcessor.generated.h" 

class UNiagaraDataChannel;
struct FNDCAccessContextInst;

struct FProjectileTypedNDCWriter : public FNDCWriterBase
{
    NDCVarWriter(FNiagaraPosition, Position);
    NDCVarWriter(FVector, Velocity);
    NDCVarWriter(bool, SpawnEnabled);
    NDCVarWriter(FLinearColor, Color);
};


UCLASS(BlueprintType, ClassGroup = MassEntity)
class PROTOGAME_API UFireSystemProcessor : public UMassProcessor
{
    GENERATED_BODY()

public:
    UFireSystemProcessor();

    //void QueueFireCommand(const FFireCommand& Cmd);
    //Commands.PushCommand<FCreateEntityCommand>(
    //    [Cmd](FMassEntityManager& Manager)
    //    {
    //        FMassEntityHandle Entity = Manager.CreateEntity();

    //        Manager.AddComponent<FTransform>(Entity,
    //            FTransform(Cmd.MuzzleRotation, Cmd.MuzzleLocation));

    //        Manager.AddComponent<FVelocity>(Entity,
    //            FVelocity{ Cmd.MuzzleRotation.Vector() * Cmd.MuzzleVelocity });

    //        Manager.AddComponent<FOwnerData>(Entity,
    //            FOwnerData{ Cmd.Instigator });
    //    }
    //);

    static void DestroyBallisticEntity(FMassCommandBuffer& CommandBuffer);

protected:
    virtual void InitializeInternal(UObject& obj, const TSharedRef<FMassEntityManager>& EntityManager) override;

    virtual void ConfigureQueries(const TSharedRef<FMassEntityManager>& EntityManager) override;

    virtual void Execute(FMassEntityManager& EntityManager, FMassExecutionContext& Context) override;

    bool CheckNetMode(FMassEntityManager& EntityManager);

    void WriteToNDC(UWorld* World, UNiagaraDataChannel* ProjectileStateChannel, FMassExecutionContext& Context);

    //int32 GetNDC_ID();

    //int32 GetNDC_HighestID();

private:
    //FMassArchetypeHandle BulletArchetype;

    FNDCAccessContextInst* AccessContext;

    FMassEntityQuery Query;

    FProjectileTypedNDCWriter ProjectileWriter;


    //int32 TestWriteCounter = 0;

};

