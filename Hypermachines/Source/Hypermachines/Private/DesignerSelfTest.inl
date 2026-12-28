// The Hyper Blueprint Designers' in-game checks, run instead of SelfTest.inl's when the server starts with -DesignerSelfTest
// (~/scratch/hypermachines-test/selftest-designers.sh). Test builds only: scripts/self-test.sh. Each designer is built by
// its hologram, floored on every level, saved, cleared, loaded back and built in the world. It ends with a full Flux; save and
// load that, and the next run checks it came back ("SELFTEST designers loaded").
#include "Components/StaticMeshComponent.h"
#include "EngineUtils.h"
#include "FGBlueprintSubsystem.h"
#include "FGBuildableSubsystem.h"
#include "FGCharacterPlayer.h"
#include "FGConstructDisqualifier.h"
#include "FGGameState.h"
#include "FGPlayerController.h"
#include "FGResearchManager.h"
#include "FGSchematicManager.h"
#include "GameFramework/GameModeBase.h"
#include "HAL/FileManager.h"
#include "Hologram/FGHologram.h"
#include "Misc/App.h"
#include "TimerManager.h"

struct FHypermachinesDesignerSelfTest
{
    static inline TWeakObjectPtr<UWorld> World;
    static inline TWeakObjectPtr<AFGPlayerController> Controller;
    static inline TWeakObjectPtr<AFGBuildableBlueprintDesigner> Designer;
    static inline FTimerHandle Timer;
    static inline int32 Step = 0, Passes = 0, Failures = 0, Built = 0;
    static inline double Busy = 0, Worst = 0;
    static inline int32 Frames = 0;

    static void Check(bool bPass, const FString &What)
    {
        ++(bPass ? Passes : Failures);
        UE_LOG(LogHypermachines, Display, TEXT("SELFTEST %s %s"), bPass ? TEXT("pass") : TEXT("FAIL"), *What);
    }
    static void Start(UWorld *In)
    {
        World = In;
        Step = Passes = Failures = 0;
        static FTSTicker::FDelegateHandle Ticker = FTSTicker::GetCoreTicker().AddTicker(FTickerDelegate::CreateLambda([](float) {
            const double Work = (FApp::GetDeltaTime() - FApp::GetIdleTime()) * 1000;
            Busy += Work, Worst = FMath::Max(Worst, Work), ++Frames;
            return true;
        }));
        In->GetTimerManager().SetTimer(Timer, FTimerDelegate::CreateStatic(&Next), 2.f, true, 10.f);
    }
    // Work per frame since the last call; a 30 Hz server has 33 ms.
    static void Measure(const TCHAR *When)
    {
        UE_LOG(LogHypermachines, Display, TEXT("SELFTEST load %s: %.1f ms a frame, worst %.0f ms, %d frames"), When, Busy / FMath::Max(1, Frames), Worst, Frames);
        Busy = Worst = 0, Frames = 0;
    }
    static int32 Inside() { return Designer.IsValid() ? Designer->GetBuildablesInBlueprintDesigner().Num() : -1; }

