# Plan: finish the matching decompilation

The one plan for the remaining work. Read it completely, then `CLAUDE.md`, then the memory index (`MEMORY.md`,
loaded at session start) before touching code. It replaces the earlier plans (big units, asm leftovers, PARTIAL
cleanup, library decompilation) and the handover notes; their history is in git.

Reference docs, kept current by tools (never edit their generated parts by hand):

| doc | what | regenerate |
|---|---|---|
| `docs/asm-leftovers.md` | every game function still `INCLUDE_ASM`, with its `Parked:` note; a hand-kept table of structural blockers at the top | `tools/leftovers.py game --update docs/asm-leftovers.md` |
| `docs/sdk-leftovers.md` | the library reference: open functions, how to work on lib units, levers, notes per unit, search history | `tools/leftovers.py lib --update docs/sdk-leftovers.md` |
| `docs/partials.md` | the header-cleanup report (PARTIAL markers, stand-ins, mechanisms, class readiness); its trend table is hand-kept, one row per cleanup merge | `tools/partials.py --update docs/partials.md` |
| `README.md` | the progress table | `tools/progress.py --update README.md` |

## Keeping the docs current

The generated parts come from the sources (`Parked:` notes, `PARTIAL`/`MATCH` comments), so they go stale with
every change that is merged without regenerating. Regenerating all four takes about 10 seconds:

    .venv/bin/python tools/leftovers.py game --update docs/asm-leftovers.md
    .venv/bin/python tools/leftovers.py lib --update docs/sdk-leftovers.md
    .venv/bin/python tools/partials.py --update docs/partials.md
    .venv/bin/python tools/progress.py --update README.md
    git status --short docs/ README.md

- **After every merge into `main`** (unit chunks, finished units, cleanup batches, library work, docs or tool
  changes): run the block on `main`, then commit what changed as `docs: regenerate leftovers and progress`.
- **At session start**, before any work: run the block. If anything changes, the docs were stale: commit it first,
  so the session starts from current docs.
- **Hand-kept parts**, updated in the same merge as the change that affects them:

  | part | update when |
  |---|---|
  | "Where things stand" and the work table below (this file) | a work item finishes or the order changes; at the end of every session (numbers and date). Drop a unit from the work table once it has no unparked function left: `tools/partials.py` reads the table to tell which owners are in progress. |
  | the blocker table at the top of `docs/asm-leftovers.md` | a blocker is found or resolved |
  | `docs/sdk-leftovers.md` "Working on a library unit", "Levers", "Notes per unit" | a library lever or finding appears, or a note there no longer holds (e.g. a listed function got matched) |
  | `docs/sdk-leftovers.md` "Search history" | after a permuter sweep over the library |
  | `docs/partials.md` trend table | one row per cleanup merge (`partials.py --summary` before and after) |
  | `CLAUDE.md` | a tool, rule or toolchain fact changes |

## Where things stand (2026-12-17)

- **Progress (`tools/check.sh`):** 12270 functions decompiled in 678 files, 666 files complete; libraries 955 of 989
  in 159 files, 153 complete. (Its totals count hand-written library units as done.)
