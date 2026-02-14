#include "dostring.h"

/* we grab the script the first time DoString is called */
MoonSharp_Interpreter_DynValue* detourDoString(MoonSharp_Interpreter_Script* script, UnityResolve::UnityType::String* code, MoonSharp_Interpreter_Table* globalContext, UnityResolve::UnityType::String* codeFriendlyName, const MethodInfo* method) {
	static bool found = false;

	if (!found && script) {
		lua::state = script;
		lua::gc = globalContext;
		lua::cf = codeFriendlyName;
		lua::mi = method;

		found = true;
		SetConsoleTitleA("youhackme | Ready");
	}

	return moonsharp::DoString(script, code, globalContext, codeFriendlyName, method);
}