    static void Next()
    {
        constexpr int32 PerSize = 5;
        const int32 Now = Step++;
        if (Now == 0)
        {
            Measure(TEXT("empty world"));
            for (TActorIterator<AFGBuildableBlueprintDesigner> It(World.Get()); It; ++It)
            {
                Designer = *It;
                Check(It->GetBlueprintDimensions() == FIntVector(Designers().Last().Tiles) && Inside() == FMath::Cube(Designers().Last().Tiles) && It->GetStorageInventory(),
                      FString::Printf(TEXT("loaded save: %s, %s, %d buildings"), *It->GetClass()->GetName(), *It->GetBlueprintDimensions().ToString(), Inside()));
                Frame(*It, Designers().Last().Tiles, TEXT("loaded save"));
                UE_LOG(LogHypermachines, Display, TEXT("SELFTEST designers loaded, %d passed, %d failed"), Passes, Failures);
                World->GetTimerManager().ClearTimer(Timer);
                return;
            }
            Join();
            return;
        }
        const int32 Index = (Now - 1) / PerSize;
        if (Index >= Designers().Num())
        {
            Measure(TEXT("with a full Flux, settled"));
            UE_LOG(LogHypermachines, Display, TEXT("SELFTEST designers done, %d passed, %d failed"), Passes, Failures);
            World->GetTimerManager().ClearTimer(Timer);
            return;
        }
        const FDesigner &Size = Designers()[Index];
        const FString BlueprintName = FString::Printf(TEXT("SelfTest%s"), Size.Asset);
        const double Began = FPlatformTime::Seconds();
        const auto Took = [Began] { return FPlatformTime::Seconds() - Began; };
        auto *Blueprints = AFGBlueprintSubsystem::Get(World.Get());
        switch ((Now - 1) % PerSize)
        {
        case 0:
            Build(Size, Index);
            Fill(Size);
            UE_LOG(LogHypermachines, Display, TEXT("SELFTEST %s filled in %.2f s"), Size.Asset, Took());
            break;
        case 1:
        {
            Measure(*FString::Printf(TEXT("%s with %d buildings"), Size.Asset, Inside()));
            FBlueprintRecord Record;
            Record.BlueprintName = BlueprintName;
            Designer->SaveBlueprint(Record, Controller.Get());
            UE_LOG(LogHypermachines, Display, TEXT("SELFTEST %s saved in %.2f s"), Size.Asset, Took());
            break;
        }
        case 2:
        {
            const FString File = Blueprints->GetSessionBlueprintPath() / BlueprintName + TEXT(".sbp");
            UFGBlueprintDescriptor *Saved = Blueprints->GetBlueprintDescriptorByNameString(BlueprintName);
            Check(Saved && Saved->GetDimensionsOnInstance() == FIntVector(Size.Tiles),
                  FString::Printf(TEXT("%s: blueprint saved, %s, %lld bytes"), Size.Asset, Saved ? *Saved->GetDimensionsOnInstance().ToString() : TEXT("none"), IFileManager::Get().FileSize(*File)));
            Designer->DismantleCurrentBuildables(Controller.Get());
            break;
        }
        case 3:
        {
            Check(Inside() == 0, FString::Printf(TEXT("%s: cleared, %d left"), Size.Asset, Inside()));
            UFGBlueprintDescriptor *Saved = Blueprints->GetBlueprintDescriptorByNameString(BlueprintName);
            if (!Saved)
                break;
            const EBlueprintDesignerLoadResult Result = Designer->LoadBlueprintIntoDesigner(Saved, Controller.Get());
            Check(Result == EBlueprintDesignerLoadResult::BDLR_Success && Inside() == Built,
                  FString::Printf(TEXT("%s: loaded back, result %d, %d of %d buildings, %.2f s"), Size.Asset, int32(Result), Inside(), Built, Took()));
            // A blueprint too big for the vanilla Mk.3 is refused by it.
            UClass *Vanilla = Designer->GetClass()->GetSuperClass();
            const FTransform Away(FVector(-40000. - Index * 10000., 0., 50000.));
            auto *Small = CastChecked<AFGBuildableBlueprintDesigner>(AFGBuildableSubsystem::Get(World.Get())->BeginSpawnBuildable(Vanilla, Away));
            Small->FinishSpawning(Away);
            Frame(Small, 6, TEXT("vanilla Mk.3")); // the same check on the game's own
            const EBlueprintDesignerLoadResult Refused = Small->LoadBlueprintIntoDesigner(Saved, Controller.Get());
            Check(Refused == EBlueprintDesignerLoadResult::BDLR_IncorrectDimensions, FString::Printf(TEXT("%s: the vanilla Mk.3 refuses it, result %d"), Size.Asset, int32(Refused)));
            Small->Destroy();
            break;
        }
        case 4:
        {
            UFGBlueprintDescriptor *Saved = Blueprints->GetBlueprintDescriptorByNameString(BlueprintName);
            if (!Saved)
                break;
            TArray<AFGBuildable *> Placed;
            Blueprints->LoadStoredBlueprint(Saved, FTransform(FVector(0., 60000. + Index * 30000., 50000.)), Placed);
            Check(Placed.Num() == Built, FString::Printf(TEXT("%s: built in the world, %d of %d buildings, %.2f s"), Size.Asset, Placed.Num(), Built, Took()));
            if (Index + 1 < Designers().Num())
            {
                Designer->DismantleCurrentBuildables(Controller.Get());
                Designer->Destroy();
            }
            else
                Measure(TEXT("with a full Flux and its save, load and placing"));
            break;
        }
        }
    }

