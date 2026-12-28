# The battle's rules (src/ct/battle/*.c): routines without a native form

Each is merged into the routine named, or left out for the reason given. The lots add theirs in `areas/battle_attacks.md`, `areas/battle_enemies.md` and
`areas/battle_party.md`; what is listed here need not be listed there again.

## Merged

- `C1:8003` BattleGiveOutside: the field calls what it wants by name (battle.h)
- `C1:C90B` BattleMultiply: the arithmetic of C
- `C1:C92A` BattleDivide: the arithmetic of C
- `C1:FDBF` BattleFarMultiply: the arithmetic of C
- `C1:FDC3` BattleFarStoreItem: BattleAddItem is called itself
- `C1:FDC7` BattleFarMemberAttacks: BattleMemberAttack is called itself
- `C1:FDCB` BattleFarRandom: BattleRandomBetween is called itself
- `C1:FDCF` BattleFarReturnItem: BattleGiveBackChosenItem is called itself
- `C1:CFC2` BattleItemMoneyService: the services have their own names (battle.h)
- `C1:CE36` BattleListWeaponsAndSetUpFigures: merged into BattleSetUp
- `C1:B3BB` BattleClearEnemyMarks, `C1:B3D2` BattleMarkEnemiesMet: tell_who_remains (battle_main.c). The marks are byte 7 of the field's records
  (`battle_enemy_records`), and C0:07EC takes an enemy without any off the map
- `FD:B121` BattleNoteEnemyKinds: the display reads Fighter.enemy_kind itself
- `C1:CFBE` BattleEnemyTurnUnused: nothing reaches it

`battle_arithmetic.c` and `battle_services.c` have no native file for it.

## Left out: nothing reaches them, or no data uses them

