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

    //static void DestroyEntityProjectile(FMassCommandBuffer& CommandBuffer);

protected:
    virtual void InitializeInternal(UObject& obj, const TSharedRef<FMassEntityManager>& EntityManager) override;

    virtual void ConfigureQueries(const TSharedRef<FMassEntityManager>& EntityManager) override;

    virtual void Execute(FMassEntityManager& EntityManager, FMassExecutionContext& Context) override;

    bool CheckNetMode(FMassEntityManager& EntityManager);

    //Requires game thread
    void WriteToNDC(UWorld* World, UNiagaraDataChannel* ProjectileStateChannel, FMassExecutionContext& Context);

    //auto GetEntityManagerChecked(UWorld World) { return UE::Mass::Utils::GetEntityManagerChecked(World); };

private:
    UFireSystemSubsystem* FireSubsystem;

    FNDCAccessContextInst* AccessContext;

    FMassEntityQuery Query;

    FProjectileTypedNDCWriter ProjectileWriter;


};

