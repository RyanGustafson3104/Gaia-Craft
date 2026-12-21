#include <iostream>
#include <raylib.h>

#include <imgui.h>
#include <rlImGui.h>

#include <gameMain.h>

int main()
{
#if PRODUCTION_BUILD == 1
	SetTraceLogLevel(LOG_NONE);
#endif

	SetConfigFlags(FLAG_WINDOW_RESIZABLE);
	InitWindow(800, 450, "window name");
	SetExitKey(KEY_NULL); // Disable Esc from closing window
	SetTargetFPS(240); 

	#pragma region imgui
		rlImGuiSetup(true);

		ImGuiIO& io = ImGui::GetIO();
		////io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;	// Enable Keyboard Controls
		////io.ConfigFLags |= ImGuiConfigFlags_NavEnableGamepad;	// Enable gamepad Controls
		io.ConfigFlags |= ImGuiConfigFlags_DockingEnable;	// Enable Docking
		io.FontGlobalScale = 2;

		// Initialize with dark theme
		ImGui::StyleColorsDark();

		// Reference to modify
		ImGuiStyle& style = ImGui::GetStyle();

		// Customize specific elements
		style.WindowRounding = 12.0f;
		style.FrameRounding = 3.0f;
		style.GrabRounding = 4.0f;
		style.Colors[ImGuiCol_Text] = ImVec4(0.9f, 0.9f, 0.9f, 1.0f);
		style.Colors[ImGuiCol_HeaderHovered] = ImVec4(0.3f, 0.5f, 0.8f, 1.0f);


	
	#pragma endregion

	if (!initGame()) {
		return 0;
	}

	while (!WindowShouldClose())
	{
		BeginDrawing();
		ClearBackground(BLACK);

		#pragma region imgui
			rlImGuiBegin();

			ImGui::PushStyleColor(ImGuiCol_WindowBg, {});
			ImGui::PushStyleColor(ImGuiCol_DockingEmptyBg, {});
			ImGui::DockSpaceOverViewport(ImGui::GetMainViewport());
			ImGui::PopStyleColor(2);
		#pragma endregion

		if (!updateGame()) {
			CloseWindow();
		}

		#pragma region imgui
			rlImGuiEnd();
		#pragma endregion

		EndDrawing();
	}
	CloseWindow();

	closeGame();

	#pragma region imgui
		rlImGuiShutdown();
	#pragma endregion
	

	return 0;
}