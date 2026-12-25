#include "const.h"
#include "enginecallback.h"
#include "extdll.h"
#include "explode.h"
#include "util.h"
#include "cbase.h"



// #2 https://www.youtube.com/watch?v=ECp6o6ex0Ok&list=PLZmAT317GNn19tjUoC9dlT8nv4f8GHcjy&index=4
class CTriggerPrint : public CBaseEntity
{
public:
    void Spawn() override;

    void Use(CBaseEntity* pActivator, CBaseEntity* pCaller, USE_TYPE useType, float value) override;
};

LINK_ENTITY_TO_CLASS(trigger_print, CTriggerPrint);

void CTriggerPrint::Spawn()
{

}

void CTriggerPrint::Use(CBaseEntity* pActivator, CBaseEntity* pCaller, USE_TYPE useType, float value)
{
    // ALERT(at_console, "Hello, World!\n");
    ALERT(at_console, "%s\n", STRING(pev->message));
}



// #2.1 https://www.youtube.com/watch?v=QvhBknyrFwE&list=PLZmAT317GNn19tjUoC9dlT8nv4f8GHcjy&index=5
class CTriggerSetHealth : public CBaseEntity
{
public:
    void Use(CBaseEntity* pActivator, CBaseEntity* pCaller, USE_TYPE useType, float value) override;
};

LINK_ENTITY_TO_CLASS(trigger_sethealth, CTriggerSetHealth);

void CTriggerSetHealth::Use(CBaseEntity* pActivator, CBaseEntity* pCaller, USE_TYPE useType, float value)
{
    if (pActivator->IsPlayer())
    {
        pActivator->pev->health = pev->health - 1;
    }
}


class CEnvSparkCustom : public CBaseEntity
{
public:
    void Think() override;
    void Use(CBaseEntity* pActivator, CBaseEntity* pCaller, USE_TYPE useType, float value) override;

private:
    bool canSpark = false;
};

LINK_ENTITY_TO_CLASS(env_spark_custom, CEnvSparkCustom);

void CEnvSparkCustom::Think()
{
    if (canSpark)
    {
        UTIL_Sparks(pev->origin);
    }

    pev->nextthink = gpGlobals->time + pev->speed;
}

void CEnvSparkCustom::Use(CBaseEntity* pActivator, CBaseEntity* pCaller, USE_TYPE useType, float value)
{
    canSpark = !canSpark;

    pev->nextthink = gpGlobals->time;
}


class CFuncTrampoline : public CBaseEntity
{
public:
    void Spawn() override;
    void Touch(CBaseEntity* pOther) override;

private:
    bool canSpark = false;
};

LINK_ENTITY_TO_CLASS(func_trampoline, CFuncTrampoline);

void CFuncTrampoline::Spawn()
{
    pev->movetype = MOVETYPE_NONE;
    pev->solid = SOLID_TRIGGER;
    SET_MODEL(edict(), STRING(pev->model));
}

void CFuncTrampoline::Touch(CBaseEntity* pOther)
{
    pOther->pev->velocity.z += 400.0f;

    Vector position = pOther->pev->origin + (pOther->pev->maxs + pOther->pev->mins) * 0.5f;
    ExplosionCreate(position, pev->angles, edict(), 50, TRUE);
}



// #2.1.1 https://www.youtube.com/watch?v=IW_ejl_q1Z4&list=PLZmAT317GNn19tjUoC9dlT8nv4f8GHcjy&index=5
class CFuncRepairable : public CBaseEntity
{
public:
    void Spawn() override;
    void Think() override;
    void Use(CBaseEntity* pActivator, CBaseEntity* pCaller, USE_TYPE useType, float value) override;
    int TakeDamage(entvars_t *pevInflictor, entvars_t *pevAttacker, float flDamage, int bitsDamageType) override;

    int ObjectCaps() override
    {
        return FCAP_IMPULSE_USE;
    }
};

LINK_ENTITY_TO_CLASS(func_reparable, CFuncRepairable);

void CFuncRepairable::Spawn()
{
    pev->takedamage = TRUE;
    pev->health = 100;

    pev->solid = SOLID_BSP;
    pev->movetype = MOVETYPE_PUSHSTEP;
    SET_MODEL(edict(), STRING(pev->model));

    pev->nextthink = gpGlobals->time + 1.5f;
}

void CFuncRepairable::Use(CBaseEntity* pActivator, CBaseEntity* pCaller, USE_TYPE useType, float value)
{
    pev->health += 5;
    if (pev->health > 100)
        pev->health = 100;
}