    static void Join()
    {
        FActorSpawnParameters Always;
        Always.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
        UClass *PlayerClass = LoadClass<AFGCharacterPlayer>(nullptr, TEXT("/Game/FactoryGame/Character/Player/Char_Player.Char_Player_C"));
        auto *Character = World->SpawnActor<AFGCharacterPlayer>(PlayerClass, FTransform(FVector(-20000., 0., 50000.)), Always);
        Controller = World->SpawnActor<AFGPlayerController>(World->GetAuthGameMode()->PlayerControllerClass, Always);
        Controller->Possess(Character);
        World->GetGameState<AFGGameState>()->SetCheatNoCost(true);
        const IConsoleVariable *Limit = IConsoleManager::Get().FindConsoleVariable(TEXT("net.MaxConstructedPartialBunchSizeBytes"));
        Check(Limit && Limit->GetInt() >= 128 * 1024, FString::Printf(TEXT("network updates of up to %d bytes allowed"), Limit ? Limit->GetInt() : 0));
        for (const FDesigner &Size : Designers())
        {
            UClass *Research = LoadResearch(Size);
            TArray<TSubclassOf<UFGSchematic>> All;
            AFGSchematicManager::Get(World.Get())->GetAllSchematics(All);
            Check(Research && All.Contains(Research) && UFGSchematic::GetCost(Research).Num() == 3, FString::Printf(TEXT("%s: research registered with its cost"), Size.Asset));
        }
    }

    // As the build gun does: the designer's own hologram, which also builds its storage.
    static void Build(const FDesigner &Size, int32 Index)
    {
        UClass *Recipe = ::Load(FString(TEXT("Recipe_")) + Size.Asset);
        const FVector At(Index * 40000., 0., 50000.);
        AFGHologram *Hologram = AFGHologram::SpawnHologramFromRecipe(Recipe, Controller->GetPawn(), At, Controller->GetPawn());
        FHitResult Hit(ForceInit);
        Hit.bBlockingHit = true;
        Hit.Location = Hit.ImpactPoint = At;
        Hit.Normal = Hit.ImpactNormal = FVector::UpVector;
        Hologram->SetHologramLocationAndRotation(Hit);
        TArray<AActor *> Children;
        Designer = Cast<AFGBuildableBlueprintDesigner>(Hologram->Construct(Children, AFGBuildableSubsystem::Get(World.Get())->GetNewNetConstructionID()));
        Hologram->Destroy();
        const double Half = Size.Tiles * 400.;
        const FObjectProperty *Property = FindFProperty<FObjectProperty>(AFGBuildableBlueprintDesigner::StaticClass(), TEXT("mStorage"));
        const auto *Storage = Designer.IsValid() ? Cast<AActor>(Property->GetObjectPropertyValue_InContainer(Designer.Get())) : nullptr;
        if (!Designer.IsValid())
        {
            Check(false, FString::Printf(TEXT("%s: not built"), Size.Asset));
            return;
        }
        const FTransform Where = Designer->GetActorTransform();
        const auto Holds = [&](double X, double Y, double Z) { return Designer->IsLocationInsideDesigner(Where.TransformPosition(FVector(X, Y, Z))); };
        Check(Designer->GetBlueprintDimensions() == FIntVector(Size.Tiles) && Designer->mFloorMeshComponent->GetInstanceCount() == Size.Tiles * Size.Tiles,
              FString::Printf(TEXT("%s: %s, %d floor tiles"), Size.Asset, *Designer->GetBlueprintDimensions().ToString(), Designer->mFloorMeshComponent->GetInstanceCount()));
        Check(Holds(Half - 50, Half - 50, Half * 2 - 50) && Holds(50 - Half, 50 - Half, 200) && !Holds(Half + 50, 0, 500) && !Holds(0, 0, Half * 2 + 200),
              FString::Printf(TEXT("%s: inside is %.0f m a side"), Size.Asset, Half / 50));
        const double Out = Storage ? -Where.InverseTransformPosition(Storage->GetActorLocation()).Y - Half : -1;
        const double Terminal = -Where.InverseTransformPosition(Designer->mTerminalMesh->GetComponentLocation()).Y - Half;
        Check(FMath::Abs(Out - 307.4) < 5 && FMath::Abs(Terminal - 346.5) < 5,
              FString::Printf(TEXT("%s: storage %.0f and terminal %.0f outside the front edge (vanilla: 307, 347)"), Size.Asset, Out, Terminal));
        Frame(Designer.Get(), Size.Tiles, Size.Asset);
        if (Index == 0)
            Miners();
    }

