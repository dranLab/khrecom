/* System/Graphic/Effect/libppp/pppfunctbl.c: the particle programs' function table (a data-only unit). */
#include "pppfunctbl.h"

/* The programs' functions (their units' headers declare them with parameters; the debug info doesn't show which
   declarations this file saw). */
void pppKeThResCon(), pppKeThRes8Con(), pppKeThRes8x4Con(), pppKeThRes8x128Con(), pppKeThRes16Con();
void pppKeThRes16x4Con(), pppKeThRes16x64Con(), pppKeThRes24Con(), pppKeThRes24x4Con(), pppKeThRes32Con();
void pppKeThRes32x4Con(), pppKeThRes32x32Con(), pppKeThRes40Con(), pppKeThRes40x4Con(), pppKeThRes48Con();
void pppKeThRes48x4Con(), pppKeThRes64Con(), pppKeThRes64x4Con(), pppKeThRes64x16Con(), pppKeThRes128Con();
void pppKeThRes128x4Con(), pppKeThRes128x8Con(), pppKeThRes255Con(), pppKeThRes255x4Con(), pppKeHitBall();
void pppKeHitBallCon(), pppKeGrvTgt(), pppKeGrvTgtCon(), pppAccele(), pppAcceleCon(), pppAngAccele();
void pppAngAcceleCon(), pppSclAccele(), pppSclAcceleCon(), pppColAccele(), pppColAcceleCon(), pppEiWfacc();
void pppKeHmgEff(), pppKeHmgEffCon(), pppKeGrvEff(), pppKeGrvEffCon(), pppKeHitChkPxB(), pppKeHitChkPxBCon();
void pppMove(), pppMoveCon(), pppAngMove(), pppAngMoveCon(), pppSclMove(), pppSclMoveCon(), pppColMove();
void pppColMoveCon(), pppPoint(), pppPointCon(), pppAngle(), pppAngleCon(), pppScale(), pppScaleCon(), pppColor();
void pppColorCon(), pppPObjPoint(), pppVertexAttend(), pppEiWindFun(), pppEiWindFunCon(), pppKeMvYpEff();
void pppKeDrct(), pppKeDrctCon(), pppVtMime(), pppDrawVtMime(), pppVtMimeCon(), pppVtMimeCon2(), pppVtMimeDes();
void pppKeTkFadeDraw(), pppKeTkFadeCon(), pppRandFloat(), pppRandUpFloat(), pppRandDownFloat(), pppRandChar();
void pppRandUpChar(), pppRandDownChar(), pppRandShort(), pppRandUpShort(), pppRandDownShort(), pppRandInt();
void pppRandUpInt(), pppRandDownInt(), pppRandFV(), pppRandUpFV(), pppRandDownFV(), pppRandIV(), pppRandUpIV();
void pppRandDownIV(), pppRandCV(), pppRandUpCV(), pppRandDownCV(), pppRandHCV(), pppRandUpHCV(), pppRandDownHCV();
void pppSRandFV(), pppSRandUpFV(), pppSRandDownFV(), pppSRandCV(), pppSRandUpCV(), pppSRandDownCV(), pppSRandHCV();
void pppSRandUpHCV(), pppSRandDownHCV(), pppSMatrix(), pppKeMatSN(), pppKeMatSNCon(), pppMatrixXYZ(), pppMatrixXZY();
void pppMatrixYZX(), pppMatrixYXZ(), pppMatrixZXY(), pppMatrixZYX(), pppMatrixLoc(), pppMatrixScl();
void pppRyjMatrixNoRot(), pppKeMatPht(), pppRyjMatrixWorldXYZ(), pppRyjMatrixWorldXYZCon(), pppRyjMatrixWorldXZY();
void pppRyjMatrixWorldXZYCon(), pppRyjMatrixWorldYXZ(), pppRyjMatrixWorldYXZCon(), pppRyjMatrixWorldYZX();
void pppRyjMatrixWorldYZXCon(), pppRyjMatrixWorldZXY(), pppRyjMatrixWorldZXYCon(), pppRyjMatrixWorldZYX();
void pppRyjMatrixWorldZYXCon(), pppParMatrix(), pppKeParMatR(), pppChrSclXYZMatrix(), pppChrSclXZMatrix();
void pppChrSclYMatrix(), pppChrYSclXYZMatrix(), pppChrXSclXYZMatrix(), pppDrawMatrix(), pppDrawMatrixFront();
void pppDrawMatrixNoRot(), pppDrawMatrixWood(), pppDrawMatrixWoodSta(), pppKeDMatDraw(), pppKeDMatFrDraw();
void pppKeDMatPhtDraw(), pppKeDMatPhtFrDraw(), pppRyjDrawDrawMatrixWorld(), pppRyjDrawMatrixWorldCon();
void pppRyjDrawDrawMatrixWorldFront(), pppRyjDrawMatrixWorldFrontCon(), pppRyjDrawDrawMatrixWorldNoRot();
void pppRyjDrawMatrixWorldNoRotCon(), pppRyjDrawDrawMatrixWorldWood(), pppRyjDrawMatrixWorldWoodCon();
void pppKeZCrctDraw(), pppKeZCrctShpDraw(), pppKeThTp(), pppKeThTpCon(), pppKeThTp2Con(), pppKeThSft();
void pppKeThSftCon(), pppKeTh(), pppKeThDraw(), pppKeThCon(), pppKeThCon2(), pppKeThDes(), pppDrawMdl();
void pppDrawMdlSemi(), pppDrawMdlTs(), pppDrawDrawMdlTs(), pppDrawMdlTsCon(), pppDrawMdl2(), pppDrawMdlSemi2();
void pppDrawMdlTs2(), pppDrawDrawMdlTs2(), pppDrawMdlTs2Con(), pppDrawMdl3(), pppDrawMdlSemi3(), pppDrawMdlTs3();
void pppDrawDrawMdlTs3(), pppDrawMdlTs3Con(), pppDrawMdlSeaDraw(), pppDrawMdlSeaConstruct(), pppDrawMdlSeaDestruct();
void pppDrawShape(), pppDrawDrawShape(), pppDrawShapeConstruct(), pppDrawShapeX(), pppDrawDrawShapeX();
void pppDrawShapeXConstruct(), pppDrawShapeFieldDraw(), pppDrawShapeFieldConstruct(), pppDrawShapeFieldDestruct();
void pppKeMdlBmpDraw(), pppKeMdlBmpCon(), pppKeMdlBmpCon2(), pppKeMdlDttDraw(), pppKeMdlDttCon(), pppKeMdlDttCon2();
void pppKeMdlTfdDraw(), pppKeMdlTfdCon(), pppKeMdlTfdUvDraw(), pppKeMdlTfdUvCon(), pppKeMdlTfd2Draw();
void pppKeMdlTfd2Con(), pppKeMdlTfdUv2Draw(), pppKeMdlTfdUv2Con(), pppKeMdlTfd3Draw(), pppKeMdlTfd3Con();
void pppKeMdlTfdUv3Draw(), pppKeMdlTfdUv3Con(), pppKeShpTail(), pppKeShpTailDraw(), pppKeShpTailCon();
void pppKeShpTailX(), pppKeShpTailXDraw(), pppKeShpTailXCon(), pppKeShpTail2(), pppKeShpTail2Draw();
void pppKeShpTail2Con(), pppKeShpTail2X(), pppKeShpTail2XDraw(), pppKeShpTail2XCon(), pppKeShpTail3();
void pppKeShpTail3Draw(), pppKeShpTail3Con(), pppKeShpTail3Con2(), pppKeShpTail3X(), pppKeShpTail3XDraw();
void pppKeShpTail3XCon(), pppKeShpTail3XCon2(), pppKeShpTailPht(), pppKeShpTailPhtDraw(), pppKeShpTailPhtCon();
void pppKeShpTailPhtCon2(), pppKeShpTailLc(), pppKeShpTailLcDraw(), pppKeShpTailLcCon(), pppKeShpDtt();
void pppKeShpDttDraw(), pppKeShpDttCon(), pppRyjDrawShipoly(), pppRyjDrawDrawShipoly(), pppRyjDrawShipolyCon();
void pppRyjDrawShipolyDes(), pppDrawHook(), pppPointAp(), pppPointApCon(), pppPointRAp(), pppPointRApCon();
void pppVertexAp(), pppVertexApCon(), pppSegmentAp(), pppFaceAp(), pppVertexApLc(), pppVertexApLcCon();
void pppVertexApAt(), pppVertexApAtCon(), pppKeBornRnd(), pppKeBornRndCon(), pppKeBornRnd2(), pppKeBornRnd2Con();
void pppKeBornRnd3(), pppKeBornRnd3Con(), pppKeBornRnd4(), pppKeBornRnd4Con(), pppKeBornRnd5(), pppKeBornRnd5Con();
void pppKeBornRnd6(), pppKeBornRnd6Con(), pppKeBornPtCmpl(), pppKeBornPtCmplCon(), pppKeHitBorn(), pppKeHitBornCon();
void pppKeThHitBorn(), pppKeThHitBornCon(), pppKeLnsLpSft(), pppKeLnsLpSftCon(), pppKeLnsLp(), pppKeLnsLpDraw();
void pppKeLnsLpCon(), pppKeLnsLpCon2(), pppKeLnsArnd(), pppKeLnsArndDraw(), pppKeLnsArndCon(), pppKeLnsClm();
void pppKeLnsClmDraw(), pppKeLnsClmCon(), pppKeLnsCrn(), pppKeLnsCrnDraw(), pppKeLnsCrnCon(), pppKeLnsFls();
void pppKeLnsFlsDraw(), pppKeLnsFlsCon(), pppKeAcmSolidEnd(), pppKeThLz(), pppKeThLzCon(), pppKeThLzDes();
void pppKeThCp(), pppKeThCpCon(), pppKeThCpDes(), pppKeThCpSft(), pppKeAccSpdSv(), pppKeAccSpdSvCon();
void pppRyjDrawShipolyBone(), pppRyjDrawDrawShipolyBone(), pppRyjDrawShipolyBoneCon(), pppRyjDrawShipolyBoneDes();
void pppRyjMegaBirth(), pppRyjDrawMegaBirth(), pppRyjMegaBirthCon(), pppRyjMegaBirthDes(), pppRyjMngFlag();
void pppRyjDrawMegaBirthPrize(), pppRyjMegaBirthPrizeCon(), pppRyjMegaPlace(), pppRyjDrawMegaPlace();
void pppRyjMegaPlaceCon(), pppRyjMegaPlaceDes(), pppRyjMegaPlaceShape(), pppRyjMegaPlaceShapeCon();
void pppRyjMegaPlaceModel(), pppRyjMegaPlaceModelCon(), pppRyjMegaPlaceLamp(), pppRyjMegaPlaceLampCon();
void pppRyjMegaBirthModel(), pppRyjDrawMegaBirthModel(), pppRyjMegaBirthModelCon(), pppRyjMegaBirthModelDes();
void pppRyjDrawKekoto(), pppRyjDrawDrawKekoto(), pppRyjDrawKekotoCon(), pppMoveLoop(), pppMoveLoopCon();
void pppMoveLoopCon2(), pppAngMoveLoop(), pppAngMoveLoopCon(), pppAngMoveLoopCon2(), pppSclMoveLoop();
void pppSclMoveLoopCon(), pppSclMoveLoopCon2(), pppPointLoop(), pppPointLoopCon(), pppPointLoopCon2();
void pppAngleLoop(), pppAngleLoopCon(), pppAngleLoopCon2(), pppScaleLoop(), pppScaleLoopCon(), pppScaleLoopCon2();
void pppMatrixLoop(), pppDrawMatrixLoop(), pppDrawMdlLoopCalc(), pppDrawMdlLoopDraw(), pppDrawMdlLoopConstruct();
void pppDrawMdlLoopConstruct2(), pppDrawMdlLoopDestruct(), pppDrawMdlLoopZCalc(), pppDrawMdlLoopZDraw();
void pppDrawMdlLoopZConstruct(), pppDrawMdlLoopZConstruct2(), pppDrawMdlLoopZDestruct(), pppRyjLight();
void pppRyjLightCon(), pppRyjLightDes(), pppKeLnsLpT(), pppKeLnsLpTDraw(), pppKeLnsLpTCon(), pppKeLnsLpTCon2();
void pppKeLnsLpTDes(), pppKeLnsArndT(), pppKeLnsArndTDraw(), pppKeLnsArndTCon(), pppKeLnsArndTDes(), pppKeLnsClmT();
void pppKeLnsClmTDraw(), pppKeLnsClmTCon(), pppKeLnsClmTDes(), pppKeLnsCrnT(), pppKeLnsCrnTDraw(), pppKeLnsCrnTCon();
void pppKeLnsCrnTDes(), pppKeLnsFlsT(), pppKeLnsFlsTDraw(), pppKeLnsFlsTCon(), pppKeLnsFlsTDes();
void pppRyjDrawDrawMatrixWorldDtt(), pppRyjDrawMatrixWorldDttCon(), pppRyjDrawDrawMatrixWorldDttFr();
void pppRyjDrawMatrixWorldDttFrCon(), pppRyjMegaBirthFilter(), pppRyjDrawMegaBirthFilter();
void pppRyjMegaBirthFilterSta(), pppRyjMegaBirthFilterCon(), pppRyjMegaBirthFilterDes();
void pppRyjMegaBirthModelFilter(), pppRyjDrawMegaBirthModelFilter(), pppRyjMegaBirthModelFilterSta();
void pppRyjMegaBirthModelFilterCon(), pppRyjMegaBirthModelFilterDes(), pppMatrixLoopXYZ(), pppMatrixLoopXZY();
void pppMatrixLoopYXZ(), pppMatrixLoopYZX(), pppMatrixLoopZXY(), pppMatrixLoopZYX(), pppSnoScaleAll();
void pppSnoScaleAllCon(), pppSnoMdlDttNormDraw(), pppSnoMdlDttNormCon(), pppSnoMdlDttNormCon2();
void pppRyjDrawMegaBirthUserCtrl(), pppRyjMegaBirthUserCtrlCon(), pppRyjDrawMegaBirthUserCtrl2();
void pppRyjMegaBirthUserCtrl2Con(), pppEiDrawShipoly(), pppEiDrawDrawShipoly(), pppEiDrawShipolyCon();
void pppEiDrawShipolyCon2(), pppEiDrawShipolyDes(), pppRyjDrawMegaBirthUserCtrl3(), pppRyjMegaBirthUserCtrl3Con();

