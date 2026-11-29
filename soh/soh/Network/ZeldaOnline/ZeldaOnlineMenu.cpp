#include "ZeldaOnlineClient.hpp"
#include "ZeldaOnlineRoomWindow.hpp"
#include "soh/SohGui/SohGui.hpp"
#include "soh/SohGui/SohMenu.h"
#include "soh/util.h"

namespace SohGui {
extern std::shared_ptr<SohMenu> mSohMenu;
extern std::shared_ptr<ZeldaOnline::ZeldaOnlineRoomWindow> mZeldaOnlineRoomWindow;
} // namespace SohGui

static void ShowZeldaOnlineWindow() {
    if (SohGui::mZeldaOnlineRoomWindow == nullptr)
        return;

    SohGui::mZeldaOnlineRoomWindow->Show();
    SohGui::mZeldaOnlineRoomWindow->CenterAndExpand();
}

void ZeldaOnlineMainMenu(WidgetInfo& info) {
    bool isEnabled = CVarGetInteger("gZeldaOnline.Enabled", 1) != 0;

    ImGui::SeparatorText("Zelda Online");

    const char* buttonLabel = isEnabled ? "Disable" : "Enable";
    UIWidgets::PushStyleButton(isEnabled ? UIWidgets::ColorValues.at(UIWidgets::Colors::Red)
                                         : UIWidgets::ColorValues.at(UIWidgets::Colors::Green));

    if (ImGui::Button(buttonLabel, ImVec2(-1.0f, 0.0f))) {
        if (isEnabled) {
            CVarSetInteger("gZeldaOnline.Enabled", 0);

            if (SohGui::mZeldaOnlineRoomWindow != nullptr)
                SohGui::mZeldaOnlineRoomWindow->Hide();

            if (ZeldaOnline::ZeldaOnlineClient::Instance != nullptr)
                ZeldaOnline::ZeldaOnlineClient::Instance->Disable();
        } else {
            CVarSetInteger("gZeldaOnline.Enabled", 1);
            ShowZeldaOnlineWindow();
            if (ZeldaOnline::ZeldaOnlineClient::Instance != nullptr)
                ZeldaOnline::ZeldaOnlineClient::Instance->Enable();
        }

        Ship::Context::GetRawInstance()->GetWindow()->GetGui()->SaveConsoleVariablesNextFrame();
    }

    UIWidgets::PopStyleButton();

    if (!isEnabled)
        return;

    ImGui::Spacing();

    UIWidgets::PushStyleButton(UIWidgets::ColorValues.at(UIWidgets::Colors::Blue));

    if (ImGui::Button("Open Window", ImVec2(-1.0f, 0.0f)))
        ShowZeldaOnlineWindow();

    UIWidgets::PopStyleButton();
}

void RegisterZeldaOnlineMenu() {
    WidgetPath path = { "Network", "Zelda Online", SECTION_COLUMN_1 };
    SohGui::mSohMenu->AddWidget(path, "ZeldaOnlineMainMenu", WIDGET_CUSTOM)
        .CustomFunction(ZeldaOnlineMainMenu)
        .HideInSearch(true);

    // Client-side visibility options. They only change what you see on your own screen.
    auto hideWhileDisabled = [](WidgetInfo& info) {
        info.isHidden = CVarGetInteger("gZeldaOnline.Enabled", 1) == 0;
    };

    SohGui::mSohMenu->AddWidget(path, "Multiplayer", WIDGET_SEPARATOR_TEXT).PreFunc(hideWhileDisabled);
    SohGui::mSohMenu->AddWidget(path, "Hide Other Players' Name Tags", WIDGET_CVAR_CHECKBOX)
        .CVar("gZeldaOnline.HideNameTags")
        .PreFunc(hideWhileDisabled)
        .Options(UIWidgets::CheckboxOptions().Tooltip(
            "Hides the name shown above other players. Chat messages still appear."));
    SohGui::mSohMenu->AddWidget(path, "Hide Other Players During Dialogue", WIDGET_CVAR_CHECKBOX)
        .CVar("gZeldaOnline.HideOthersInDialogue")
        .PreFunc(hideWhileDisabled)
        .Options(UIWidgets::CheckboxOptions().Tooltip(
            "Other players disappear from your screen while you are talking to someone or reading a sign."));
    SohGui::mSohMenu->AddWidget(path, "Hide Other Players During Cutscenes", WIDGET_CVAR_CHECKBOX)
        .CVar("gZeldaOnline.HideOthersInCutscenes")
        .PreFunc(hideWhileDisabled)
        .Options(UIWidgets::CheckboxOptions().Tooltip(
            "Other players disappear from your screen during cutscenes, including boss intros."));
}

static RegisterMenuInitFunc menuInitFunc(RegisterZeldaOnlineMenu);