- **Game:** 7 functions still `INCLUDE_ASM` in 6 units, all parked: Camp setMapCardWin 7 (dead initialisers on the
  ref's locals, user decision 2026-11-19; left: two spill slots, the outer loop's i needs pseudo >= 313) and setTechWin
  27, DispList _drawOT 59, shape pppVu1ShapeDraw 4, and the blocked WorldEnv, Rcf, RcfCD (gcse hash order; RcfCD's
  draft does not build: an extern/static clash). sddrv_ee's `.bss` stays blocked. Data-only game units without a
  source: none left (the cod/* and common entries are not units).
- **Libraries:** parked: memcpy, memset, memmove, kprintf2 _sceSnprintf. Data-only units left without a source:
  errno and sn___infinity (globals: no owner provable), SN_LOADED_RELMODS and __CTOR_LIST__ (linker/libsn tables),
  __FRAME_BEGIN__0 and _GLOBAL__F_0build.cppF7aaaa (EH frame tables: would need -fexceptions), __malloc_av_ (malloc's
  .data, no source for malloc yet), impure_data's .data.
- **Header cleanup:** PARTIAL 43 (34 in 24 headers, 9 in 8 .cpp), 4 foreign stand-ins in 3 files, 0 duplicate
  classes, 548 mechanism sites (0 untagged). `tools/partials.py --queue` has only the R1/R2 gate items. Line markers
  that differ from the original's (build/com-scripts/hcmp.py, fixed 2026-12-17: the .mdebug's file state carries over
  between functions; it matches header names case-sensitively, 6 units spell "GPrim.h"): Task.h 24, CollBody.h 3,
  Gprim.h 26, Drawable.h 45, Com.h 18. Open: DeFocus.h as a whole (63), ALIGN's Com.h:102/103 (2 functions; the
  original names its parameter `value`), CModel's and CAtWaterPrim's constructors (direct layer stores in the
  original, Drawable.h:413), Gprim.cpp's makePkt 969/110 counts, 10 2D markers and 6 Fnt.h sites (tried).
- **2026-12-17 (later): header cleanup run (user decisions).** CollBody.h on the original's lines 77-153 (the 3-arg
  setDamagePlane before the norm one), its callers on the inlines (friend class CPlayer gone): 134 -> 3. Task.h on the
  original's lines with the free inline TQ2FRAME (26-30, name ours) and getFrameRateF on it, ~25 units on
  getFrameRateF/TQ2FRAME/isActive/isVisible: 612 -> 24. Gprim.h's class bodies on the original's lines and CDrawable()
  storing m_iFlag/m_nZ (CGPrim, CSemiModel, CModel drop theirs): Gprim.h 331 -> 26, Drawable.h 132 -> 45. Levers in
  memory inline-form-from-markers.
- **2026-12-17: pool run (data-only units, Com.h) and two tool changes (user decisions).** Data from source for the
  data-only units: libppp sin_t, md1, KeDMat, pppfunctbl, draw_ws (hand-written .s), draw_w's .bss, Game/Player
  PlayerAnim and PlayerAttack (.cpp), lib s_infconst, s_lib_ver, _ctype_, lib/table (libat3dec), impure_data's
  .rodata. configure.py accepts data-only .cpp and .s sources. tools/split_objects.py: (1) unnamed .bss after a -g C
  object belongs to a following hand-written asm object (draw_ws starts 0x200 earlier); (2) objects without debug
  info own the local data symbols after their gcc2_compiled. marker (blanks.12/zeroes.13, lconv, huge,
  __SN_Libsn_version_v26 into their objects; impure_data's .data split into 9 objects); retail split regenerated,
  its starts re-measured with retail_units scan/switch. cleanup/com-unify-4: differing Com.h markers 53 -> 23
  (MODIFY_FLAG's 121 marker only at a block's first statement: memory inline-form-from-markers). Pool workers can't
  commit here: memory pool-commits-via-user. The usage gate has no data (no ~/.claude/usage-latest.json): fixed pool
  of 3. .claude/agents/decomp-worker.md still names the old machine's paths (/home/alex/khrecom): briefs override them.
- **2026-11-19/20: new machine (Ubuntu 26.04 WSL), pool runs, mostly header cleanup.** Setup: binutils 2.42 in
  ~/opt (the distro's 2.45 reads `$t0`-`$t3` as `$12`-`$15` under eabi), a wibo watchdog (Ps2EeAs/ee-gcc deadlocks);
  memory note local-toolchain-setup. The ~80 memory notes the levers index names are not on this machine. Merged
  (each with the gate): CtdMan.h, Player.h (CPlayer as the ref class; outside readers on its accessors, user decision),
  PackMan.h's GS inlines 117-128, Drawable.h, LightData.h and AttackKind.h (headers the original's .mdebug proves;
  LightData/AttackKind names ours, user decisions), small-header batches 1-4, pppPart.h (25 -> 0 PARTIAL), the Map.h
  structure, the Str.h unification (Str.h/StrPrim.h/Fnt.h on their lines, GraphDef.h, DebugProcInfo.h/StrPrim.h
  includers as the original's), the Com.h unification (inlines on 59-139, TaskMainParam in Task.h, open-coded flag/angle
  expressions replaced where code-identical: differing Com.h markers 705 -> 53; TEST_FLAG/MODIFY_FLAG templates), the 2D
  headers (2DDef.h, C2DBaseList in 2DBase.h, Player.h with the original's 17 includes in 127 of its 130 units, all ten
  2D headers' includer sets = the original's, 229 of 232 units in the original's 2D type order), PlayerGauge.h/
  PlayerControl.h lines, 91 empty-string/prize-message placeholders gone. Open: TitleReportDllStarter and MainTaskFactory
  (DLL/viewer headers we lack), CollBody.h's line layout (cbmap in build/progress/cleanup-collbody-detect.md),
  CollAttack's three functions' local names, VSYNC2TQ's Camera/PadIO sites (left by the user), 10 2D line-marker
  differences, the 6 Fnt.h sites and 53 Com.h ones that need more than an inline swap. Records: build/progress/cleanup-*.md.
- **2026-11-10 (evening): pool run (3 workers, 7 parked units + 2 cleanups).** Matched: Game/Map init (82 -> 0: the
  original's line markers and block tree, the ref's xmin..zmax initialised, user decision) and disp (709 -> 0: laid
  out on lines 1250-1585 with the ref's variables, the bounding-box kick as an inline, a CMapGrid& reference), CSky
  ctor/main without mechanisms; System/Math3D InvMatrix (90 -> 0: `INT n = 4` as every loop bound, user decision).
  Map and Math3D are complete. Unchanged, notes corrected: Camp 27/23, DispList _drawOT 59 (loop.c and global-alloc,
  two independent causes), shape pppVu1ShapeDraw 4 (a write to sp's register cannot be the cause), graphdev
  sceGsSetDefDispEnv 21 (a pre-reload dependence), memcpy 11 / memset 12 / memmove 31 (cse and reload never turn a
  cheap CONST_INT into a copy). Cleanups: Game/CardKind.h (static cardDataTbl + CARD inlines, 23 table copies gone,
  user request) and System/Math3D.h (_sqrtf/_fabsf, 38 copies gone); partials.py skips a header's static const
  initializer in the string check. Every remaining item has had a worker this run.
- **2026-11-10 (afternoon): Coord.h unification, 4 cleanup steps, all merged (user decision: full, step by step).**
  System/Coord.h now holds the original's Coord.h on its lines: FVECTOR/IVECTOR/FMATRIX, F_UL/G_*, FVECTOR2, CCoord,
  CCoords, the ref's sceVu0 declarations and conversion operators, the free matrix inlines 340-643 and every member
  inline; the original's System/Graphic/VuCode/vu0.h (no ref file) is back with its inlines on lines 15-820. About
  130 local helpers and declaration copies across ~150 files replaced; functions with differing Coord.h line markers
  314 -> 26, vu0.h 125 -> 6 (the rest: parked drafts, sites kept with a note, 1019-1020 left as is by the user).
  PARTIAL 160 -> 158, mechanisms 661 -> 659 (VECTOR_H_SET_CALL gone). No function matches; parked drafts unchanged
  (Camp 27/23, Math3D 90, DispList 59, Map 82/709; WorldEnv still matches with the original namespace name). Details:
  the four "Done (cleanup/coord-unify-...)" entries. Next cleanup candidates: PackMan.h's free inlines 117-128 (done 2026-11-20, cleanup/System-Graphic-PackMan); the parked drafts could now use the new inlines.
- **2026-11-10: pool run (3 workers, 6 units) + one coordinator match.** Matched: HumanBoss setupAct (a function-scope
  `FLOAT none = -1` the ref lacks, accepted by the user after a no-behaviour-change proof: same image, single
  assignment, -1.0f -> SHORT exact; memory humanboss-unit-lessons), Model CBBox::makePkt (no padding: the original's
  `CGPrim::isSemiTrans` is a one-line `? TRUE : FALSE` ternary, Gprim.h:110, whose larger RTL gives gcse the original's
  189 buckets), libat3dec imdct (the overlap word read through a union member: alias set 0 wins sched2's dependents
  tie). HumanBoss, Model and libat3dec are complete. Unchanged with extended notes: Camp setTechWin 27 /
  setMapCardWin 23, shape pppVu1ShapeDraw 4 (an `asm("" : "+r"(sp))` on line 408 fixes the call argument but moves
  tag 0's id store: 7 lines; tried by the coordinator, not kept). The cleanup slot was skipped (only gate items in
  the queue). Next (user decision 2026-11-10): the Coord.h unification, step by step (build/coordh/NOTES.md): the
  original Coord.h (~87-1124) holds IVECTOR/FVECTOR/FMATRIX (our Vector.h), CCoord (our Camera.h), CCoords and free
  matrix inlines at 340-643 (unit-local stand-ins in ModelMan, Map, HermitePathCamera, Math3D, WorldEnv, ...).
- **2026-11-09 (day): cleanups and a pool run (3 workers, 20 units).** Cleanups first, approved by the user:
  System/HeapMan.h `operator new`/`new[]` with the ref's function-level `UINT nRA` (73 debug allocations and the last
  local return-address asm copies became new-expressions), and one System/Graphic/Gprim.h on the original's line
  layout (GprimFull.h and the pragma pair gone; the free inlines 752-1055 such as `_makeQW` at 969; 37 stand-ins
  replaced). Then 19 parked drafts matched: ModelMan setupDrawEnv (inline InversMatrix wrapper, Coord.h:613),
  pppEiDrawShipoly 2 (a `posv` pointer the .mdebug can't show, accepted by the user), pppKeShpTail3/3X (a GNU nested
  function's static chain), RoomCreation menuMain, DeFocus 2, PlayerRiku setMagic, partMng vramcache (loop reversal),
  PlayerDRiku exeStockSkill, Model _disp0_SetPacket, KeTh KeThBP_Update (two ifs with identical bodies), HermitePathCamera
  updatePos, shape op_shape_draw, FrecFont makePkt, lib strround fftoa and _vfprintf_r, lib mpc _getRef0. RoomCreation,
  DeFocus, PlayerRiku, partMng, PlayerDRiku, KeTh, HermitePathCamera, FrecFont, ModelMan, strround and mpc are complete.
  Improved, still parked: libat3dec imdct 334 -> 2 (two swapped loads, a sched1 tie), Map init 87 -> 82 (by-value
  ApplyMatrix wrapper, Coord.h:634), Camp setTechWin 36 -> 27, DispList _drawOT 62 -> 59, Math3D InvMatrix 93 -> 90,
  graphdev sceGsSetDefDispEnv 96 -> 21. Rejected by the user (memory no-filler-locals): HumanBoss setupAct's match
  with an invented `FLOAT none` (source kept in build/HumanBoss.match-variant.cpp) and Model CBBox::makePkt's nine
  padding asms (parked at 18). No change: memcpy 11 / memset 12 / memmove 31 (no compiler or flag set gives the
  copied -1). Blocked: WorldEnv, Rcf, RcfCD (gcse hashes of anonymous-namespace names), kprintf2 _sceSnprintf (needs
  another assembler), sddrv_ee .bss. Every remaining item had a worker this run; what is left is in
  docs/asm-leftovers.md and docs/sdk-leftovers.md. Open: a Coord.h cleanup (the original's Coord.h reaches ~635 with
  the InversMatrix/ApplyMatrix wrappers; memory modelman-unit-lessons, map-unit-lessons).
- **Pool run of 2026-11-08/09 (night, 3 workers, 8 units):** 4 parked drafts matched: CollMap collideRide (a volatile
  cast store before the local CCollision: CollMap done), Glare makePkt (never measured: built, laid out on the line
  markers, `u_long*` stores, a wrong FRAME constant: Glare done), lib sifrpc sceSifInitRpc (init stores in struct field
  order: sifrpc done), pppEiDrawShipoly drawDistShipoly (the InterVector asm clobbers `"$2"`; drawShipoly 58 -> 13,
  pppEiDrawDrawShipoly 40 -> 2). Improved: shape op_shape_draw 18 -> 5 (its asm is the original's hand-written kind,
  plan item 4). memset (was hand-written) has a C draft at 12. Corrected notes, no gain: HumanBoss setupAct 18 (a
  DImode loop-top local gives 8 but is not in the .mdebug), Camp setTechWin 36 / setMapCardWin 23, shape
  pppVu1ShapeDraw 4, memcpy 11 / memmove 31. The two items left open for the user then (HeapMan.h `nRA`, the Gprim.h:969
  GIF-tag inline) were done on 2026-11-09 (next entry above).
- **Pool run of 2026-11-08 (afternoon):** 6 parked drafts matched (PathData dispDebugLine, EnemyWhitemushroom damage_,
  Avatar RotateAvatarMain, Atel setScreenFader, lib sifcmd _sceSifCmdIntrHdlr, lib hncAt3dec_Idle; all six units now
  complete) and the BattleEnemy.h cleanup (PARTIAL -21). Every old note named the wrong cause: an index assigned in
  the wrong if/else arm, a goto tail to be written out per case, a local initialised at its declaration, identical
  switch bodies cross-jumped, one variable reused for three roles plus a 4th local quantity (local-alloc's 3-quantity
  sort), a hand-written PRE result. Camp setMapCardWin matched only with invented unused locals: rejected by the user
  (memory no-filler-locals), parked with the recipe. Still parked with corrected notes: shape pppVu1ShapeDraw (4),
  HumanBoss setupAct (18: combine_movables merges the -1), Camp setTechWin (36). gcc 2.95.3 sources for reading
  allocator/scheduler/loop ties: `build/gccsrc/gcc-2.95.3/gcc/`.
  Later the same day: SceneInfo done (rollbackEventDoorState: a reference local without a hard register, which gcc
  leaves out of .mdebug, dbxout.c:1975; clear: line order), CollMap collideRideR2 (a discarded `getKind();` call shown
  as a code-less inline block; collideRide parked at 3; both drafts had failed to build because their stopgaps sat
  outside `#else`). Parked with findings: WorldEnv initialize (the C is the original's; gcse hashes our
  anonymous-namespace names, which differ from the original's: build change deferred by the user, blocker table),
  memcpy/memmove (memmove 38 -> 31; the rest looks unreachable from C). tools/decomp_permuter.py fixed (typedef
  attributes such as mode(TI) were lost in every candidate). Deferred by the user: CVector::push_back placement new
  (docs/partials.md "Open puzzles").
- **Method of 2026-11-08: the original's .mdebug block tree.** 22 parked drafts matched in one pool run (MSVideo, TaskMan,
  PackMan 2, Card, AtelCrossFade, TexUtil 4, sddrv_ee, Camp, Model, Player, CollUtil, BattleEnemy, CollDisp 2,
  DebugWindow; lib: timer 2, libat3dec 4, filestub, eecdvd), and in every case the old Parked note named the wrong cause.
  Compare the original's locals (register/slot and scope blocks: `build/gat/mdsyms.py`) with ours (`build/m/stabs.py`
  + `pt.py`): block-scoped declarations, a value living in a different variable than the draft assumed, two
  variables where the draft had one, an inline's parameter scopes naming the helper called, optimized-away locals
  (invisible, still needed). (pppEiDrawShipoly, once named here as a case it can't help, was a missing `"$2"` asm
  clobber: memory asm-gpr-clobber-v0.)
  Lib units have names only in their .mdebug (no locals).

- **Method that paid off (2026-11-06):** read `tools/helpers/asmlines.py` before permuting. Most long-parked drafts had a
  wrong source shape the line markers show directly (one-line brace init, a condition on one line, statement order,
  a direct assignment), not a scheduling accident. See memory void-callee-v0, fvector-brace-init-aligned,
  gcse-bucket-count-lever. `tools/helpers/lineorder.py` compresses the markers, `tools/helpers/normdiff.py` is a register-blind diff,
  `tools/helpers/lregpri.py` ranks pseudos by global-alloc priority, `tools/helpers/secsize.py` compares section sizes with the
  split, `tools/helpers/bracetry2.py`/`bracetmp.py` sweep drafts for brace-init forms.

- **Next method: compare drafts with the ref's locals (2026-11-06).** It matched 23 functions in one sitting (Gprim 12,
  Model 2, CollUtil, CollBody, ShadowModel, EffectMan, BattleEnemyManager, Rcf, BattleCard, ModelMan, AttackMotion 1 each; onMove 53 -> 1, detectMCInit 48 -> 18 lines) after three permuter queues had matched two. The ref lists every local and
  inline scope in order, so a missing or extra local means a wrong source shape: invented `flag`/`bTop` variables, a
  counted-down loop where the ref has `i`, asm helpers for what gcc emits itself (a `por` after `pcpyud` is a DI -> TI
  conversion, `*(UINT*)&f` gives the `mfc1`). `tools/helpers/reflocals.py > build/jm/reflocals.log`, then `tools/helpers/refjoin.py 60` (it and refextra, refcount,
  regswap, banddiff read `build/drafts.log`: `tools/drafts.py -j 12 > build/drafts.log` first),
  ranks near misses; `build/remeasure.log` was refreshed 2026-11-06 evening (tried without gain: createBootInfoMsg,
  setStockInfo, _invokePrimary_Main, dispDebugLine (matched 2026-11-08: ib = i - 1 inside the else arm, ref block scopes), setCharge, setDeckInfo, pppSetMatrix, HumanBoss initalize, effect Setup,
  checkBBox, setAttack (power forms), initEnemyParam (block order; matched 2026-11-08 via the getRsrcData inline), sceVif1PkCloseUpkCode (the ref's locals: 25 -> 43-50; matched 2026-11-08 by a goto shared tail), setScreenFader (matched 2026-11-08: identical TRUE/default switch bodies cross-jumped); 2DSprObj move matched 2026-11-07). `tools/helpers/refextra.py 40` lists drafts with invented locals, the better lead. Parked notes go stale: read the current diff first (stateDestroy and setupDrawMode were one statement swap).
  A permuter queue over the eight drafts changed on 2026-11-06 gained on two (the last fan 3 -> 2, detectMCInit 18 -> 14);
  onMove, acWaitReq, update, _atoi, _atolen and checkBBox held. `tools/helpers/regswap.py 60` separates pure register permutations (solve with the priority formula), `tools/helpers/refcount.py` lists
  locals declared fewer times than in the ref (one variable per loop: Model::link), `tools/helpers/banddiff.py lo hi` prints current diffs,
  `tools/helpers/permlines.py` sweeps the order of adjacent statements (no gain on initAttackField, setupFontTex). Check the helpers
  first: `asm volatile` against plain `asm`, and `=&r` where the original keeps inputs and output apart. See memory
  ref-locals-reveal-shape, ti-di-conversion-is-por.
- **Read the scheduler and reorg, then pin (2026-11-07).** 35 functions in one sitting, most long parked as "scheduling tie"
  (setCharge, initAttackField, setConfuse, CHumanBoss::initalize, CNakCamera::main, beginStateHitAttack, acWaitReq,
  createBootInfoMsg, setStockInfo, CBattleCard::destroy, the Movement constructor, testPlayingCard, rollDeck,
  getApplyMatrixBBox, checkBBox, pppSetMatrix, _invokePrimary_Main, the last fan, _sceRpcGetPacket, changeMode, replaceNorma,
  itemCardProc, initRecover, chkDamage, _hokanRot, the three CollAttack checks, setStatusWin1, setupFlick,
  exeMessageDlg, getRandomTargetPos, _sceCd_cbLoop, EFFECT_DATA::Setup, normalActProc). Dump `-dS -dR -fsched-verbose-9`, `tools/helpers/schedshow.py <.sched2> <fn signature> <rtl key>` prints the
  successors, priorities and issue order for the block. Ask what the original's order implies, in this order: a tail written out
  (call-arg-order-dependents), a cast store (fixed-scalar-varying-struct-alias), a clobber that marks a register dead for reorg, a load inside both arms for a cross-jump
  (crossjump-block-end-call), an empty asm in one arm to stop one,
  and only then issue-order groups with empty barriers and register locals (issue-order-pins). Guarded order searches found
  nothing more on the five reverted drafts: their honest scores stand at 30, 27, 9, 5, 31 (setStockInfo then matched by reading the cross-jump).
- **Re-measure before choosing (2026-11-07):** `tools/drafts.py` scores every parked draft, closest first (about 10 minutes
  with -j 12), whatever its layout, and gives the first error of a draft that does not build (`--failed`); notes go stale.
  Its numbers are funcdiff's, except for the functions whose gcse order varies per compiler run (CRcf::finalize,
  _parseRCF_EntryFile: gcse-pre-hash-order). (It replaced `remeasure.py`/`rmsort.py`; the helpers find drafts with its logic, `tools/helpers/draftlib.py`.) Notes go stale after header fixes (chkDamage's note listed four open
  spots, two were gone). 15 drafts report build-failed because a stopgap data block or an extern declaration clashes when they are
  enabled: `tools/helpers/en.py` takes a variant that drops it. Those are unmeasured, not far: the three CollAttack checks were each 2 lines.
- **Constructor with pool constants (2026-11-07):** CMovement went 53 -> 26 -> 0 once the two constants sat in `u_long128`
  locals (`vZero._q`, TImode pseudos): both lq first, registers and the vtable store right at once (16 lines). The rest was
  store order, so write chains and `init()` out as single stores and run the guarded search. See memory timode-local-pool-constants.
- **Guarded order search over 25 drafts (2026-11-07, 2-37 lines):** nothing gained. finalize's reported 17 -> 16 is noise: the same source gives 17, 17 and 11 on identical builds (gcse hash order, as
  _startCdRead), so its score means little. What is left there is
  register allocation or scheduling, not statement order: do not rerun it on these drafts unless their source changes.
- **Order searches (2026-11-07):** `tools/helpers/hillqueue.py <min> <unit:name>...` climbs runs of simple statements; `tools/helpers/hillstmt.py`
  one chosen run. Real gains: Movement ctor 53 -> 26, CImageWnd::init 14 -> 5, calcWorldBBox 45 -> 28, finalize 17 -> 11,
  setupTexInfo 10 -> 6. **A lower line count proves nothing about behaviour; only a match does.** Five moves were wrong and
  were reverted (procFieldNormal, setStockInfo, drawCrossFadeImage, getAttribute, _parseRCF): read every move in context before
  committing it. The queue now refuses moves its dependency guard flags (`conflict`). See memory hillclimb-breaks-semantics.
- **Permuters are exhausted for now (2026-11-06):** three 10-minute queues covered every parked game draft 4-45 lines off
  (about 73 drafts, 12 hours). Only endFieldSub and getNearPath gained, and only their statement changes counted. Do not
  rerun them on a draft whose source did not change; read its line markers instead. tools/permuter.py can't enable some
  drafts and then reports an instant MATCH on the asm (Setup, AttackMotion initialize, CZFill::makePkt, the fans): check
  with `tools/helpers/showdraft.py`, not with its score.

Numbers change with every merge: `tools/check.sh` (totals), `tools/leftovers.py game|lib` (what is left) and
`tools/partials.py --summary` (cleanup) give the current state.

## Remaining work, in this order

1. **Parked game drafts**: retry them closest first, line markers first, then the levers index and both permuters.
   List them with their notes: `tools/leftovers.py game` ("Parked functions"). A private member a match needs: a `friend` on an existing line of its class (user decision 2026-11-07:
   CardRevolver main, HumanBoss getAttackCardNum/setupCardRevolver), never a changed access specifier.
   The hand-kept table at the top of
   `docs/asm-leftovers.md` lists the blockers that need more than a source change.
2. **Data from source**: the Collision units (CollUtil, CollUtilO, CollUtilA, CollUtilF, Ride) and pppEiDrawShipoly are done
   (2026-11-07, after two split fixes). `sddrv_ee`'s `.bss` is blocked (see the
   table at the top of `docs/asm-leftovers.md`).
3. **Library leftovers**: the parked and not attempted functions of `docs/sdk-leftovers.md`, with its "Working on
   a library unit" section.
4. **libppp's MIPS-in-asm (decided 2026-11-07, kept with MATCH evidence):** 23 matched functions keep GPR instructions
   in their asm. 7 are the original's hand-written asm (`.set noreorder` with hand-filled delay slots, trapping
   add/addi: init_spline x3, KeDttMdl_MkGifPk x2, KeDttSpr_MkGifPk, op_md_draw_path3_fog); the md0 family's C forms
   change the whole function (COPY_Q tested); pppColor's split form (C + one asm per VU0/MMI instruction, volatile
   max for the "m" operand) reaches 3 lines. Converted since (2026-11-07/08): Ke.c's three (one dead insn each stays,
   the rule's exception), global.c's op_random/op_random_p, KeDttSpr_MkGifPk_Pre (no MIPS left) and
   RyjMegaBirthUserCtrDrawShapeRefPos (its lq/sq copy in C; the VU0 run stays one asm: split 52 lines, a global-alloc
   tie), op_matrix_light4_vector and pppColor (an empty asm clobbering $2-$4 after the store: local-alloc liveness). pppRyjDrawMegaBirthPrize (the lw in C between two asms; honest "vf1".."vf14" clobbers, a "$8" clobber as a register-dead lever). Item 4 is done: no MIPS left in libppp asm besides the original's own hand-written blocks and the md0 family (tested, kept).
   kh1 has none of them in C. No matched function goes back to parked for this.
5. **Header cleanup**, interleaved: one `tools/partials.py --queue` item between two work items (see "Header
   cleanup"). The items waiting on a user decision are listed under "When to stop and ask".
6. **Retail** (second target, `docs/retail-plan.md` Phase 3, state in `docs/retail.md`): units that don't build
   from source in `SLUS_217.99_retail` yet. `tools/retail_units.py try <unit> --data` shows what differs; the
   version switches are in `include/khversion.h` (`KH_DEBUG`, `KH_RELEASE`, `KH_VER`, `KH_AT`, `KH_ATARG`), always
   on the line they change. Kinds of work, in order of yield: debug-only functions retail lacks (`extra`: their
   definition line by line in `KH_DEBUG(...)`), text the retail changed (`KH_VER`), `DebugWork::g_dw` uses, and real
   retail changes (`KH_VER`/`KH_RELEASE` variants decompiled from the retail asm). Then `scan`, `switch --eligible`,
   `verify` and the gate.

Work on one unit at a time, one function at a time. A unit is done when every function is matched or parked and
its data comes from source (or is recorded as blocked). Never leave a function that was neither tried nor parked.

## Working rules

- Sequential in the main checkout by default. Parallel work only through `/decomp-pool` (user decision 2026-11-07):
  one unit per `decomp-worker` in its own worktree (that is this rule's form for a pool worker, not a deviation), mode "parked" (the unit's drafts from `tools/drafts.py`) or
  "new"; the coordinator merges one worker at a time with the gate. Parallel compiles inside `tools/permuter.py`,
  `tools/decomp_permuter.py` and `tools/drafts.py` are fine.
- No changes to `tools/`, `configure.py`, `config/` or the build flags, except `tools/partials.py` (approved)
  and `config/SLUS_217.99/symbol_addrs.txt` lines that name unnamed weak or vtable copies. Anything else: ask.
- Retail: `tools/check.sh` builds both images, and the units in `config/SLUS_217.99_retail/sources.txt` compile from
  the same sources with `-DKH_RETAIL`. A beta change that breaks only the retail image: `tools/retail_units.py verify`
  switches the affected unit back (it rewrites `config/SLUS_217.99_retail/` itself: allowed, never by hand); say so in
  the commit. Edits for retail stay line-neutral and leave the beta image unchanged.
- Only real C/C++ (see V4). Keep `MATCH: <reason>` on every kept mechanism.
- Pushing `main` is the user's (origin is github.com/dranLab/khrecom; CI runs `tools/check.sh` on every push): never
  push unless asked, never rebase `main` or force anything. Never commit `iso/`, `ref/`, `asm/` or
  `build/`. Never use `git stash`. Keep `docs/plan-partials-prompt.md`-style local files out of commits: add
  files by name, never `git add docs`.
- Keep scratch files in `build/` (WSL wipes `/tmp`). Use `.venv/bin/python`.
- Don't run `ninja` or `tools/check.sh` while a background permuter queue is in its setup step: both call ninja
  (a collision fails the setup; queue scripts should retry).

## Session start (every session, also after a context compaction)

1. `git status` clean, on `main` or on the unit's branch `decomp/<Unit-with-dashes>` (slashes become dashes).
   Create the branch from `main` when you start a unit.
2. `tools/check.sh > build/check.log 2>&1; echo $?` must print 0 before you change anything. If it doesn't, find
   out why first (a stale tree usually just needs `configure.py`). Then the docs block of "Keeping the docs
   current": commit any change before starting.
3. Read the unit's memory file and the levers index below. Open `build/progress/<unit>.md` if it exists.
4. List the unit's remaining functions: `tools/leftovers.py game --unit <unit>` (state, size, note) and
   `tools/asm.py <unit>` (every function, size, weak/global).
5. First session of a unit: the start hook (header cleanup, A1) before the first function.

## Order of functions inside a unit

- The smallest remaining non-weak function first. Small functions (getters, state wrappers, forwards) fill in
  the class layout and the headers that the big functions need.
- Generated families first where memory has a generator (state wrappers from the vtable order; `acWait*`
  through `tools/helpers/vsgen.py`; Gprim's VU0 helpers through `tools/helpers/gpconv.py`).
- Weak functions are inline functions: do them only when their class definition is right, in the class body (or
  `inline` in the header) in the original emission order (key-function-emits-all-inlines,
  weak-emission-definition-order, inline-called-not-inlined).
- Parked drafts last, with fresh eyes once the rest of the unit is done.
- The source keeps the original function order: replace an `INCLUDE_ASM` line in place.

## The per-function loop

For one function `F` of unit `U`:

1. **Study.** `tools/asm.py U F`. In `ref/SLUS_217.99/src/U.cpp`, find the signature, parameter names and
   locals (the ref's locals and their scopes are evidence: block-local variables, inline temporaries). Look up
   only the types you need in `ref/SLUS_217.99/types.h` (`grep -n -A<n>`). Read the note or draft above `F`.
2. **Write** the C/C++ in place of the `INCLUDE_ASM` line. Keep the original line numbers wherever `__LINE__`
   reaches an assert or allocation message (`#line N` to resync). Without `// SOURCE DATA` the compiled
   `.rodata` is stripped: string literals and constant tables in new code refer to the original's labels as
   `extern const char D_xxxxxxxx[];`.
3. **Iterate** with `tools/funcdiff.py U F` (`|` differs, `~` only an offset or address). One change at a time,
   guided by the levers index.
4. **Near miss** (same structure, roughly 20 differing lines or fewer): run a permuter before parking. Both
   switch a parked `#if 0` draft on in their own copies.

       .venv/bin/python tools/permuter.py U F --minutes 15 -j 16          # C and C++: text mutations
       .venv/bin/python tools/decomp_permuter.py U F --minutes 15 -j 16   # .c units only: AST randomizations

   `tools/permuter.py` writes `build/permuter/F/best.diff`. `tools/decomp_permuter.py` ends with its best
   outputs rescored in differing lines, next to its own base (go by that count, not its score), in
   `build/decomp-permuter/F/output-*/diff.txt`. Its randomizations sometimes change the meaning and often add
   noise (duplicated `if` arms, casts): carry over only the sensible part by hand, then check it in the real
   source. A gain often depends on the noise and disappears without it. For code it can't parse:
   `--setup-only`, wrap the construct in `PERM_IGNORE(...)` in `base.c`, `--resume` (asm statements are
   wrapped automatically; statement expressions and nested functions can't be handled).
5. **Validate** with V1-V4. Only then does the function count as matched.
6. **Commit** (see "Commits and merges"), log it in `build/progress/U.md`, continue.

## Validation

Never skip a level because the one before looked fine.

**V1: the function.** `tools/funcdiff.py U F` prints `MATCH` and no `|` lines, and `tools/leftovers.py game
--unit U` no longer lists `F`: funcdiff also says MATCH for a function that is still `INCLUDE_ASM` or whose draft
sits in `#if 0`. funcdiff normalizes relocation targets, so it can't see two globals swapping registers when
their `%hi` is the same (same 64 KB page): only V3 can.

**V2: the rest of the unit.** `tools/funcdiff.py U` compared with the previous run (`> build/progress/U.overview`):
nothing that was MATCH may now differ, no new function may appear (extra weak copies, vtables). The known noise
(`__static_initialization_and_destruction_0`, `DWTPlayer::Debug*` "NOT matching" in units whose data is from
asm) is neither a regression nor a fix.

**V3: the whole image.** `ninja > build/ninja.log 2>&1; echo $?` prints 0: the SHA-1 of the complete
executable, the only real proof. On failure, `tools/imagediff.py` (object, section, symbol of the first
difference). After a shared-header edit every includer was recompiled: header strings and `__LINE__`s move other
units' `.rodata`, so keep the header's line layout (add members in place, `#line` if needed) and follow A0.

**V4: honest C.** Review `git diff` before each commit:
- Real C/C++ for what the original does. Not allowed: `.word`/`.byte` instructions, the original's instruction
  stream in `asm()`, an `INCLUDE_ASM` under another name, branch-target tricks, edits in `build/`, `asm/`,
  `config/` or `expected/`.
- Allowed inline asm: the VU0/MMI/COP2 instructions the original wrote as inline asm (see the ref and the
  vu0-asm-function-conversion / ppp-keshptail-patterns memories); empty `asm volatile("" ...)` barriers as a
  lever, with a comment. MIPS arithmetic stays in C (user's rule).
- Only the unit's `src/U.cpp`/`.h` and the headers its classes need. Never add a `// PARTIAL` marker, a stand-in or
  anything against the ref to another unit's header (the header cleanup below removes them); a missing
  declaration goes in exactly as the ref has it. A member private in the ref: a `friend class X;` on an existing
  line of its class with a MATCH reason (the ref can't show friends), never a changed access specifier; anything more
  is not the original's source: park it (user, 2026-11-07; hook edits A1/A2 may touch other files).

**V5: the gate.** `tools/check.sh` exits 0 before every merge into `main`, again on `main` after it, and at the
end of every session.

**V6: data.** When you add or extend `// SOURCE DATA:`: V3 passes and `tools/imagediff.py` reports nothing
(funcdiff ignores data).

If a level fails and you can't fix it, revert to the last commit. The branch passes V3 at every commit.

## Parking

No fixed time box. Park a function when many tries stop improving it: dozens of variants across several lever
families, plus a permuter run of at least 15 minutes on a near miss, with the best diff no longer shrinking. A
function that keeps improving is not parked. Form (`tools/leftovers.py` reads the `Parked:` prefix):

    /* Parked: <what still differs, concretely: registers/instructions, which block>; tried: <lever families,
       permuter runs and their best score> */
    #if 0
    <the best draft>
    #else
    INCLUDE_ASM("asm/SLUS_217.99/nonmatchings/<unit>", <F>);
    #endif

Update the existing note of an old draft instead of adding a second one, including its line count when a draft
improves.

## Structural blockers

When one cause blocks many functions (example: compiled switches put jump tables into `.rodata`, which is
stripped until the unit has `// SOURCE DATA`): name it in `build/progress/<unit>.md` with the affected functions,
and consider resolving the cause itself (bring the data from source early with the placeholder recipes, V6).
The gate still runs; a half-done data step is not committed. If the fix needs `tools/`/`configure.py`/`config/`,
ask.

## Finishing a unit

Once every function is matched or parked:

1. **Retry the parked ones**, including old drafts.
2. **Data (`// SOURCE DATA`).** With parked functions left, use the placeholder recipes
   (include-asm-with-source-data, rcf-placeholder-and-volatile, include-asm-jumptable-data, wnd-unit-lessons);
   replace `extern D_...` strings by literals; reproduce the header strings' order (inline functions' strings in
   include order, then the file's constants, vtables last). Validate with V6. A unit whose `.rodata` can't start
   where the split puts it (misaligned-unit-rodata) keeps its data from assembly: note it in the table at the top
   of `docs/asm-leftovers.md`.
3. **Finish hook part 1** (A2): the unit's own classes to the full ref class.
4. **The "NOT matching" noise** should go away with the data; if not, find out whether it is an objdiff artifact.
5. **Gate, merge, docs** on `main`: V5, then the docs block of "Keeping the docs current", and update the work
   table and "Where things stand" of this file (the unit leaves the table).
6. **Memory:** the unit's `*-unit-lessons` file and its `MEMORY.md` line.
7. **Finish hook part 2** (A2) on a cleanup branch.

## Header cleanup

The PARTIAL pseudo-implementations in headers (`// PARTIAL: added for <unit>`), local stand-in copies of other
units' classes, and matching mechanisms are replaced by the real classes from the owning units: full ref classes
(all fields, methods and virtuals in ref order), mechanisms only where needed, each with a `MATCH:` reason.
The key fact: the strings of a header's inline functions land in the `.rodata` of every includer, in include
order, so the original `.rodata` (`build/SLUS_217.99/expected/asm/data/<U>.rodata.s`, `partials.py --strings`)
shows which headers each original unit included. Fix the header structure from that evidence and the ref,
rather than just including a header.

**A0. Header-change protocol** (every hook and batch):
1. Baseline: `tools/check.sh` exits 0; save `partials.py --header <h>` to `build/partials/<h>.before` and the
   funcdiff overviews of the units owning a class in the header.
2. Edit in place, in ref order, keeping the line layout (`#line N <X>_H_PATH` after insertions before a
   `__LINE__`/`__FILE__` site). All edits to one header in one build (5-15 minutes: long timeout).
3. V3. On failure classify with `tools/imagediff.py`: `.rodata` of a unit = strings or their order (A4); weak
   `.text` in a foreign unit = an inline now emitted there (A4.4); a normal function's `.text` = the caller's
   codegen changed (ref types, ref-return-types-matter); vtable data = declaration or virtual order
   (vtable-emission-order); link error = a mangled name changed (`elf_symbol_addrs.txt` is the truth). Bisect per
   class, don't guess.
4. V2 for the owner units; `--header` again: the includers that "add strings" must not grow (this also covers
   units whose `.rodata` is still asm, which V3 can't check).
5. V4 (only declarations, layouts, includes and mechanisms change), V5.

**A1. Unit start hook** (on `decomp/<U>`, before the first function; time-limited, it must never block the
unit): `partials.py --unit <U>`; replace each foreign stand-in whose owner is complete or superset and
string-compatible with an include of the owner header (at the position the original's string order says);
add missing members to the owner header in ref form; a stand-in that can't be replaced keeps
`/* PARTIAL: stand-in for <Owner> <Class>: <reason> */`. Commit per owner header.

**A2. Unit finish hook.** Part 1, on the unit branch after its data step: every class the ref assigns to U
becomes the full ref class (ref names and order, no padding, virtuals in `/* vtable[n] */` order, no implicit
members); inline bodies only with evidence (the key unit's weak tail, weak copies, visible inlining); try
removing each mechanism, keep it with `MATCH:` if V3 fails; delete PARTIAL comments of classes that now equal
the ref. Part 2, on `cleanup/<Unit-with-dashes>` after the merge: `partials.py --class` per class, replace the
stand-ins and duplicates elsewhere, drop unneeded gates and include-guard pre-defines; commit per header and per
group of about 10 .cpp files, V3 each.

**A3. Between-work batch:** on `main`, `partials.py --queue`, take the top ready item; branch
`cleanup/<Header-with-dashes>` or `cleanup/<topic>`; header changes first, then the .cpp swaps in groups;
log in `build/progress/cleanup-<name>.md`; merge with the `--summary` deltas; add a row to the trend table of
`docs/partials.md`, then the docs block. Items over about 30 files are split by top directory.

**Queue state (2026-11-07):** the R1 "gate" items are feature macros a unit defines before the include. Dropping each
one's `#define`s and rebuilding: ENTITY_H_SETFLAG_DIRECT, MODELDATA_H_TEXINFO_CTOR, GAME_COLLISION_COLLOBJ_H (CollUtil)
all change the image, so they stay (VECTOR_H_SET_CALL is gone: cleanup/coord-unify-vu0, 2026-11-10). The global operators are done (cleanup/heapman-operators, 2026-11-07): System/HeapMan.h has new, delete, delete[], new(size_t, char*), new[] and placement new, all
throw(); new(size_t, char*)/new[] read ra into a function-level `UINT nRA` by inline asm (__builtin_return_address
reloads ra), the ref's form (cleanup/heapman-nra, 2026-11-09: RET_ADDR is gone, 73 direct com_malloc_d calls became
new-expressions by their HeapMan.h:153/159 line labels). The sites are `new (__FILE__ "(N)") T` (Camp's setWorldmap
keeps an emulated `new (operator new(sizeof(T), __FILE__ "(N)")) T`, MATCH); the local copies and the
KH_PLACEMENT_NEW_DEFINED gate are gone. The last local `daddu $31` copies (JiminyMemo, the NEW_D macros, singleton instance()s, LinkedBuf.h, MapUnit.h,
...) became new-expressions too (cleanup/heapman-ra-copies, 2026-11-09, user decision); only Rcf's _launchReadThread
keeps its asm (the original's ra is a register variable there). MapEnemy.h, SceneInfo.h, CollUtilA.h and Coord.h list gate users
without a feature macro. Game/Collision/CollObj.h is done (2026-11-08): CollUtilF's stand-ins went once
_checkLadderUp calls an inline `initForMap()` (m_fgStatus = 0) after the constructor (flow drops the ctor's dead store).

**A4. The ladder**, when completing a header would break another unit's `.rodata` (stop at the first step that
works): forward declarations instead of includes; move the type to the header the original used (string
evidence + ref owner); move types only the owner uses into its .cpp; for a weak function now emitted in a
foreign unit, keep the method declaration-only outside the key unit (`#ifdef <KEY>_CPP`, `MATCH:`); last
resort, a per-unit opt-out macro with `MATCH:` and an entry in `docs/partials.md`'s open puzzles. Never invent a
header split the original didn't have, or make a class a template to hide its strings.

## Commits and merges

| work | branch | commit messages |
|---|---|---|
| functions of a unit, start hook, finish hook part 1 | `decomp/<Unit-with-dashes>` | `<unit>: match <F>`, `<unit>: park <F>`, `<unit>: <F> draft N -> M lines`, `<U>: use <header> instead of stand-ins`, `<U>: complete <Class> in <header>` |
| finish hook part 2, queue batches, docs-only and tool work | `cleanup/<...>` | `cleanup <header>: <what>` |
| regenerated docs | `main` | `docs: regenerate leftovers and progress` / `docs: regenerate partials` |

- Commit after every matched function (V1-V4), adding the unit's files by name. Commit messages end with the
  session's Co-Authored-By line.
- Merge into `main` in chunks (every 10-20 matched functions, at the end of a session, when a unit is finished):
  V5 on the branch, then `git checkout main && git merge --no-ff <branch> -m "Merge <branch>: <what> (stand-ins
  -N, PARTIAL -M, mechanisms -K)"` with the `partials.py --summary` deltas, then V5 on `main`, then the docs
  block of "Keeping the docs current" (every merge, not only a unit's last). Delete the branch once it is
  merged. A cleanup branch never contains function matches.
- Pushing is the user's: they push `main` to GitHub (`origin`), where CI runs `tools/check.sh` from a fresh clone
  (`.github/workflows/check.yml`). A local checkout keeps stale files in `asm/` and `build/` that a fresh clone
  lacks; when CI fails but the local gate passes, look for such a dependency first.

## Record keeping

- `build/progress/<unit>.md` (ignored, survives compaction): one line per attempt (function, date, result,
  levers). Read it at session start.
- The source holds the per-function truth (`Parked:` notes); the tools turn it into the docs. When a draft
  improves, update its note (line count, what still differs) in the same commit, so the regenerated docs
  show it.
- At the end of every session: V5 on `main`, the docs block, and "Where things stand" of this file.
- A new lever that works gets a memory file or a line in the unit's lessons file right away.

## Levers index (symptom -> memory file)

| symptom in the diff | read |
|---|---|
| argument loads rotated before a call near a block end | call-arg-order-dependents |
| member store issued before/after a global load's `lui` | fixed-scalar-varying-struct-alias |
| same insns, issue order or v0/v1 wrong, no source order fixes it | issue-order-pins |
| ours has an extra `move a0,..` before a call the original makes with a0 unset | the callee is `static`: read its body (getPlayerState) |
| ours keeps a constant in a saved register, the original reloads it per call | pin it to the argument register in each call (setupFlick) |
| ours if-converts one inline test, the original branches | empty asm in the arm (getRandomTargetPos) |
| `lhu`, `sll 16`, `sra 16` split around a branch | sign-extension-by-hand |
| a matched function holds a local/reference the ref lists only as an inline's nested local (vecOut, b) | it is the inline's parameter or result: coord-free-inlines-map |
| a sceVu0 address kept in a saved register, the original recomputes it | pass `.m`/`.v`, not the conversion operator: coord-free-inlines-map |
| a statement's instructions carry the line marker of a later line | a multi-line statement gets the line it ends on: coord-free-inlines-map |
| chained-assignment stores in reverse order (w first) | `x = y = z = w = f` (FVECTOR::setAll): coord-free-inlines-map |
| nested constant-bound loops: ours strength-reduces `i++`, the original copies the inner start (`i = t3`) | the bound as a local `INT n = 4` in every loop (ask the user): loop-bound-variable-pre |
| `mflo v1; move s6,v1` (or its reverse) around a division/inline result | mention the variable before that cse block: an initialiser on the ref's local (ask the user): early-mention-cse-canonical |
| a far-off draft (hundreds of lines) | lay it out on the original's line markers with `#line`, then rebuild blocks from the ref's locals: map-unit-lessons |
| an inline's parameter setup on another line than its body | the setup carries the inline's first (declarator) line; .mdebug shows pointer parameters, not references: coord-free-inlines-map |
| an asm temporary in a callee-saved register the original keeps from entry | an input operand the asm overwrites (live from entry, one use): coord-free-inlines-map |
| struct argument built from four `lhu` + dsll/or | `_NORMA_PIECES` in `System/Graphic/2d/2DCard.h` |
| a register dies, then seems to hold the same value again | ref-locals-reveal-shape (local assigned twice, or read into a local before a branch) |
| `li 1` + `movn`/`movz` where ours branches or uses xori | cmov-operand-order |
| 16-byte constants loaded by lq before all stores | timode-local-pool-constants |
| ours repeats `...; jal x`, the original branches into the other copy (or the reverse) | crossjump-block-end-call |
| one-line `por/sq` + `swc1 w`, wrong store order around an FVECTOR | fvector-brace-init-aligned |
| delay slot of a call and the v0/v1 pair after it | void-callee-v0 |
| spill slots / regs of hoisted `this+off` addresses | gcse-bucket-count-lever (missing insns: a called header inline's body form, e.g. a `? TRUE : FALSE` ternary; Model makePkt), gcse-pre-hash-order |
| registers swapped, same instructions | scheduling-mismatch-techniques, global-alloc-priority-lreg, local-alloc-three-quantities, asm-barrier-death-note-levers, loop-const-merge-and-load-order, asymmetric-giv-overloads, gcse-pre-hash-order |
| a hoisted constant issued before a loop pointer's init (ours), after it (original) | ppp-eidrawshipoly-unit-lessons (the base was a pointer variable, invisible in the .mdebug, not a cast literal) |
| a different value spilled out of a loop than in the original; loop.c dump says "savings 1 not desirable" | libat3dec-unit-lessons (loop.c move threshold: one insn more in the loop body delays the hoist to pass 2) |
| the same callee-saved register used by distant regions of a large function | libat3dec-unit-lessons (one C variable in several roles) |
| preheader hoist order, constant hoisted only in ours | loop-two-pass-hoist-threshold, preheader-giv-init-order, loop-hoist-lifetime-store-order, pathdata-unit-lessons (where an index variable is assigned in the surrounding if/else) |
| the original repeats a test that cse folds in ours | duplicate-test-masked-form |
| a hoisted constant is a copy of a variable initialised to it | volatile-asm-cse-flush (`asm volatile("" : : "i"(0))` after the init) |
| array row base in its own register, no folded offset | row-base-pointer-register |
| v0/v1 swapped in several switch arms, a tail cross-jumped only in ours | shared-switch-intermediate-var |
| reload/spill register one off after inline asms | asm-inout-earlyclobber-reload |
| registers one lower around a VU0 asm, the original never uses v0 there | asm-gpr-clobber-v0 (the asm clobbers `"$2"`) |
| a giv step at the loop end in the original, mid-loop in ours | separate-biv-for-increment |
| peeled first test + rotated loop with `bnezl` | goto-layout-reorg-prediction (dlmalloc: goto body after the return) |
| a table or argument load stuck after a local struct store | rodata-table-extern-const (the symbol is in `.rodata`: declare it const) |
| a load issued after all stores, the original between them | tail-per-case-sched-tie (shared goto tail written out per case) |
| a block of struct-field init stores off by one "sched2 tie" | struct-field-order-init-stores (field order or ps2sdk's) |
| stores in another order | sched-store-order-reg-weight, volatile-delay-slots-store-permutation, small-union-ctor-stores, fixed-scalar-varying-struct-alias, join-store-per-arm |
| the original reloads a global/member, ours keeps it (or the reverse) | global-reload-ref-helper, fixed-scalar-varying-struct-alias, const-global-reorg-redundant-load, mapenemy-unit-lessons |
| a dead `li reg,K` right before an unconditional `b` | atel-unit-lessons (switch case and default written out alike, jump2 merges them after reload) |
| tails merged or not merged, branch layout | gcc-crossjump-alias-rules, crossjump-dup-arm-stores, crossjump-case-label-chain, state-machine-break-vs-return, guard-plus-while-and-static-members, first-return-stub-ternary, bool-tail-shared-false |
| loop shape, hoisted constants, extra nops | loop-rotation-break-layout, loop-hoist-constant-order, loop-hoist-lifetime-store-order, loop-align-empty-loop-note, short-loop-padding, div-line-label-nops, preheader-giv-init-order |
| stack offsets differ | stack-slot-order-decl-position, unused-locals-stack-frame, inline-return-temp-slot |
| conditional moves, compares | cmov-operand-order, angle-wrap-ternary, index-loop-signed-slt, bit-test-fold-jtbl-align |
| jump table vs compare chain | atel-unit-lessons (5+ case nodes), include-asm-jumptable-data, bit-test-fold-jtbl-align |
| weak functions, vtables, emission order | key-function-emits-all-inlines, vtable-emission-order, weak-emission-definition-order, inline-called-not-inlined, weak-order-and-scalar-mem-alias |
| strings, rodata order | include-asm-with-source-data, template-strings-not-merged, static-table-strings-position, placeholder-file-literal-and-vtable-decl-order, misaligned-unit-rodata |
| return type / getter form changes code | ref-return-types-matter, entity-unit-lessons |
| VU0 / GS packets / u128 | vu0-asm-function-conversion, ppp-keshptail-patterns, gs-packet-u128-patterns, sp-address-inline-wrappers, volatile-asm-cse-flush |
| Draft lacks a ref local, or "registers only" around asm helpers | `ref-locals-reveal-shape`, `ti-di-conversion-is-por` |
| global-alloc near-tie, code-less lines in the line markers | ppp-eidrawshipoly-unit-lessons (statements inside an empty do-while(0) count refs one loop level deeper) |
| Near-tie in global-alloc, or combine/reorg folds an insn | `empty-asm-live-length` (empty asm: +1 live length, blocks stealing; with an operand, a second use) |
| `move rN,sp` and a stack local loaded through rN only after a join | nested-function-static-chain (a GNU nested function's static chain) |
| a local the .mdebug shows on the stack, ours in a register (or the reverse) | roomcreation-unit-lessons (statement order from the line markers changes its ref count) |
| a restore (`x--`) reloaded in ours, folded to the old register in the original | roomcreation-unit-lessons (`if (a \|\| b) { restore }` form: cse follows into the block) |
| a global load hoisted above union-member stores in ours | defocus-unit-lessons (`((u_long*)qp)[i]` stores, not `qp->ul64[i]`) |
| a register copy (`move aX,sY`) of an earlier value used in one block only | defocus-unit-lessons (a cse block boundary: an inline with two returns instead of a ternary) |
| `this` and a local swap saved registers, a shared restore tail | defocus-unit-lessons (restore written out at each exit; cross-jumping merges it back) |
| the original's loop counts down (bgez), ours up, or a giv reduced only in the original | loop-reversal-forces-giv (an up-counting source loop that loop.c reversed) |
| the original reloads a spilled variable right after a store, ours reuses the register | reload-inheritance-label (a label between: two ifs with identical bodies, cross-jumped later) |
| Temp in s3/t8, giv stepping far from its biv | `asm-temp-odd-register` |
| `bne; nop` where the original has `bnel` into the loop | a volatile load at the target: reorg never steals it (`_threadReadProc`) |
| several fields "look volatile", reloads after one store (Sony libs) | union-store-alias-zero |
| registers rotated by one in a block, hand shapes do not help | union-store-alias-zero (an inline's argument pseudos; decomp-permuter) |
| a draft says "near match" with no measured diff | remeasure-stale-drafts (its layout may hide it; it can match as it stands) |
| C units (lib/, libppp, sddrv) | `docs/sdk-leftovers.md` "Levers that worked in lib/", decomp-permuter-c-units |
| signal 11 in the cc step | cc1plus-silent-segfault, CLAUDE.md pitfalls (Ps2EeAs) |

Helpers in `tools/helpers/` (moved from `build/` 2026-11-07, run from the repository root; read one before using it;
copy it to `build/` to change it for an experiment): the method helpers named above, and `vtry.py` (enable a draft, apply
text variants, funcdiff each; `tryv.py`/`applyv.py`/`permfn.py` around it), `vifelse.py` / `ifeshow.sh` (the same for
`#if 0 ... #else` drafts), `dumpvar.py` (compile a variant with gcc dump flags such as `-dl -dg -dS`),
`permute_overload.py` (superseded by `tools/permuter.py --overload <params>`), `hill.py` (statement-order hill climb),
`rocmp.py` (rodata check), `vsgen.py`, `gpconv.py`, `coord_conv.py`, `swap_keep.py` (replace a stand-in with an
include, keeping the line count). `draftlib.py` is their shared draft finder (every layout, as `tools/drafts.py`).
One-off scripts of earlier sessions stay in the main checkout's `build/` (named in the memory notes; not maintained).

## Context economy

Keep output small: one function's assembly at a time; `funcdiff` without `--full`; logs to `build/*.log` with
`echo $?; tail -5`; never print a whole unit source, `grep -n` / `sed -n` the part you change.

## When to stop and ask the user

- A function or the unit's data needs a change to `tools/`, `configure.py`, `config/` (other than symbol_addrs
  names) or the compiler flags.
- V3 or V5 fails on `main` and the cause isn't in your change.
- Anything destructive (resetting branches, deleting drafts someone else wrote).
- Header cleanup: a partition fix that reaches more than about 20 includers or moves a type against the ref
  owner; string evidence that contradicts the ref; a new kind of mechanism; completion that needs changes to
  matched C beyond ref type corrections; a new opt-out macro more than
  about 5 units need; no net decrease of stand-ins plus PARTIAL markers after 3 consecutive units.
- **Done (cleanup/gprim-unify, merged 2026-11-09, user decision):** one System/Graphic/Gprim.h on the original's
  line layout from CGPrim on (`#line 72` before it; GprimFull.h and the #pragma interface/implementation pair gone: the
  image doesn't need them), the original's free MMI/VU0 inlines at 752-1055 (names ours, bodies and lines from the
  .mdebug: _makeQW at 969, _getHi64/_getX.._getW, _colToVec/_vecToCol, _vecToXYZ, _oneVector, _packWord, _screenClamp,
  _mulCol), 37 unit-local stand-ins replaced. Next (done 2026-11-20 as the original's System/Graphic/Drawable.h, cleanup/drawable-types, user decision): CDrawable/ALPHA/G_LAYER belong to DispList.h per the ref (DispList.h
  includes Gprim.h: a type move), FrecFont's parked makePkt can use _colToVec/_mulCol/_vecToCol, Gprim.h:827 unplaced.
- **Done (cleanup/coord-unify-types, merged 2026-11-10, user decision):** FVECTOR/IVECTOR/FMATRIX, F_UL/G_* and
  CCoord (against the ref's Camera.h: line markers 1009-1072) live in System/Coord.h on the original's lines; Vector.h
  is only CVector.
- **Done (cleanup/coord-unify-wrappers, merged 2026-11-10, step 2):** Coord.h has the ref's `extern "C"` sceVu0 block
  (64 local declarations gone), the ref's conversion operators of IVECTOR/FVECTOR/FMATRIX (`__opPA3_f`, `__opPA3_Cf`,
  `__opRA3_f`) and the original's free inlines at 340-643 on their lines (InversMatrix 340/613, ClampVector 344,
  UnitMatrix 354, RotMatrix/X/Y/Z 358-370, TransMatrix 396, CameraMatrix 407-418, ViewScreenMatrix 429-430,
  InterVector/XYZ 477-482, GetMaxMinToVector8 521, SetRotTransPersMatrix 563-570, by-value ApplyMatrix 632-635 and
  MulMatrix 640-643); the unit-local copies in ~70 units replaced, Coord.h line markers 330-650 equal the original's
  in all 509 C++ units. Bodies pass `.m`/`.v` (through the conversion operators cse keeps addresses the original
  recomputes). Some units include `coord.h` in lower case (Ride, CollUtilO, LightUnit, Atel, VSME, CollAttack,
  CollMapCamera, CollUtilF). partials.py counts the conversion operators as extra methods (superset +1, a tool limit).
- **Done (cleanup/coord-unify-rest, merged 2026-11-10, step 3):** the remaining Coord.h inlines on the original's lines
  (init0 87-91, FMATRIX getTrans/getTransRef/setTrans 158-161, FVECTOR2 200-201, G_*::set, IVECTOR/FVECTOR
  set/zero/init 680-733, operators 746-904 via the compound assignments, FMATRIX initWithScale/set/==/!= 919-955,
  CCoord::setTrans 1032); ~85 files call them, ~25 local helpers gone. Functions whose Coord.h line markers differ
  from the original's: 314 -> 50 (checker build/cu/clfw.py). Left: 24x line 910 (FMATRIX::init's body = the vu0.h:391
  asm unit matrix) and ModelMan's setCall (vu0.h 18/19/38): the vu0.h step; parked drafts (they still use the old
  forms); sites kept with a note (EventTrap setData, Player procAttackMove/setCure/exeDead, Camp setStatusWin1,
  Movement ctor, MSVideo _setXYZ, Anim _exeRootMove); 1124 = effect.h's getCoords PARTIAL; 160 = getTransRef
  overload constness unknown; 1019-1020 (Model link/setLocal: a CCoord member the ref lacks; left as is, user decision 2026-11-10).
  Guesses: init(FLOAT inW = 1.0f), the _FVECTOR overloads' parameter types, unary minus as -1.0f * *this.
- **Done (cleanup/math3d-h, merged 2026-11-10):** System/Math3D.h on the original's lines: CFrustum (isInit 59),
  `_sqrtf` (125-129) and `_fabsf` (133-137), asm volatile with `ret` (names ours, parameter `inValue` from the .mdebug).
  38 local copies in 37 units replaced (22 units now include Math3D.h, strings unchanged); builtin fabsf calls the
  original attributes to 137 (JiminyMemo, MapEnemy, LockOnManager, Movement Approach, CollAttack: its three reorg
  barrier asms gone) use the inline. Math3D.h marker differences 102 -> 1 (CollUtilO distanceLineO keeps an
  early-clobber copy with a note). Left (both done 2026-11-20, cleanup/math3d-locals): CollDisp's local _sqrtf (its sqrt.s is CollDisp.cpp:352, not the header);
  CollDisp, DispList, Gprim still declare `namespace Math3D` locally (strings not checked).
- **Done (cleanup/cardkind-h, merged 2026-11-10, user request):** Game/CardKind.h on the original's lines: the
  `static const CARD_DATA cardDataTbl[224]` (gcc emits it, with its strings at the end of .rodata, only in units that
  reference it: the image's 23 copies) and CARD::init(USHORT inKind, BYTE inNumber = 0xFF) at 553-558 (default a
  guess; BYTE from andi 0xff), getTexNo 561, getTexPos 564. 23 local table copies and the card helpers (_setCard*,
  _makeCardNK, VSME setCard, JiminyMemo getCardData) in 22 units replaced; CardKind.h marker differences 80 -> 1 (Camp
  setMapCardWin, parked: it kept _setCardNK until 2026-11-19, now CARD::init: 0). partials.py now skips a header's static const initializer in the
  string check. Open (user question, not asked yet): CARD_KIND/CARD_CATEGORY0/1 probably sat in the original's
  CardKind.h below 534; ours in Game/CardKindEnum.h (PARTIAL), the ref puts CARD_KIND in BattleEnemy.h.
- **Done (cleanup/coord-unify-vu0, merged 2026-11-10, step 4):** the original's System/Graphic/VuCode/vu0.h (no ref
  file: inlines only, names ours) with its inlines on lines 15-820, included by Coord.h after the classes and the
  sceVu0 block (so ModelMan's FVECTOR::set calls stay out of line: VECTOR_H_SET_CALL gone). FMATRIX::init at 910 calls
  the 383-391 unit matrix; 37 unit-matrix copies, Coord.cpp's 25 asm leaves and DispList/ModelMan/EffectMan helpers
  replaced. Differing vu0.h markers 125 -> 6 (Map init/disp, Math3D InvMatrix parked; EffectMan _updateCoord 535 code
  equal; Model checkBBox kept with a note; resultCheckBBox(CCoord&) 94 = branching asm kept in C), Coord.h 50 -> 26
  (build/vu/clfw.py --file vu0.h). Kept in asm with MATCH: the mfc1 of ScaleVector/ScaleVectorXYZ (Sony's libvu0
  form), vu0LengthSq's mtc1 (no GPR -> FPR move in C). Next: PackMan.h's free inlines 117-128 (done 2026-11-20; Math3D.h's
  _sqrtf/_fabsf: done, cleanup/math3d-h).
- **Done (cleanup/vector-types, merged 2026-11-07; superseded 2026-11-10, now in Coord.h):** F_UL, G_XY, G_XYZ, G_RGBA, G_UV,
  G_ST at the end of System/Vector.h and the C++ QWdata after khtypes.h's u_int128 (the original's .mdebug type order,
  against the ref's placement; user decision). The former `D2MAN_H_PATH`/`RSRCDATA_H_FULL` entry is settled (checked 2026-11-07): RSRCDATA_H_FULL was dropped
  on 2026-11-02 (bfbdb0dd), 2DMan.h's classes are complete and ungated in all 166 includers (strings ok), and
  D2MAN_H_PATH is a path override like GPRIM_H_PATH: the 2d units name the header `c:/KHCOM/MainApp/...` (without it
  2DLay's assert strings change, tested). Nothing waits on a decision here.
- When the user runs a /loop unattended, decide these cases yourself, log the decision and continue
  (unattended-decide-stop-cases).