pppProg pppProgTbl[244] = {
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { "pppDummyFunc", 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { "pppKeThRes", 0, 0, 0, 0, 0, 0, pppKeThResCon, 0, 0 },
    { "pppKeThRes8", 0, 0, 0, 0, 0, 0, pppKeThRes8Con, 0, 0 },
    { "pppKeThRes8x4", 0, 0, 0, 0, 0, 0, pppKeThRes8x4Con, 0, 0 },
    { "pppKeThRes8x128", 0, 0, 0, 0, 0, 0, pppKeThRes8x128Con, 0, 0 },
    { "pppKeThRes16", 0, 0, 0, 0, 0, 0, pppKeThRes16Con, 0, 0 },
    { "pppKeThRes16x4", 0, 0, 0, 0, 0, 0, pppKeThRes16x4Con, 0, 0 },
    { "pppKeThRes16x64", 0, 0, 0, 0, 0, 0, pppKeThRes16x64Con, 0, 0 },
    { "pppKeThRes24", 0, 0, 0, 0, 0, 0, pppKeThRes24Con, 0, 0 },
    { "pppKeThRes24x4", 0, 0, 0, 0, 0, 0, pppKeThRes24x4Con, 0, 0 },
    { "pppKeThRes32", 0, 0, 0, 0, 0, 0, pppKeThRes32Con, 0, 0 },
    { "pppKeThRes32x4", 0, 0, 0, 0, 0, 0, pppKeThRes32x4Con, 0, 0 },
    { "pppKeThRes32x32", 0, 0, 0, 0, 0, 0, pppKeThRes32x32Con, 0, 0 },
    { "pppKeThRes40", 0, 0, 0, 0, 0, 0, pppKeThRes40Con, 0, 0 },
    { "pppKeThRes40x4", 0, 0, 0, 0, 0, 0, pppKeThRes40x4Con, 0, 0 },
    { "pppKeThRes48", 0, 0, 0, 0, 0, 0, pppKeThRes48Con, 0, 0 },
    { "pppKeThRes48x4", 0, 0, 0, 0, 0, 0, pppKeThRes48x4Con, 0, 0 },
    { "pppKeThRes64", 0, 0, 0, 0, 0, 0, pppKeThRes64Con, 0, 0 },
    { "pppKeThRes64x4", 0, 0, 0, 0, 0, 0, pppKeThRes64x4Con, 0, 0 },
    { "pppKeThRes64x16", 0, 0, 0, 0, 0, 0, pppKeThRes64x16Con, 0, 0 },
    { "pppKeThRes128", 0, 0, 0, 0, 0, 0, pppKeThRes128Con, 0, 0 },
    { "pppKeThRes128x4", 0, 0, 0, 0, 0, 0, pppKeThRes128x4Con, 0, 0 },
    { "pppKeThRes128x8", 0, 0, 0, 0, 0, 0, pppKeThRes128x8Con, 0, 0 },
    { "pppKeThRes255", 0, 0, 0, 0, 0, 0, pppKeThRes255Con, 0, 0 },
    { "pppKeThRes255x4", 0, 0, 0, 0, 0, 0, pppKeThRes255x4Con, 0, 0 },
    { "pppKeHitBall", pppKeHitBall, 0, 0, 0, 0, 0, pppKeHitBallCon, 0, 0 },
    { "pppKeGrvTgt", pppKeGrvTgt, 0, 0, 0, 0, 0, pppKeGrvTgtCon, 0, 0 },
    { "pppAccele", pppAccele, 0, 0, 0, 0, 0, pppAcceleCon, pppAcceleCon, 0 },
    { "pppAngAccele", pppAngAccele, 0, 0, 0, 0, 0, pppAngAcceleCon, pppAngAcceleCon, 0 },
    { "pppSclAccele", pppSclAccele, 0, 0, 0, 0, 0, pppSclAcceleCon, pppSclAcceleCon, 0 },
    { "pppColAccele", pppColAccele, 0, 0, 0, 0, 0, pppColAcceleCon, pppColAcceleCon, 0 },
    { "pppEiWfacc", pppEiWfacc, 0, 0, 0, 0, 0, 0, 0, 0 },
    { "pppKeHmgEff", pppKeHmgEff, 0, 0, 0, 0, 0, pppKeHmgEffCon, 0, 0 },
    { "pppKeGrvEff", pppKeGrvEff, 0, 0, 0, 0, 0, pppKeGrvEffCon, 0, 0 },
    { "pppKeHitChkPxB", pppKeHitChkPxB, 0, 0, 0, 0, 0, pppKeHitChkPxBCon, 0, 0 },
    { "pppMove", pppMove, 0, 0, 0, 0, 0, pppMoveCon, pppMoveCon, 0 },
    { "pppAngMove", pppAngMove, 0, 0, 0, 0, 0, pppAngMoveCon, pppAngMoveCon, 0 },
    { "pppSclMove", pppSclMove, 0, 0, 0, 0, 0, pppSclMoveCon, pppSclMoveCon, 0 },
    { "pppColMove", pppColMove, 0, 0, 0, 0, 0, pppColMoveCon, pppColMoveCon, 0 },
    { "pppPoint", pppPoint, 0, 0, 0, 0, 0, pppPointCon, pppPointCon, 0 },
    { "pppAngle", pppAngle, 0, 0, 0, 0, 0, pppAngleCon, pppAngleCon, 0 },
    { "pppScale", pppScale, 0, 0, 0, 0, 0, pppScaleCon, pppScaleCon, 0 },
    { "pppColor", pppColor, 0, 0, 0, 0, 0, pppColorCon, pppColorCon, 0 },
    { "pppPObjPoint", pppPObjPoint, 0, 0, 0, 0, 0, 0, 0, 0 },
    { "pppVertexAttend", pppVertexAttend, 0, 0, 0, 0, 0, 0, 0, 0 },
    { "pppEiWindFun", pppEiWindFun, 0, 0, 0, 0, 0, pppEiWindFunCon, 0, 0 },
    { "pppKeMvYpEff", pppKeMvYpEff, 0, 0, 0, 0, 0, 0, 0, 0 },
    { "pppKeDrct", pppKeDrct, 0, 0, 0, 0, 0, pppKeDrctCon, 0, 0 },
    { "pppVtMime", pppVtMime, 0, pppDrawVtMime, 0, 0, 0, pppVtMimeCon, pppVtMimeCon2, pppVtMimeDes },
    { "pppKeTkFade", 0, 0, pppKeTkFadeDraw, 0, 0, 0, pppKeTkFadeCon, pppKeTkFadeCon, 0 },
    { "pppRandFloat", pppRandFloat, 0, 0, 0, 0, 0, 0, 0, 0 },
    { "pppRandUpFloat", pppRandUpFloat, 0, 0, 0, 0, 0, 0, 0, 0 },
    { "pppRandDownFloat", pppRandDownFloat, 0, 0, 0, 0, 0, 0, 0, 0 },
    { "pppRandChar", pppRandChar, 0, 0, 0, 0, 0, 0, 0, 0 },
    { "pppRandUpChar", pppRandUpChar, 0, 0, 0, 0, 0, 0, 0, 0 },
    { "pppRandDownChar", pppRandDownChar, 0, 0, 0, 0, 0, 0, 0, 0 },
    { "pppRandShort", pppRandShort, 0, 0, 0, 0, 0, 0, 0, 0 },
    { "pppRandUpShort", pppRandUpShort, 0, 0, 0, 0, 0, 0, 0, 0 },
    { "pppRandDownShort", pppRandDownShort, 0, 0, 0, 0, 0, 0, 0, 0 },
    { "pppRandInt", pppRandInt, 0, 0, 0, 0, 0, 0, 0, 0 },
    { "pppRandUpInt", pppRandUpInt, 0, 0, 0, 0, 0, 0, 0, 0 },
    { "pppRandDownInt", pppRandDownInt, 0, 0, 0, 0, 0, 0, 0, 0 },
    { "pppRandFV", pppRandFV, 0, 0, 0, 0, 0, 0, 0, 0 },
    { "pppRandUpFV", pppRandUpFV, 0, 0, 0, 0, 0, 0, 0, 0 },
    { "pppRandDownFV", pppRandDownFV, 0, 0, 0, 0, 0, 0, 0, 0 },
    { "pppRandIV", pppRandIV, 0, 0, 0, 0, 0, 0, 0, 0 },
    { "pppRandUpIV", pppRandUpIV, 0, 0, 0, 0, 0, 0, 0, 0 },
    { "pppRandDownIV", pppRandDownIV, 0, 0, 0, 0, 0, 0, 0, 0 },
    { "pppRandCV", pppRandCV, 0, 0, 0, 0, 0, 0, 0, 0 },
    { "pppRandUpCV", pppRandUpCV, 0, 0, 0, 0, 0, 0, 0, 0 },
    { "pppRandDownCV", pppRandDownCV, 0, 0, 0, 0, 0, 0, 0, 0 },
    { "pppRandHCV", pppRandHCV, 0, 0, 0, 0, 0, 0, 0, 0 },
    { "pppRandUpHCV", pppRandUpHCV, 0, 0, 0, 0, 0, 0, 0, 0 },
    { "pppRandDownHCV", pppRandDownHCV, 0, 0, 0, 0, 0, 0, 0, 0 },
    { "pppSRandFV", pppSRandFV, 0, 0, 0, 0, 0, 0, 0, 0 },
    { "pppSRandUpFV", pppSRandUpFV, 0, 0, 0, 0, 0, 0, 0, 0 },
    { "pppSRandDownFV", pppSRandDownFV, 0, 0, 0, 0, 0, 0, 0, 0 },
    { "pppSRandCV", pppSRandCV, 0, 0, 0, 0, 0, 0, 0, 0 },
    { "pppSRandUpCV", pppSRandUpCV, 0, 0, 0, 0, 0, 0, 0, 0 },
    { "pppSRandDownCV", pppSRandDownCV, 0, 0, 0, 0, 0, 0, 0, 0 },
    { "pppSRandHCV", pppSRandHCV, 0, 0, 0, 0, 0, 0, 0, 0 },
    { "pppSRandUpHCV", pppSRandUpHCV, 0, 0, 0, 0, 0, 0, 0, 0 },
    { "pppSRandDownHCV", pppSRandDownHCV, 0, 0, 0, 0, 0, 0, 0, 0 },
    { "pppSMatrix", pppSMatrix, 0, 0, 0, 0, 0, 0, 0, 0 },
    { "pppKeMatSN", pppKeMatSN, 0, 0, 0, 0, 0, pppKeMatSNCon, 0, 0 },
    { "pppMatrix", pppMatrixXYZ, 0, 0, 0, 0, 0, 0, 0, 0 },
    { "pppMatrixXYZ", pppMatrixXYZ, 0, 0, 0, 0, 0, 0, 0, 0 },
    { "pppMatrixXZY", pppMatrixXZY, 0, 0, 0, 0, 0, 0, 0, 0 },
    { "pppMatrixYZX", pppMatrixYZX, 0, 0, 0, 0, 0, 0, 0, 0 },
    { "pppMatrixYXZ", pppMatrixYXZ, 0, 0, 0, 0, 0, 0, 0, 0 },
    { "pppMatrixZXY", pppMatrixZXY, 0, 0, 0, 0, 0, 0, 0, 0 },
    { "pppMatrixZYX", pppMatrixZYX, 0, 0, 0, 0, 0, 0, 0, 0 },
    { "pppMatrixLoc", pppMatrixLoc, 0, 0, 0, 0, 0, 0, 0, 0 },
    { "pppMatrixScl", pppMatrixScl, 0, 0, 0, 0, 0, 0, 0, 0 },
    { "pppMatrixFront", 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { "pppRyjMatrixNoRot", pppRyjMatrixNoRot, 0, 0, 0, 0, 0, 0, 0, 0 },
    { "pppKeMatPht", pppKeMatPht, 0, 0, 0, 0, 0, 0, 0, 0 },
    { "pppRyjMatrixWorld", pppRyjMatrixWorldXYZ, 0, 0, 0, 0, 0, pppRyjMatrixWorldXYZCon, 0, 0 },
    { "pppRyjMatrixWorldXYZ", pppRyjMatrixWorldXYZ, 0, 0, 0, 0, 0, pppRyjMatrixWorldXYZCon, 0, 0 },
    { "pppRyjMatrixWorldXZY", pppRyjMatrixWorldXZY, 0, 0, 0, 0, 0, pppRyjMatrixWorldXZYCon, 0, 0 },
    { "pppRyjMatrixWorldYXZ", pppRyjMatrixWorldYXZ, 0, 0, 0, 0, 0, pppRyjMatrixWorldYXZCon, 0, 0 },
    { "pppRyjMatrixWorldYZX", pppRyjMatrixWorldYZX, 0, 0, 0, 0, 0, pppRyjMatrixWorldYZXCon, 0, 0 },
    { "pppRyjMatrixWorldZXY", pppRyjMatrixWorldZXY, 0, 0, 0, 0, 0, pppRyjMatrixWorldZXYCon, 0, 0 },
    { "pppRyjMatrixWorldZYX", pppRyjMatrixWorldZYX, 0, 0, 0, 0, 0, pppRyjMatrixWorldZYXCon, 0, 0 },
    { "pppParMatrix", pppParMatrix, 0, 0, 0, 0, 0, 0, 0, 0 },
    { "pppKeParMatR", pppKeParMatR, 0, 0, 0, 0, 0, 0, 0, 0 },
    { "pppChrSclXYZMatrix", pppChrSclXYZMatrix, 0, 0, 0, 0, 0, 0, 0, 0 },
    { "pppChrSclXZMatrix", pppChrSclXZMatrix, 0, 0, 0, 0, 0, 0, 0, 0 },
    { "pppChrSclYMatrix", pppChrSclYMatrix, 0, 0, 0, 0, 0, 0, 0, 0 },
    { "pppChrYSclXYZMatrix", pppChrYSclXYZMatrix, 0, 0, 0, 0, 0, 0, 0, 0 },
    { "pppChrXSclXYZMatrix", pppChrXSclXYZMatrix, 0, 0, 0, 0, 0, 0, 0, 0 },
    { "pppDrawMatrix", pppDrawMatrix, 0, 0, 0, 0, 0, 0, 0, 0 },
    { "pppDrawMatrixFront", pppDrawMatrixFront, 0, 0, 0, 0, 0, 0, 0, 0 },
    { "pppDrawMatrixNoRot", pppDrawMatrixNoRot, 0, 0, 0, 0, 0, 0, 0, 0 },
    { "pppDrawMatrixWood", pppDrawMatrixWood, 0, 0, 0, pppDrawMatrixWoodSta, 0, 0, 0, 0 },
    { "pppKeDMat", pppKeDMatDraw, 0, 0, 0, 0, 0, 0, 0, 0 },
    { "pppKeDMatFr", pppKeDMatFrDraw, 0, 0, 0, 0, 0, 0, 0, 0 },
    { "pppKeDMatPht", pppKeDMatPhtDraw, 0, 0, 0, 0, 0, 0, 0, 0 },
    { "pppKeDMatPhtFr", pppKeDMatPhtFrDraw, 0, 0, 0, 0, 0, 0, 0, 0 },
    { "pppRyjDrawMatrixWorld", pppRyjDrawDrawMatrixWorld, 0, 0, 0, 0, 0, pppRyjDrawMatrixWorldCon, 0, 0 },
    { "pppRyjDrawMatrixWorldFront", pppRyjDrawDrawMatrixWorldFront, 0, 0, 0, 0, 0, pppRyjDrawMatrixWorldFrontCon, 0, 0 },
    { "pppRyjDrawMatrixWorldNoRot", pppRyjDrawDrawMatrixWorldNoRot, 0, 0, 0, 0, 0, pppRyjDrawMatrixWorldNoRotCon, 0, 0 },
    { "pppRyjDrawMatrixWorldWood", pppRyjDrawDrawMatrixWorldWood, 0, 0, 0, 0, 0, pppRyjDrawMatrixWorldWoodCon, 0, 0 },
    { "pppKeZCrct", pppKeZCrctDraw, 0, 0, 0, 0, 0, 0, 0, 0 },
    { "pppKeZCrctShp", pppKeZCrctShpDraw, 0, 0, 0, 0, 0, 0, 0, 0 },
    { "pppKeThTp", pppKeThTp, 0, 0, 0, 0, 0, pppKeThTpCon, 0, 0 },
    { "pppKeThTp2", pppKeThTp, 0, 0, 0, 0, 0, pppKeThTp2Con, 0, 0 },
    { "pppKeThSft", pppKeThSft, 0, 0, 0, 0, 0, pppKeThSftCon, pppKeThSftCon, 0 },
    { "pppKeTh", pppKeTh, 0, pppKeThDraw, 0, 0, 0, pppKeThCon, pppKeThCon2, pppKeThDes },
    { "pppDrawMdlBS", 0, 0, pppDrawMdl, 0, 0, 0, 0, 0, 0 },
    { "pppDrawMdl", 0, 0, pppDrawMdl, 0, 0, 0, 0, 0, 0 },
    { "pppDrawMdlSemi", 0, 0, pppDrawMdlSemi, 0, 0, 0, 0, 0, 0 },
    { "pppDrawMdlTs", pppDrawMdlTs, 0, pppDrawDrawMdlTs, 0, 0, 0, pppDrawMdlTsCon, pppDrawMdlTsCon, 0 },
    { "pppDrawMdl2", 0, 0, pppDrawMdl2, 0, 0, 0, 0, 0, 0 },
    { "pppDrawMdlSemi2", 0, 0, pppDrawMdlSemi2, 0, 0, 0, 0, 0, 0 },
    { "pppDrawMdlTs2", pppDrawMdlTs2, 0, pppDrawDrawMdlTs2, 0, 0, 0, pppDrawMdlTs2Con, pppDrawMdlTs2Con, 0 },
    { "pppDrawMdl3", 0, 0, pppDrawMdl3, 0, 0, 0, 0, 0, 0 },
    { "pppDrawMdlSemi3", 0, 0, pppDrawMdlSemi3, 0, 0, 0, 0, 0, 0 },
    { "pppDrawMdlTs3", pppDrawMdlTs3, 0, pppDrawDrawMdlTs3, 0, 0, 0, pppDrawMdlTs3Con, pppDrawMdlTs3Con, 0 },
    { "pppDrawMdlSea", 0, 0, pppDrawMdlSeaDraw, 0, 0, 0, pppDrawMdlSeaConstruct, 0, pppDrawMdlSeaDestruct },
    { "pppDrawShape", pppDrawShape, 0, pppDrawDrawShape, 0, 0, 0, pppDrawShapeConstruct, pppDrawShapeConstruct, 0 },
    { "pppDrawShapeX", pppDrawShapeX, 0, pppDrawDrawShapeX, 0, 0, 0, pppDrawShapeXConstruct, pppDrawShapeXConstruct, 0 },
    { "pppDrawShapeField", 0, 0, pppDrawShapeFieldDraw, 0, 0, 0, pppDrawShapeFieldConstruct, 0, pppDrawShapeFieldDestruct },
    { "pppKeMdlBmp", 0, 0, pppKeMdlBmpDraw, 0, 0, 0, pppKeMdlBmpCon, pppKeMdlBmpCon2, 0 },
    { "pppKeMdlDtt", 0, 0, pppKeMdlDttDraw, 0, 0, 0, pppKeMdlDttCon, pppKeMdlDttCon2, 0 },
    { "pppKeMdlTfd", 0, 0, pppKeMdlTfdDraw, 0, 0, 0, pppKeMdlTfdCon, 0, 0 },
    { "pppKeMdlTfdUv", 0, 0, pppKeMdlTfdUvDraw, 0, 0, 0, pppKeMdlTfdUvCon, 0, 0 },
    { "pppKeMdlTfd2", 0, 0, pppKeMdlTfd2Draw, 0, 0, 0, pppKeMdlTfd2Con, 0, 0 },
    { "pppKeMdlTfdUv2", 0, 0, pppKeMdlTfdUv2Draw, 0, 0, 0, pppKeMdlTfdUv2Con, 0, 0 },
    { "pppKeMdlTfd3", 0, 0, pppKeMdlTfd3Draw, 0, 0, 0, pppKeMdlTfd3Con, 0, 0 },
    { "pppKeMdlTfdUv3", 0, 0, pppKeMdlTfdUv3Draw, 0, 0, 0, pppKeMdlTfdUv3Con, 0, 0 },
    { "pppKeShpTail", pppKeShpTail, 0, pppKeShpTailDraw, 0, 0, 0, pppKeShpTailCon, 0, 0 },
    { "pppKeShpTailX", pppKeShpTailX, 0, pppKeShpTailXDraw, 0, 0, 0, pppKeShpTailXCon, 0, 0 },
    { "pppKeShpTail2", pppKeShpTail2, 0, pppKeShpTail2Draw, 0, 0, 0, pppKeShpTail2Con, 0, 0 },
    { "pppKeShpTail2X", pppKeShpTail2X, 0, pppKeShpTail2XDraw, 0, 0, 0, pppKeShpTail2XCon, 0, 0 },
    { "pppKeShpTail3", pppKeShpTail3, 0, pppKeShpTail3Draw, 0, 0, 0, pppKeShpTail3Con, pppKeShpTail3Con2, 0 },
    { "pppKeShpTail3X", pppKeShpTail3X, 0, pppKeShpTail3XDraw, 0, 0, 0, pppKeShpTail3XCon, pppKeShpTail3XCon2, 0 },
    { "pppKeShpTailPht", pppKeShpTailPht, 0, pppKeShpTailPhtDraw, 0, 0, 0, pppKeShpTailPhtCon, pppKeShpTailPhtCon2, 0 },
    { "pppKeShpTailLc", pppKeShpTailLc, 0, pppKeShpTailLcDraw, 0, 0, 0, pppKeShpTailLcCon, 0, 0 },
    { "pppKeShpDtt", pppKeShpDtt, 0, pppKeShpDttDraw, 0, 0, 0, pppKeShpDttCon, pppKeShpDttCon, 0 },
    { "pppRyjDrawShipoly", pppRyjDrawShipoly, 0, pppRyjDrawDrawShipoly, 0, 0, 0, pppRyjDrawShipolyCon, 0, pppRyjDrawShipolyDes },
    { "pppDrawHook", 0, 0, pppDrawHook, 0, 0, 0, 0, 0, 0 },
    { "pppSDMatrix", 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { "pppSCMatrix", 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { "pppWMatrix", 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { "pppWMatrixXYZ", 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { "pppWMatrixXZY", 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { "pppWMatrixYZX", 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { "pppWMatrixYXZ", 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { "pppWMatrixZXY", 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { "pppWMatrixZYX", 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { "pppPointAp", pppPointAp, 0, 0, 0, 0, 0, pppPointApCon, 0, 0 },
    { "pppPointRAp", pppPointRAp, 0, 0, 0, 0, 0, pppPointRApCon, 0, 0 },
    { "pppVertexAp", pppVertexAp, 0, 0, 0, 0, 0, pppVertexApCon, 0, 0 },
    { "pppSegmentAp", pppSegmentAp, 0, 0, 0, 0, 0, 0, 0, 0 },
    { "pppFaceAp", pppFaceAp, 0, 0, 0, 0, 0, 0, 0, 0 },
    { "pppVertexApLc", pppVertexApLc, 0, 0, 0, 0, 0, pppVertexApLcCon, pppVertexApLcCon, 0 },
    { "pppVertexApAt", pppVertexApAt, 0, 0, 0, 0, 0, pppVertexApAtCon, pppVertexApAtCon, 0 },
    { "pppKeBornRnd", pppKeBornRnd, 0, 0, 0, 0, 0, pppKeBornRndCon, 0, 0 },
    { "pppKeBornRnd2", pppKeBornRnd2, 0, 0, 0, 0, 0, pppKeBornRnd2Con, 0, 0 },
    { "pppKeBornRnd3", pppKeBornRnd3, 0, 0, 0, 0, 0, pppKeBornRnd3Con, 0, 0 },
    { "pppKeBornRnd4", pppKeBornRnd4, 0, 0, 0, 0, 0, pppKeBornRnd4Con, 0, 0 },
    { "pppKeBornRnd5", pppKeBornRnd5, 0, 0, 0, 0, 0, pppKeBornRnd5Con, 0, 0 },
    { "pppKeBornRnd6", pppKeBornRnd6, 0, 0, 0, 0, 0, pppKeBornRnd6Con, 0, 0 },
    { "pppKeBornPtCmpl", pppKeBornPtCmpl, 0, 0, 0, 0, 0, pppKeBornPtCmplCon, 0, 0 },
    { "pppKeHitBorn", pppKeHitBorn, 0, 0, 0, 0, 0, pppKeHitBornCon, 0, 0 },
    { "pppKeThHitBorn", pppKeThHitBorn, 0, 0, 0, 0, 0, pppKeThHitBornCon, 0, 0 },
    { "pppKeLnsLpSft", pppKeLnsLpSft, 0, 0, 0, 0, 0, pppKeLnsLpSftCon, pppKeLnsLpSftCon, 0 },
    { "pppKeLnsLp", pppKeLnsLp, 0, pppKeLnsLpDraw, 0, 0, 0, pppKeLnsLpCon, pppKeLnsLpCon2, 0 },
    { "pppKeLnsArnd", pppKeLnsArnd, 0, pppKeLnsArndDraw, 0, 0, 0, pppKeLnsArndCon, 0, 0 },
    { "pppKeLnsClm", pppKeLnsClm, 0, pppKeLnsClmDraw, 0, 0, 0, pppKeLnsClmCon, 0, 0 },
    { "pppKeLnsCrn", pppKeLnsCrn, 0, pppKeLnsCrnDraw, 0, 0, 0, pppKeLnsCrnCon, 0, 0 },
    { "pppKeLnsFls", pppKeLnsFls, 0, pppKeLnsFlsDraw, 0, 0, 0, pppKeLnsFlsCon, 0, 0 },
    { "pppKeAcmSolid", 0, 0, 0, 0, 0, pppKeAcmSolidEnd, 0, 0, 0 },
    { "pppKeHitChk", 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { "pppKeThLz", pppKeThLz, 0, 0, 0, 0, 0, pppKeThLzCon, 0, pppKeThLzDes },
    { "pppKeThCp", pppKeThCp, 0, 0, 0, 0, 0, pppKeThCpCon, 0, pppKeThCpDes },
    { "pppKeThCpSft", pppKeThCpSft, 0, 0, 0, 0, 0, 0, 0, 0 },
    { "pppKeAccSpdSv", pppKeAccSpdSv, 0, 0, 0, 0, 0, pppKeAccSpdSvCon, 0, 0 },
    { "pppRyjDrawShipolyBone", pppRyjDrawShipolyBone, 0, pppRyjDrawDrawShipolyBone, 0, 0, 0, pppRyjDrawShipolyBoneCon, 0, pppRyjDrawShipolyBoneDes },
    { "pppRyjMegaBirth", pppRyjMegaBirth, 0, pppRyjDrawMegaBirth, 0, 0, 0, pppRyjMegaBirthCon, 0, pppRyjMegaBirthDes },
    { "pppRyjMngFlag", pppRyjMngFlag, 0, 0, 0, 0, 0, 0, 0, 0 },
    { "pppRyjMegaBirthPrize", 0, 0, pppRyjDrawMegaBirthPrize, 0, 0, 0, pppRyjMegaBirthPrizeCon, 0, 0 },
    { "pppRyjMegaPlace", pppRyjMegaPlace, 0, pppRyjDrawMegaPlace, 0, 0, 0, pppRyjMegaPlaceCon, 0, pppRyjMegaPlaceDes },
    { "pppRyjMegaPlaceShape", pppRyjMegaPlaceShape, 0, 0, 0, 0, 0, pppRyjMegaPlaceShapeCon, 0, 0 },
    { "pppRyjMegaPlaceModel", pppRyjMegaPlaceModel, 0, 0, 0, 0, 0, pppRyjMegaPlaceModelCon, 0, 0 },
    { "pppRyjMegaPlaceLamp", pppRyjMegaPlaceLamp, 0, 0, 0, 0, 0, pppRyjMegaPlaceLampCon, 0, 0 },
    { "pppRyjMegaBirthModel", pppRyjMegaBirthModel, 0, pppRyjDrawMegaBirthModel, 0, 0, 0, pppRyjMegaBirthModelCon, 0, pppRyjMegaBirthModelDes },
    { "pppRyjDrawKekoto", pppRyjDrawKekoto, 0, pppRyjDrawDrawKekoto, 0, 0, 0, pppRyjDrawKekotoCon, 0, 0 },
    { "pppMoveLoop", pppMoveLoop, 0, 0, 0, 0, 0, pppMoveLoopCon, pppMoveLoopCon2, 0 },
    { "pppAngMoveLoop", pppAngMoveLoop, 0, 0, 0, 0, 0, pppAngMoveLoopCon, pppAngMoveLoopCon2, 0 },
    { "pppSclMoveLoop", pppSclMoveLoop, 0, 0, 0, 0, 0, pppSclMoveLoopCon, pppSclMoveLoopCon2, 0 },
    { "pppPointLoop", pppPointLoop, 0, 0, 0, 0, 0, pppPointLoopCon, pppPointLoopCon2, 0 },
    { "pppAngleLoop", pppAngleLoop, 0, 0, 0, 0, 0, pppAngleLoopCon, pppAngleLoopCon2, 0 },
    { "pppScaleLoop", pppScaleLoop, 0, 0, 0, 0, 0, pppScaleLoopCon, pppScaleLoopCon2, 0 },
    { "pppMatrixLoop", pppMatrixLoop, 0, 0, 0, 0, 0, 0, 0, 0 },
    { "pppDrawMatrixLoop", pppDrawMatrixLoop, 0, 0, 0, 0, 0, 0, 0, 0 },
    { "pppDrawMdlLoop", pppDrawMdlLoopCalc, 0, pppDrawMdlLoopDraw, 0, 0, 0, pppDrawMdlLoopConstruct, pppDrawMdlLoopConstruct2, pppDrawMdlLoopDestruct },
    { "pppDrawMdlLoopZ", pppDrawMdlLoopZCalc, 0, pppDrawMdlLoopZDraw, 0, 0, 0, pppDrawMdlLoopZConstruct, pppDrawMdlLoopZConstruct2, pppDrawMdlLoopZDestruct },
    { "pppRyjLight", pppRyjLight, 0, 0, 0, 0, 0, pppRyjLightCon, 0, pppRyjLightDes },
    { "pppKeLnsLpT", pppKeLnsLpT, 0, pppKeLnsLpTDraw, 0, 0, 0, pppKeLnsLpTCon, pppKeLnsLpTCon2, pppKeLnsLpTDes },
    { "pppKeLnsArndT", pppKeLnsArndT, 0, pppKeLnsArndTDraw, 0, 0, 0, pppKeLnsArndTCon, 0, pppKeLnsArndTDes },
    { "pppKeLnsClmT", pppKeLnsClmT, 0, pppKeLnsClmTDraw, 0, 0, 0, pppKeLnsClmTCon, 0, pppKeLnsClmTDes },
    { "pppKeLnsCrnT", pppKeLnsCrnT, 0, pppKeLnsCrnTDraw, 0, 0, 0, pppKeLnsCrnTCon, 0, pppKeLnsCrnTDes },
    { "pppKeLnsFlsT", pppKeLnsFlsT, 0, pppKeLnsFlsTDraw, 0, 0, 0, pppKeLnsFlsTCon, 0, pppKeLnsFlsTDes },
    { "pppRyjDrawMatrixWorldDtt", pppRyjDrawDrawMatrixWorldDtt, 0, 0, 0, 0, 0, pppRyjDrawMatrixWorldDttCon, 0, 0 },
    { "pppRyjDrawMatrixWorldDttFr", pppRyjDrawDrawMatrixWorldDttFr, 0, 0, 0, 0, 0, pppRyjDrawMatrixWorldDttFrCon, 0, 0 },
    { "pppRyjMegaBirthFilter", pppRyjMegaBirthFilter, 0, pppRyjDrawMegaBirthFilter, 0, pppRyjMegaBirthFilterSta, 0, pppRyjMegaBirthFilterCon, 0, pppRyjMegaBirthFilterDes },
    { "pppRyjMegaBirthModelFilter", pppRyjMegaBirthModelFilter, 0, pppRyjDrawMegaBirthModelFilter, 0, pppRyjMegaBirthModelFilterSta, 0, pppRyjMegaBirthModelFilterCon, 0, pppRyjMegaBirthModelFilterDes },
    { "pppMatrixLoopXYZ", pppMatrixLoopXYZ, 0, 0, 0, 0, 0, 0, 0, 0 },
    { "pppMatrixLoopXZY", pppMatrixLoopXZY, 0, 0, 0, 0, 0, 0, 0, 0 },
    { "pppMatrixLoopYXZ", pppMatrixLoopYXZ, 0, 0, 0, 0, 0, 0, 0, 0 },
    { "pppMatrixLoopYZX", pppMatrixLoopYZX, 0, 0, 0, 0, 0, 0, 0, 0 },
    { "pppMatrixLoopZXY", pppMatrixLoopZXY, 0, 0, 0, 0, 0, 0, 0, 0 },
    { "pppMatrixLoopZYX", pppMatrixLoopZYX, 0, 0, 0, 0, 0, 0, 0, 0 },
    { "pppVertexApLcLoop", pppVertexApLc, 0, 0, 0, 0, 0, pppVertexApLcCon, 0, 0 },
    { "pppSnoScaleAll", pppSnoScaleAll, 0, 0, 0, 0, 0, pppSnoScaleAllCon, pppSnoScaleAllCon, 0 },
    { "pppSnoMdlDttNorm", 0, 0, pppSnoMdlDttNormDraw, 0, 0, 0, pppSnoMdlDttNormCon, pppSnoMdlDttNormCon2, 0 },
    { "pppRyjMegaBirthUserCtrl", 0, 0, pppRyjDrawMegaBirthUserCtrl, 0, 0, 0, pppRyjMegaBirthUserCtrlCon, 0, 0 },
    { "pppRyjMegaBirthUserCtrl2", 0, 0, pppRyjDrawMegaBirthUserCtrl2, 0, 0, 0, pppRyjMegaBirthUserCtrl2Con, 0, 0 },
    { "pppEiDrawShipoly", pppEiDrawShipoly, 0, pppEiDrawDrawShipoly, 0, 0, 0, pppEiDrawShipolyCon, pppEiDrawShipolyCon2, pppEiDrawShipolyDes },
    { "pppRyjMegaBirthUserCtrl3", 0, 0, pppRyjDrawMegaBirthUserCtrl3, 0, 0, 0, pppRyjMegaBirthUserCtrl3Con, 0, 0 },
    { 0, (void *)-1, (void *)-1, (void *)-1, (void *)-1, (void *)-1, (void *)-1, (void *)-1, (void *)-1, (void *)-1 },
};
// SOURCE DATA: .data .rodata
