// What the subsystem's tick costs by the number of machines, instead of the other checks when the server starts with -TickSelfTest.
// Test builds only (scripts/self-test.sh).
struct FHypermachinesTickSelfTest
{
    static void Run(AHypermachinesSubsystem *Subsystem)
    {
        UWorld *World = Subsystem->GetWorld();
        const TSubclassOf<UFGRecipe> Ingot = LoadClass<UFGRecipe>(nullptr, TEXT("/Game/FactoryGame/Recipes/Smelter/Recipe_IngotIron.Recipe_IngotIron_C"));
        TArray<AActor *> Machines;
        const auto Measure = [&](const TCHAR *What) {
            double Best = MAX_dbl, Sum = 0;
            constexpr int32 Rounds = 60;
            for (int32 I = 0; I < Rounds; ++I)
            {
                const double Start = FPlatformTime::Seconds();
                Subsystem->Tick(1.f / 60);
                const double Took = (FPlatformTime::Seconds() - Start) * 1000;
                Best = FMath::Min(Best, Took), Sum += Took;
            }
            UE_LOG(LogHypermachines, Display, TEXT("SELFTEST tick, %d %s: %.3f ms average, %.3f ms best"), Machines.Num(), What, Sum / Rounds, Best);
        };
        Measure(TEXT("machines"));
        for (const TCHAR *Tier : {TEXT("Mk6"), TEXT("Flux")})
        {
            UClass *Class = LoadClass<AFGBuildable>(nullptr, *FString::Printf(TEXT("/Hypermachines/Build_Hypersmelter%s.Build_Hypersmelter%s_C"), Tier, Tier));
            for (const int32 Count : {100, 250, 500, 1000, 2000})
            {
                while (Machines.Num() < Count)
                {
                    const FTransform At(FVector(Machines.Num() % 50 * 1000., Machines.Num() / 50 * 1000., 200000.));
                    AFGBuildable *One = AFGBuildableSubsystem::Get(World)->BeginSpawnBuildable(Class, At);
                    One->FinishSpawning(At);
                    CastChecked<AFGBuildableManufacturer>(One)->SetRecipe(Ingot);
                    Machines.Add(One);
                }
                Measure(Tier);
            }
            for (AActor *One : Machines)
                One->Destroy();
            Machines.Reset();
        }
        UE_LOG(LogHypermachines, Display, TEXT("SELFTEST tick done"));
    }
};