int CFuncRepairable::TakeDamage(entvars_t *pevInflictor, entvars_t *pevAttacker, float flDamage, int bitsDamageType)
{
    if (bitsDamageType & DMG_CLUB)
    {
        pev->health += flDamage;
        if (pev->health > 100)
            pev->health = 100;

        return FALSE;
    }

    pev->health -= flDamage;
    if (pev->health < 0)
        pev->health = 0;

    return TRUE;
}

void CFuncRepairable::Think()
{
    if (pev->health < 90)
        UTIL_Sparks(pev->origin);

    pev->nextthink = gpGlobals->time + (pev->health / 100.0f) + 0.05f;
}



// #2.1.2 https://www.youtube.com/watch?v=R4NRwL_EFqA&list=PLZmAT317GNn19tjUoC9dlT8nv4f8GHcjy&index=6
class CFuncFader1: public CBaseEntity
{
public:
    void Spawn() override;
    void Think() override;

private:
    int iterator = 1;
};

LINK_ENTITY_TO_CLASS(func_fader1_reparable, CFuncRepairable);

void CFuncFader1::Spawn()
{
    SET_MODEL(edict(), STRING(pev->model));
    pev->solid = SOLID_BSP;
    pev->movetype = MOVETYPE_PUSHSTEP;

    pev->renderamt = 128; // transparancy
    pev->nextthink = 1.5f;
}

void CFuncFader1::Think()
{
    pev->renderamt += iterator;

    if (pev->renderamt >= 255)
    {
        pev->renderamt = 255;
        iterator = -1;
    }
    if (pev->renderamt <= 0)
    {
        pev->renderamt = 0;
        iterator = 1;
    }

    pev->nextthink = gpGlobals->time + 0.1f;
}


class CFuncFader2: public CBaseEntity
{
public:
    void Spawn() override;

    void FadeOutThink();
    void FadeInThink();
};

LINK_ENTITY_TO_CLASS(func_fader2_reparable, CFuncRepairable);

void CFuncFader2::Spawn()
{
    SET_MODEL(edict(), STRING(pev->model));
    pev->solid = SOLID_BSP;
    pev->movetype = MOVETYPE_PUSHSTEP;

    pev->renderamt = 128; // transparancy
    pev->nextthink = 1.5f;

    SetThink(&CFuncFader2::FadeInThink);
}

void CFuncFader2::FadeOutThink()
{
    pev->renderamt -= 1.0f;
    if (pev->renderamt <= 0)
    {
        pev->renderamt = 0;
        SetThink(&CFuncFader2::FadeInThink);
    }

    pev->nextthink = gpGlobals->time + 0.1f;
}

void CFuncFader2::FadeInThink()
{
    pev->renderamt += 1.0f;
    if (pev->renderamt >= 255)
    {
        pev->renderamt = 255;
        SetThink(&CFuncFader2::FadeOutThink);
    }

    pev->nextthink = gpGlobals->time + 0.1f;
}



// #2.2 https://www.youtube.com/watch?v=pwrB3jHcClQ&list=PLZmAT317GNn19tjUoC9dlT8nv4f8GHcjy&index=7
// #2.3 https://www.youtube.com/watch?v=-R-XsHoWa04&list=PLZmAT317GNn19tjUoC9dlT8nv4f8GHcjy&index=8
// #2.4 https://www.youtube.com/watch?v=yC5ZIlJWqGs&list=PLZmAT317GNn19tjUoC9dlT8nv4f8GHcjy&index=9
// #2.5 https://www.youtube.com/watch?v=vCcWtpswo0A&list=PLZmAT317GNn19tjUoC9dlT8nv4f8GHcjy&index=10
// #3 https://www.youtube.com/watch?v=FODkM_WU3NU&list=PLZmAT317GNn19tjUoC9dlT8nv4f8GHcjy&index=11

class CFuncExplode : public CBaseEntity
{
public:
    void Spawn() override;
    void Touch(CBaseEntity* pOther) override;
};

LINK_ENTITY_TO_CLASS(trigger_explode, CFuncExplode);

void CFuncExplode::Spawn()
{
    pev->movetype = MOVETYPE_NONE;
    pev->solid = SOLID_TRIGGER;
    SET_MODEL(edict(), STRING(pev->model));
}

void CFuncExplode::Touch(CBaseEntity* pOther)
{
    Vector position = pOther->pev->origin + (pOther->pev->maxs + pOther->pev->mins) * 0.5f;
    ExplosionCreate(position, pev->angles, edict(), 100, FALSE);
}