- `C1:BC62` BattleWeaponChange: nothing reaches it
- `C1:BC60` BattleWeaponChangeSkipped: a bare return
- `C1:BCE0` BattleWeaponChangeEnd: a bare return
- `C1:BF81` BattleLoadStep17: nothing reaches it
- `C1:B70D` BattleMenuNothing: a bare return
- `C1:C731` BattleAreaNothing: a bare return
- `C1:C736` BattleSearchByDistance: no area in the data is sought by distance
- `C1:D370` BattleKindNothing: no step has its kind
- `C1:D48F` BattleKindUnused: no step has its kind
- `C1:D4F3` BattleKindClearStateBit6: no item has its kind
- `C1:D507` BattleKindUnusedReturn: a bare return
- `C1:EA9C` BattleEffectsUnusedReturn: a bare return
- `C1:EB49` BattleGiveBackByMagicPower: nothing reaches it
- `C1:F036` BattleEffectRestore: no effect in the data has its kind
- `C1:F1EF` BattleEffectSetBits: no effect in the data has its kind
- `C1:D1A0` BattleFetchStepPairUnused: nothing reaches it
- `C1:D1CF` BattleFetchStepPairUnusedAgain: nothing reaches it
- `C1:E895` BattleFetchMissKind: nothing reaches it
- `C1:E89B` BattleDrainDone: a bare return
- `C1:DE83` BattleDamageDone: a bare return
- `C1:E8E1` BattleUnusedReturn: a bare return
- `C1:C09A` BattleThreeFifthsOf: nothing reaches it
- `C1:C0DC` BattleThreeFifthsOfWord: nothing reaches it
- `C1:C119` BattleFourFifthsOf: nothing reaches it
- `C1:C150` BattleFourFifthsOfWord: nothing reaches it
- `C1:C182` BattleTenthOf: nothing reaches it
- `C1:EFD3` BattleAddItemToMenu: nothing reaches it
- `C1:E07B` BattleStartThirdRowCountdown: nothing gives a state of ROW_HOLDS
- `C1:E0F4` BattleStateCountdownDone: a bare return
- `C1:8A9D` BattleTimerUnusedFirst: no state starts this timer
- `C1:8A9E` BattleTimerUnusedSecond: no state starts this timer
- `C1:8C08` BattleTimerUnusedThird: no state starts this timer
- `C1:AED3` BattleBringBackHiddenEnemy: nothing reaches it
- `C1:AE0D` BattleTargetTakeNone: nothing reaches it
- `C1:F9EA` BattleRewardsUnusedReturn: a bare return
- `FD:B200` BattleFiguresRaised: a bare return
- `C1:CF51` BattlePieceNothing: a bare return
- `C1:CF52` BattlePieceIndexUnused: nothing reaches it
- `C1:9045` BattleConditionTime: no script has it
- `C1:918E` BattleConditionByteHasBit: no script has it
- `C1:92A3` BattleConditionSameHeight: no script has it
- `C1:9314` BattleConditionDirection: no script has it
- `C1:938D` BattleConditionWayFree: no script has it
- `C1:9514` BattleConditionHitByKind: no script has it
- `C1:95D6` BattleConditionAlwaysAgain: no script has it
- `C1:9652` BattleConditionAlwaysThird: no script has it
- `C1:96D4` BattleConditionMemberNeverHolds: no script has it
- `C1:9728` BattleConditionPlaceEmpty: no script has it
- `C1:975C` BattleConditionNever: no script has it
- `C1:97C0` BattleConditionMarked: no script has it
- `C1:97D5` BattleConditionWaitLength: no script has it
- `C1:9B46` BattleScriptNothing3: no script has it
- `C1:9B48` BattleScriptRepeat: no script has it
- `C1:9B8C` BattleScriptNothing6: no script has it
- `C1:9C6E` BattleScriptNothing8: no script has it
- `C1:9C6F` BattleScriptLeave: no script has it
- `C1:9E62` BattleScriptNothing14: no script has it
- `C1:A14E` BattleScriptChangeWait: no script has it
- `C1:98C4` BattleActionCheckNothing3: no script has it
- `C1:9960` BattleActionCheckNothing5: no script has it
- `C1:9961` BattleActionCheckNothing6: no script has it
- `C1:9966` BattleActionCheckNothing8: no script has it
- `C1:9967` BattleActionCheckLeave: no script has it
- `C1:997F` BattleActionCheckNothing14: no script has it
- `C1:995F` BattleActionCheckUnreached: nothing reaches it
- `C1:A411` BattleTargetEverybody: no script names it
- `C1:A541` BattleTargetMemberAnyStateByte1: no script names it
- `C1:A54B` BattleTargetMemberAnyStateByte2: no script names it
- `C1:A555` BattleTargetMemberAnyStateByte3: no script names it
- `C1:A55F` BattleTargetMemberAnyStateByte4: no script names it
- `C1:A569` BattleTargetMemberAnyStateByte5: no script names it
- `C1:A5A3` BattleTargetMemberStopped: no script names it
- `C1:A5D3` BattleTargetMemberConfused: no script names it
- `C1:A603` BattleTargetMemberStateByte5Bit2: no script names it
- `C1:A633` BattleTargetMemberStateByte5Bit6: no script names it
- `C1:A663` BattleTargetMemberStateByte4Bit4: no script names it
- `C1:A693` BattleTargetMemberRecordByte1Bit3: no script names it
- `C1:A7A9` BattleTargetOthersAnyStateByte1: no script names it
- `C1:A7E5` BattleTargetEnemiesAnyStateByte1: no script names it
- `C1:A819` BattleTargetOthersAnyStateByte2: no script names it
- `C1:A855` BattleTargetEnemiesAnyStateByte2: no script names it
- `C1:A889` BattleTargetOthersAnyStateByte3: no script names it
- `C1:A8C5` BattleTargetEnemiesAnyStateByte3: no script names it
- `C1:A8F9` BattleTargetOthersAsleep: no script names it
- `C1:A935` BattleTargetOthersStopped: no script names it
- `C1:A971` BattleTargetOthersConfused: no script names it
- `C1:A9AD` BattleTargetOthersStateByte5Bit6: no script names it
- `C1:A9E9` BattleTargetOthersStateByte1Bit1: no script names it
- `C1:AA25` BattleTargetOthersRecordByte19Bit0: no script names it
- `C1:AA61` BattleTargetWeakestOtherEnemy: no script names it
- `C1:AB03` BattleTargetEnemyReserved: no script names it
- `C1:AB4E` BattleTargetMemberPlace1: no script names it
- `C1:AB59` BattleTargetMemberPlace2: no script names it
- `C1:AB64` BattleTargetMemberPlace3: no script names it
- `C1:AB6F` BattleTargetEnemyPlace1Again: no script names it
- `C1:AB7A` BattleTargetEnemyPlace2Again: no script names it
- `C1:AB85` BattleTargetEnemyPlace3Again: no script names it
- `C1:AB90` BattleTargetEnemyPlace4Again: no script names it

## Left out inside of other routines

- `C1:8006` BattleMain: the button of the second controller that beats all enemies, off in the game as sold; the switch that holds all timers but the
  last ($7EAF25), which nothing sets; the weapons put back from the list of the menu, which no longer change in a battle
- `C1:E0F5` BattleAttackStrength: the kinds 7 to 10 of a strike's strength, which no step has
- `FD:B7EB` BattleStartWaits, `C1:8006` BattleMain, `FD:ABA2` BattleCollectSpoils: the mark of an enemy who does not count for the victory and leaves
  nothing. It is taken from the high byte of his most magic points, which are 0 for every enemy, so nobody ever has it