    // Miners in a designer, with the game's own list as a player who joins a Platform Expansion Program game has it: refused as the
    // vanilla one is, and ours let in only with that mod.
    static void Miners()
    {
        const auto Refused = [](UClass *Recipe) {
            AFGHologram *H = Recipe ? AFGHologram::SpawnHologramFromRecipe(Recipe, Controller->GetPawn(), Designer->GetActorLocation() + FVector(0, 0, 400), Controller->GetPawn()) : nullptr;
            if (!H)
                return -1;
            H->SetInsideBlueprintDesigner(Designer.Get());
            H->PostHologramPlacement(FHitResult(ForceInit));
            TArray<TSubclassOf<UFGConstructDisqualifier>> Against;
            H->GetConstructDisqualifiers(Against);
            const bool bInside = H->GetBlueprintDesigner() == Designer.Get(); // the game works it out again from where the hologram is
            H->Destroy();
            if (!bInside)
                return -1;
            return Against.Contains(UFGCDNotAllowedInBlueprint::StaticClass()) ? 1 : 0;
        };
        UClass *Vanilla = LoadClass<UObject>(nullptr, TEXT("/Game/FactoryGame/Recipes/Buildings/Recipe_MinerMk3.Recipe_MinerMk3_C"));
        for (const bool bWith : {false, true})
        {
            FHypermachinesHooks::bPretendPlatformExpansion = bWith;
            const int32 Theirs = Refused(Vanilla), Mk1 = Refused(::Load(TEXT("Recipe_HyperminerMk1"))), Flux = Refused(::Load(TEXT("Recipe_HyperminerFlux")));
            Check(Theirs == 1 && Mk1 == !bWith && Flux == !bWith,
                  FString::Printf(TEXT("miners in a designer, Platform Expansion Program %d: refused vanilla %d, Hyperminer Mk.1 %d, Flux %d"), bWith, Theirs, Mk1, Flux));
        }
        FHypermachinesHooks::bPretendPlatformExpansion = false;
    }

