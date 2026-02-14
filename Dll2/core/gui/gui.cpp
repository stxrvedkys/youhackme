#include "gui.h"

static std::string script;

void drawGUI() {
	ImGui::SetNextWindowSize(ImVec2(500.0f, 300.0f), ImGuiCond_Once);
	if (ImGui::Begin("youhackme v1.0.0", NULL, ImGuiWindowFlags_NoResize)) {
		if (ImGui::BeginTabBar("Tabs")) {
			if (ImGui::BeginTabItem("executor")) {
				ImGui::TableNextColumn();

				ImVec2 avail = ImGui::GetContentRegionAvail();
				ImGui::InputTextMultiline("##script", &script, ImVec2(avail.x - 2.0f, 180.0f), ImGuiInputTextFlags_AllowTabInput);
				ImGui::Spacing();

				/* lua can only run on the game thread, so we queue it for PlayerUpdate */
				if (ImGui::Button("execute", ImVec2(100, 0))) {
					{
						std::lock_guard<std::mutex> lock(globals::queue_mtx);
						globals::script_queue.push(script);
					}
				}

				ImGui::SameLine();

				if (ImGui::Button("clear", ImVec2(100, 0))) {
					script = "";
				}

				ImGui::EndTabItem();
			}

			if (ImGui::BeginTabItem("mods")) {
				ImGui::TableNextColumn();
				ImGui::EndTabItem();
			}
			ImGui::EndTabBar();
		}
		ImGui::End();
	}
}