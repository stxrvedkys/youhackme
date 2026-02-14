#pragma once
#include <UnityResolve.hpp>

struct MoonSharp_Interpreter_Script;
struct MoonSharp_Interpreter_Table;
struct MoonSharp_Interpreter_DynValue;
struct MethodInfo;

typedef MoonSharp_Interpreter_DynValue* (*DoString_t)(MoonSharp_Interpreter_Script*, UnityResolve::UnityType::String*, MoonSharp_Interpreter_Table*, UnityResolve::UnityType::String*, const MethodInfo*);

struct Polytoria_Datamodel_Player;
typedef void (*PlayerUpdate_t)(Polytoria_Datamodel_Player*, const MethodInfo*);

namespace moonsharp {
    inline DoString_t DoString;
}

namespace polytoria {
    inline PlayerUpdate_t PlayerUpdate;
}

namespace lua {
    inline MoonSharp_Interpreter_Script* state;
    inline MoonSharp_Interpreter_Table* gc;
    inline UnityResolve::UnityType::String* cf;
    inline const MethodInfo* mi;
}