    // What is seen and walked on, which mDimensions doesn't size: every floor, border and cage part once, out to the edges, and a
    // floor under a player on every tile.
    static void Frame(const AFGBuildableBlueprintDesigner *Of, int32 Tiles, const FString &Name)
    {
        const FTransform Where = Of->GetActorTransform();
        TMap<FString, TSet<FIntVector>> Parts;
        FBox Bounds(ForceInit);
        TInlineComponentArray<UStaticMeshComponent *> Meshes(Of);
        for (const UStaticMeshComponent *Mesh : Meshes)
        {
            const FString Kind = GetNameSafe(Mesh->GetStaticMesh());
            if (!Kind.StartsWith(TEXT("SM_BlueprintDesigner_")) || Kind.Contains(TEXT("Legs")))
                continue;
            const FBox Box = Mesh->GetStaticMesh()->GetBoundingBox().TransformBy(Mesh->GetComponentTransform().GetRelativeTransform(Where));
            Parts.FindOrAdd(Kind).Add(FIntVector(FMath::RoundToInt(Box.GetCenter().X), FMath::RoundToInt(Box.GetCenter().Y), FMath::RoundToInt(Box.GetCenter().Z)));
            if (Kind.Contains(TEXT("Beam")) || Kind.Contains(TEXT("TopCorner")))
                Bounds += Box;
        }
        const auto Count = [&](const TCHAR *Kind) { return Parts.FindRef(FString::Printf(TEXT("SM_BlueprintDesigner_%s_01"), Kind)).Num(); };
        const int32 In = Tiles - 2;
        const double Edge = Tiles * 400. + 55, Top = Tiles * 800. + 104;
        Check(Count(TEXT("BaseCenter")) == In * In && Count(TEXT("BaseBetween")) == 4 * In && Count(TEXT("BaseCorner")) == 4 && Count(TEXT("TopCorner")) == 4 &&
                  Count(TEXT("Beam")) == 8 * In && Bounds.Max.Equals(FVector(Edge, Edge, Top), 10) && FMath::IsNearlyEqual(Bounds.Min.X, -Edge, 10) &&
                  FMath::IsNearlyEqual(Bounds.Min.Y, -Edge, 10),
              FString::Printf(TEXT("%s: frame of %d floor, %d border and %d cage parts, cage to %s"), *Name, Count(TEXT("BaseCenter")),
                              Count(TEXT("BaseBetween")) + Count(TEXT("BaseCorner")), Count(TEXT("Beam")) + Count(TEXT("TopCorner")), *Bounds.Max.ToCompactString()));
        // Past what stands in it: after a load its foundations' collision is the instance manager's, not theirs.
        FCollisionQueryParams Past;
        int32 Floored = 0;
        for (int32 Y = 0; Y < Tiles; ++Y)
            for (int32 X = 0; X < Tiles; ++X)
            {
                const FVector Tile((X + .5) * 800 - Tiles * 400, (Y + .5) * 800 - Tiles * 400, 0);
                FHitResult Hit;
                while (Of->GetWorld()->LineTraceSingleByChannel(Hit, Where.TransformPosition(Tile + FVector(0, 0, 300)), Where.TransformPosition(Tile), ECC_Pawn, Past) &&
                       Hit.GetActor() && Hit.GetActor() != Of)
                    Past.AddIgnoredActor(Hit.GetActor());
                Floored += Hit.GetActor() == Of && FMath::IsNearlyEqual(Where.InverseTransformPosition(Hit.ImpactPoint).Z, 100, 5);
            }
        Check(Floored == Tiles * Tiles, FString::Printf(TEXT("%s: a player can stand on %d of its %d tiles"), *Name, Floored, Tiles * Tiles));
    }

    // A whole floor of foundations on every level.
    static void Fill(const FDesigner &Size)
    {
        Built = 0;
        if (!Designer.IsValid())
            return;
        UClass *Foundation = LoadClass<AFGBuildable>(nullptr, TEXT("/Game/FactoryGame/Buildable/Building/Foundation/Build_Foundation_8x1_01.Build_Foundation_8x1_01_C"));
        UClass *Recipe = LoadClass<UFGRecipe>(nullptr, TEXT("/Game/FactoryGame/Recipes/Buildings/Foundations/Recipe_Foundation_8x1_01.Recipe_Foundation_8x1_01_C"));
        for (int32 Z = 0; Z < Size.Tiles; ++Z)
            for (int32 Y = 0; Y < Size.Tiles; ++Y)
                for (int32 X = 0; X < Size.Tiles; ++X)
                {
                    const FVector Local((X + .5 - Size.Tiles / 2.) * 800., (Y + .5 - Size.Tiles / 2.) * 800., 150. + Z * 800.);
                    const FTransform At = FTransform(Local) * Designer->GetActorTransform();
                    AFGBuildable *One = AFGBuildableSubsystem::Get(World.Get())->BeginSpawnBuildable(Foundation, At);
                    One->SetBuiltWithRecipe(Recipe);
                    One->SetInsideBlueprintDesigner(Designer.Get());
                    One->FinishSpawning(At);
                    Designer->OnBuildableConstructedInsideDesigner(One); // as the hologram does
                    ++Built;
                }
        Check(Inside() == Built, FString::Printf(TEXT("%s: holds %d of the %d foundations put in it"), Size.Asset, Inside(), Built));
    }
};
