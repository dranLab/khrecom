
#ifndef GAME_ENTITYFACTORY_H
#define GAME_ENTITYFACTORY_H

#include "khtypes.h"
#include "System/Task.h"
#include "System/Vector.h"

class CEntity;
struct BULLET_PARAM;
struct OBJ_INFO;
struct PRIZE_PARAM;

class CEntityFactory : public CTask {
private:
    static CEntityFactory* m_pInstance;
public:
    CEntityFactory();
    virtual ~CEntityFactory();
    virtual void main();
    CEntity* createBullet(const BULLET_PARAM& inParam, CTask* inParent);
    static CEntityFactory* getInstance();
    CEntity* createPrize(const PRIZE_PARAM& inParam, CTask* inParent);
    CEntity* createMapEnemy(const OBJ_INFO& inInfo, CTask* inParent, void* inExtraInfo);
    CEntity* createEntity(INT inKind, INT inID, CTask* inParent, void* inExtraInfo);
    CEntity* createEntity(const OBJ_INFO& inInfo, CTask* inParent, void* inExtraInfo);
    CEntity* createEntity(INT inGroupID, INT inRsrcID, const FVECTOR& inPos, FLOAT inDir, CTask* inParent, void* inExtraInfo);
    CEntity* createEntity(INT inGroupID, INT inRsrcID, const FVECTOR& inPos, const FVECTOR& inRot, CTask* inParent, void* inExtraInfo);
    CEntity* createEnemy(INT inRsrcID, CTask* inParent, void* inExtraInfo);
    CEntity* createGimmick(INT inRsrcID, CTask* inParent, void* inExtraInfo);
};

void LoadMapEnemy();
void LoadBattleEnemy();

#endif /* GAME_ENTITYFACTORY_H */
