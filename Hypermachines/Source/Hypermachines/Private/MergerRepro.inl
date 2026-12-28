    // Issue 3: refineries' scrap over belts, with and without a merger, into a smelter. Each line is the scrap a minute that reached the
    // smelter (its ingots x 2), beside what the rig could carry if nothing but its belts, refineries and smelter held it back.
    struct FScrapRig
    {
        FString Name;
        TArray<TWeakObjectPtr<AFGBuildableManufacturer>> Sources;
        TWeakObjectPtr<AFGBuildableManufacturer> Smelter;
        double Ideal = 0, Ingots = 0;
        int32 PerProduct = 2;                // belt-fed items in one product
        TSubclassOf<UFGItemDescriptor> ByHand; // the assembler's other part
    };
    static inline TArray<FScrapRig> Scrap;
    static bool ScrapTick(UWorld *World)
    {
        const double Now = World->GetTimeSeconds();
        const bool bOpen = !bWarm && Now - Started > 20, bReport = bWarm && Now - WindowStart >= 30;
        for (FScrapRig &Rig : Scrap)
        {
            for (auto &Source : Rig.Sources)
                if (AFGBuildableManufacturer *M = Source.Get())
                {
                    Stock(M);
                    if (M->GetOutputInventory()->IsValidIndex(1))
                        M->GetOutputInventory()->RemoveAllFromIndex(1); // the water; the scrap goes by belt
                }
            AFGBuildableManufacturer *S = Rig.Smelter.Get();
            if (!S)
                continue;
            if (Rig.ByHand)
                S->GetInputInventory()->AddStack(FInventoryStack(100000, Rig.ByHand), true);
            Rig.Ingots += AtIndex(S->GetOutputInventory(), 0);
            S->GetOutputInventory()->RemoveAllFromIndex(0);
            if (bReport)
            {
                FString Held;
                for (auto &Source : Rig.Sources)
                    Held += FString::Printf(TEXT(" %d"), Source.IsValid() ? AtIndex(Source->GetOutputInventory(), 0) : -1);
                const double Got = Rig.Ingots * Rig.PerProduct / (Now - WindowStart) * 60;
                UE_LOG(LogHypermachines, Display, TEXT("REPRO %-62s ideal %7.0f  got %7.0f (%5.1f%%)  smelter holds %d, refineries hold%s"), *Rig.Name, Rig.Ideal, Got, 100 * Got / Rig.Ideal,
                       AtIndex(S->GetInputInventory(), 0), *Held);
            }
            if (bOpen || bReport)
                Rig.Ingots = 0;
        }
        if (bReport)
            UE_LOG(LogHypermachines, Display, TEXT("REPRO window done, %.1f fps"), 1 / FMath::Max(World->GetDeltaSeconds(), 1e-6f));
        if (bOpen || bReport)
            bWarm = true, WindowStart = Now;
        return true;
    }
    static void ScrapRepro(AHypermachinesSubsystem *Store)
    {
        UWorld *World = Store->GetWorld();
        Scrap.Reset(), bWarm = false;
        const TSubclassOf<UFGRecipe> ScrapRecipe = VanillaRecipe(TEXT("OilRefinery/Recipe_AluminumScrap"));
        const TSubclassOf<UFGRecipe> Ingot = VanillaRecipe(TEXT("AlternateRecipes/New_Update3/Recipe_PureAluminumIngot"));
        UClass *Merger = LoadClass<UObject>(nullptr, *(FString(VanillaFactory) + TEXT("CA_Merger/Build_ConveyorAttachmentMerger.Build_ConveyorAttachmentMerger_C")));
        UClass *Priority = LoadClass<UObject>(nullptr, *(FString(VanillaFactory) + TEXT("CA_MergerPriority/Build_ConveyorAttachmentMergerPriority.Build_ConveyorAttachmentMergerPriority_C")));
        AActor *Near = nullptr;
        for (TActorIterator<AFGResourceNode> It(World); It && !Near; ++It)
            Near = *It;
        UE_LOG(LogHypermachines, Display, TEXT("REPRO classes: %s %s %s %s"), *GetNameSafe(ScrapRecipe), *GetNameSafe(Ingot), *GetNameSafe(Merger), *GetNameSafe(Priority));
        if (!Near)
            return;
        const FVector Base = Near->GetActorLocation() + FVector(0, 0, 15000);
        int32 Spot = 0;
        // A belt tier 1 to 6, or a Flux at a rate above 6.
        const auto Join = [&](float Rate, UFGFactoryConnectionComponent *From, UFGFactoryConnectionComponent *To) {
            const int32 Tier = Rate == 60000.f ? 4 : /* 60001: a Flux at 60k */ Rate == 90000.f ? 5 : Rate == 120000.f ? 6 : 7;
            UClass *Class = LoadClass<UObject>(nullptr, *FString::Printf(TEXT("/Hyperbelt/Build_HyperbeltMk%d.Build_HyperbeltMk%d_C"), Tier, Tier));
            AFGBuildableConveyorBelt *B = Belt(World, Class, From, To);
            const bool bOk = B && (Tier < 7 || SetFluxBeltSpeed(World, B, Rate));
            if (!bOk)
                UE_LOG(LogHypermachines, Error, TEXT("REPRO belt failed: %s from %s to %s"), *GetNameSafe(Class), *GetNameSafe(From), *GetNameSafe(To));
        };
        const auto Rig = [&](const TCHAR *Name, int32 Refineries, UClass *Via, float In, float Out, const TCHAR *SmelterAsset, double Ideal) {
            const FVector At = Base + FVector(0, 12000 * Spot++, 0);
            FScrapRig &R = Scrap.AddDefaulted_GetRef();
            R.Name = Name, R.Ideal = Ideal;
            AFGBuildableFactory *S = Machine(World, SmelterAsset, At + FVector(4000, 0, 0), nullptr, Ingot);
            if (IsFlux(S))
                SetRate(Store, S, 240000.f);
            R.Smelter = Cast<AFGBuildableManufacturer>(S);
            AFGBuildable *Join1 = Via ? Spawn(World, Via, At, [](AFGBuildable *) {}) : nullptr;
            for (int32 I = 0; I < Refineries && S; ++I)
            {
                AFGBuildableFactory *Source = Machine(World, TEXT("HyperrefineryMk6"), At + FVector(-4000, (I - (Refineries - 1) * .5f) * 4000, 0), nullptr, ScrapRecipe);
                R.Sources.Add(Cast<AFGBuildableManufacturer>(Source));
                if (Source)
                    Join(Join1 ? In : Out, Port(Source, EFactoryConnectionDirection::FCD_OUTPUT), Port(Join1 ? (AActor *)Join1 : S, EFactoryConnectionDirection::FCD_INPUT));
            }
            if (Join1 && S)
                Join(Out, Port(Join1, EFactoryConnectionDirection::FCD_OUTPUT), Port(S, EFactoryConnectionDirection::FCD_INPUT));
        };
        const TCHAR *Mk6 = TEXT("HypersmelterMk6"), *Flux = TEXT("HypersmelterFlux");
        Rig(TEXT("A. 1 refinery, no merger, 190k belt, Mk.6 smelter"), 1, nullptr, 0, 190000, Mk6, 90000);
        Rig(TEXT("B. 2 refineries, 190k + 190k merged onto 190k, Mk.6 smelter"), 2, Merger, 190000, 190000, Mk6, 120000);
        Rig(TEXT("C. 2 refineries, 190k + 190k merged onto 190k, Flux smelter"), 2, Merger, 190000, 190000, Flux, 180000);
        Rig(TEXT("D. 2 refineries, 90k + 90k merged onto 190k, Mk.6 smelter"), 2, Merger, 90000, 190000, Mk6, 120000);
        Rig(TEXT("E. 2 refineries, 90k + 90k merged onto 190k, Flux smelter"), 2, Merger, 90000, 190000, Flux, 180000);
        Rig(TEXT("F. 2 refineries, 60k + 60k merged onto 190k, Mk.6 smelter"), 2, Merger, 60000, 190000, Mk6, 120000);
        Rig(TEXT("G. 2 refineries, 120k + 120k merged onto 190k, Flux smelter"), 2, Merger, 120000, 190000, Flux, 180000);
        Rig(TEXT("H. as C with a priority merger"), 2, Priority, 190000, 190000, Flux, 180000);
        Rig(TEXT("I. 1 refinery, 190k through a merger onto 190k, Mk.6 smelter"), 1, Merger, 190000, 190000, Mk6, 90000);
        Rig(TEXT("J. 3 refineries, 60k x 3 merged onto 190k, Flux smelter"), 3, Merger, 60000, 190000, Flux, 180000);
        for (int32 Copy = 1; Copy <= 6; ++Copy)
            Rig(*FString::Printf(TEXT("K%d. as I"), Copy), 1, Merger, 190000, 190000, Mk6, 90000);
        // The assembler line of issue 3: 2 constructors, a merger, a lift into a lift, the assembler. Reinforced plates have
        // their recipe's shape, 1 by belt to 2 of the other part, so a Mk.6 wants 60,000 plates a minute. Lifts 0: one belt instead.
        const TSubclassOf<UFGRecipe> Plate = VanillaRecipe(TEXT("Constructor/Recipe_IronPlate")), Reinforced = VanillaRecipe(TEXT("Assembler/Recipe_IronPlateReinforced"));
        AFGBuildable *Probe = Spawn(World, Merger, Base - FVector(30000, 0, 0), [](AFGBuildable *) {});
        const FVector MergerOut = Port(Probe, EFactoryConnectionDirection::FCD_OUTPUT)->GetComponentLocation() - Probe->GetActorLocation();
        UE_LOG(LogHypermachines, Display, TEXT("REPRO classes: %s %s"), *GetNameSafe(Plate), *GetNameSafe(Reinforced));
        const auto Lift = [&](UFGFactoryConnectionComponent *From, UFGFactoryConnectionComponent *To, const FVector &At, float Up) -> AFGBuildableConveyorLift * {
            UClass *Class = LoadClass<UObject>(nullptr, TEXT("/Hyperbelt/Build_HyperliftMk7.Build_HyperliftMk7_C"));
            const auto *Top = FindFProperty<FStructProperty>(AFGBuildableConveyorLift::StaticClass(), TEXT("mTopTransform"));
            AFGBuildableConveyorLift *Out = nullptr;
            if (Class && Top && From)
                Spawn(World, Class, At, [&](AFGBuildable *Built) {
                    Out = Cast<AFGBuildableConveyorLift>(Built);
                    *Top->ContainerPtrToValuePtr<FTransform>(Out) = FTransform(FVector(0, 0, Up));
                    Out->GetConnection0()->SetDirection(EFactoryConnectionDirection::FCD_INPUT);
                    Out->GetConnection1()->SetDirection(EFactoryConnectionDirection::FCD_OUTPUT);
                    Out->GetConnection0()->SetConnection(From);
                    if (To)
                        Out->GetConnection1()->SetConnection(To);
                });
            if (!Out)
                UE_LOG(LogHypermachines, Error, TEXT("REPRO belt failed: lift %s"), *GetNameSafe(Class));
            return Out;
        };
        const auto LiftRig = [&](const TCHAR *Name, const TCHAR *SourceAsset, TSubclassOf<UFGRecipe> SourceRecipe, int32 Sources, float In, float Out, int32 Lifts, const TCHAR *UserAsset,
                                 TSubclassOf<UFGRecipe> UserRecipe, double Ideal) {
            const FVector At = Base + FVector(0, 12000 * Spot++, 0);
            FScrapRig &R = Scrap.AddDefaulted_GetRef();
            R.Name = Name, R.Ideal = Ideal;
            AFGBuildableFactory *User = Machine(World, UserAsset, At + FVector(4000, 0, 0), nullptr, UserRecipe);
            if (!User)
                return;
            if (IsFlux(User))
                SetRate(Store, User, 240000.f);
            R.Smelter = Cast<AFGBuildableManufacturer>(User);
            if (UserRecipe == Reinforced)
            {
                const TArray<FItemAmount> Parts = UFGRecipe::GetIngredients(User, UserRecipe);
                R.PerProduct = Parts[0].Amount, R.ByHand = Parts[1].ItemClass;
            }
            UFGFactoryConnectionComponent *Into = Port(User, EFactoryConnectionDirection::FCD_INPUT);
            constexpr float Drop = 800.f;
            const FVector Start = Into->GetComponentLocation() + (Lifts ? FVector(0, 0, Drop * Lifts) : FVector(-3000, 0, 0));
            AFGBuildable *Join1 = Spawn(World, Merger, Start - MergerOut, [](AFGBuildable *) {});
            for (int32 I = 0; I < Sources; ++I)
            {
                AFGBuildableFactory *Source = Machine(World, SourceAsset, At + FVector(-4000, (I - (Sources - 1) * .5f) * 4000, 0), nullptr, SourceRecipe);
                R.Sources.Add(Cast<AFGBuildableManufacturer>(Source));
                if (Source)
                    Join(In, Port(Source, EFactoryConnectionDirection::FCD_OUTPUT), Port(Join1, EFactoryConnectionDirection::FCD_INPUT));
            }
            UFGFactoryConnectionComponent *From = Port(Join1, EFactoryConnectionDirection::FCD_OUTPUT);
            if (!Lifts)
                Join(Out, From, Into);
            AFGBuildableConveyorLift *Last = nullptr;
            for (int32 I = 0; I < Lifts; ++I)
            {
                Last = Lift(From, I == Lifts - 1 ? Into : nullptr, Start - FVector(0, 0, Drop * I), -Drop);
                if (!Last)
                    return;
                From = Last->GetConnection1();
            }
            if (Last)
            {
                const bool bSpeed = SetFluxBeltSpeed(World, Last, Out);
                UE_LOG(LogHypermachines, Display, TEXT("REPRO lifts of %s: speed set %d, length %.0f, %.0f a minute, ends %.0f from the port, joined %d"), Name, bSpeed, Last->GetLength(), Last->GetSpeed() / 2,
                       FVector::Dist(Last->GetConnection1()->GetComponentLocation(), Into->GetComponentLocation()), Last->GetConnection1()->IsConnected() && Last->GetConnection0()->IsConnected());
            }
        };
        const TCHAR *Constructor = TEXT("HyperconstructorMk5"), *Assembler = TEXT("HyperassemblerMk6"), *Refinery = TEXT("HyperrefineryMk6");
        LiftRig(TEXT("L. 2 constructors, 30k + 30k merged, 2 lifts at 60k, assembler"), Constructor, Plate, 2, 30000, 60000, 2, Assembler, Reinforced, 60000);
        LiftRig(TEXT("M. as L with a 60k belt instead of the lifts"), Constructor, Plate, 2, 30000, 60001, 0, Assembler, Reinforced, 60000);
        LiftRig(TEXT("N. as L with every Flux at 190k"), Constructor, Plate, 2, 190000, 190000, 2, Assembler, Reinforced, 60000);
        LiftRig(TEXT("O. 2 refineries, 190k + 190k merged, 2 lifts at 190k, Flux smelter"), Refinery, ScrapRecipe, 2, 190000, 190000, 2, Flux, Ingot, 180000);
        LiftRig(TEXT("P. as O with 1 lift"), Refinery, ScrapRecipe, 2, 190000, 190000, 1, Flux, Ingot, 180000);
        LiftRig(TEXT("Q. 1 refinery, 190k through a merger, 2 lifts at 190k, Mk.6 smelter"), Refinery, ScrapRecipe, 1, 190000, 190000, 2, Mk6, Ingot, 90000);
        Started = WindowStart = World->GetTimeSeconds();
        FTSTicker::GetCoreTicker().AddTicker(FTickerDelegate::CreateLambda([World = TWeakObjectPtr<UWorld>(World)](float) { return World.IsValid() && ScrapTick(World.Get()); }));
    }
