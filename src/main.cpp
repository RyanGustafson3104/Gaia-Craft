#include <iostream>
#include <raylib.h>

#include <imgui.h>
#include <rlImGui.h>

int main()
{

	SetConfigFlags(FLAG_WINDOW_RESIZABLE);
	InitWindow(800, 450, "window name");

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

	while (!WindowShouldClose())
	{
		BeginDrawing();
		ClearBackground(RAYWHITE);

		#pragma region imgui
			rlImGuiBegin();

			ImGui::PushStyleColor(ImGuiCol_WindowBg, {});
			ImGui::PushStyleColor(ImGuiCol_DockingEmptyBg, {});
			ImGui::DockSpaceOverViewport(ImGui::GetMainViewport());
			ImGui::PopStyleColor(2);
		#pragma endregion

		Color c;
		c.r = 255;
		c.g = 0;
		c.b = 200;
		c.a = 255;

		DrawRectangle(50, 50, 100, 100, { 255, 0, 0, 127 });
		DrawRectangle(75, 75, 100, 100, { 0, 255, 0, 127 });

		DrawText("Congrats! You created your first window!", 190, 200, 20, c);


		ImGui::Begin("test");

		ImGui::Text("hello");
		ImGui::Button("button");

		ImGui::End();

		ImGui::Begin("second window");

		ImGui::Text("hello");
		ImGui::Separator();
		ImGui::NewLine();
		static float a = 0;
		ImGui::SliderFloat("slider", &a, 0, 1);
		ImGui::End();

		#pragma region imgui
			rlImGuiEnd();
		#pragma endregion

		EndDrawing();
	}
	#pragma region imgui
		rlImGuiShutdown();
	#pragma endregion
	CloseWindow();

	return 0;
}