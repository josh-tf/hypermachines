#pragma once
#include "CoreMinimal.h"
#include "Buildables/FGBuildableFactory.h"
#include "Hologram/FGFactoryHologram.h"
#include "Hologram/FGGeoThermalGeneratorHologram.h"
#include "HypermachinesHologram.generated.h"

/** A machine that can be built over another tier of itself, or over the vanilla building it is based on. The game has this for its
 * extractors only (AFGResourceExtractorHologram). What is carried over: FHypermachinesHooks::CarryOver. */
UCLASS()
class HYPERMACHINES_API AHypermachinesHologram : public AFGFactoryHologram
{
    GENERATED_BODY()
  public:
    virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty> &OutLifetimeProps) const override;
    virtual bool IsValidHitResult(const FHitResult &Hit) const override;
    virtual bool TryUpgrade(const FHitResult &Hit) override;
    virtual AActor *GetUpgradedActor() const override { return mUpgradeTarget; }
    virtual bool CanNudgeHologram() const override { return !mUpgradeTarget && Super::CanNudgeHologram(); }

  private:
    /** CustomSerialization sends it to the server with the build, as the game's own holograms do theirs. */
    UPROPERTY(Replicated, CustomSerialization)
    TObjectPtr<AFGBuildableFactory> mUpgradeTarget;
};

/** The same for the geothermal generator, which also hands its geyser over. */
UCLASS()
class HYPERMACHINES_API AHypermachinesGeothermalHologram : public AFGGeoThermalGeneratorHologram
{
    GENERATED_BODY()
  public:
    virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty> &OutLifetimeProps) const override;
    virtual bool IsValidHitResult(const FHitResult &Hit) const override;
    virtual bool TryUpgrade(const FHitResult &Hit) override;
    virtual AActor *GetUpgradedActor() const override { return mGeneratorTarget; }
    virtual bool CanNudgeHologram() const override { return !mGeneratorTarget && Super::CanNudgeHologram(); }

  protected:
    virtual void CheckValidPlacement() override;
    virtual void ConfigureActor(AFGBuildable *Built) const override;

  private:
    /** The parent's mUpgradeTarget holds extractors only. */
    UPROPERTY(Replicated, CustomSerialization)
    TObjectPtr<AFGBuildableFactory> mGeneratorTarget;
};
