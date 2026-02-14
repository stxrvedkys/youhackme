#include "playerupdate.h"

/* we execute a lua script, through our captured MoonSharp script */
void executeScript(const std::string& code) {
	if (!lua::state || !moonsharp::DoString) return;

	try {
		moonsharp::DoString(lua::state, UnityResolve::UnityType::String::New(code), lua::gc, lua::cf, lua::mi);
	}
	catch (...) {
		/* prevent error from killing our entire executor */
		console::log("script error\n");
	}
}

/* this is a function that runs every frame, on the game thread */
void detourPlayerUpdate(Polytoria_Datamodel_Player* __this, const MethodInfo* method) {
	{
		std::lock_guard<std::mutex> lock(globals::queue_mtx);
		while (!globals::script_queue.empty()) {
			/* we execute scripts safely here */
			executeScript(globals::script_queue.front().c_str());
			globals::script_queue.pop();
		}
	}

	polytoria::PlayerUpdate(__this, method);
}