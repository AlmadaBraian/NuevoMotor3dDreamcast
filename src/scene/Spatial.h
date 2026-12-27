#pragma once
#include "Scene.h"
namespace en {
struct SupportRef { Uuid project,scene,surface; };
struct LevelRef { Uuid project,scene,level; };
struct HoleRef { SupportRef owner; Uuid hole; };
struct ExclusionRef { SupportRef owner; Uuid exclusion; };
const Floor& resolve(const Scene&,const Uuid&,const LevelRef&);
const Cut& resolve(const Scene&,const Uuid&,const HoleRef&);
const Cut& resolve(const Scene&,const Uuid&,const ExclusionRef&);
bool equivalent(Point,Point);
const Support& resolve(const Scene&,const Uuid&,const SupportRef&);
void validate(const Scene&);
void validateShape(const Support&,bool world);
void validateLegacyShape(const Support&,bool world);
// Tactical preparation only. Preserve the original editing checks.
void validateGridShape(const Support&,bool world);
Point mapped(const Matrix&,Point);
Support evaluated(const Scene&,Support);
Support attached(const Scene&,const Support&,Uuid);
}
