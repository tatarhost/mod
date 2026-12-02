#include <Geode/Geode.hpp>
#include <Geode/modify/EditorUI.hpp>
#include <array>

using namespace geode::prelude;

namespace {
struct Palette {
    char const* name;
    ccColor3B first;
    ccColor3B second;
};

constexpr std::array<Palette, 25> kPalettes{{
    {"MONO", {235,235,235}, {105,105,105}},
    {"GRAPHITE", {190,198,205}, {65,73,82}},
    {"PAPER", {244,232,205}, {130,111,82}},
    {"ICE", {150,225,255}, {45,115,175}},
    {"OCEAN", {35,145,190}, {15,65,115}},
    {"MINT", {135,235,195}, {45,135,105}},
    {"FOREST", {70,155,105}, {25,75,55}},
    {"LIME", {205,245,90}, {105,145,35}},
    {"SUNSET", {255,155,105}, {185,65,75}},
    {"EMBER", {245,105,65}, {120,35,35}},
    {"ROSE", {255,170,195}, {165,70,115}},
    {"VIOLET", {185,145,255}, {90,55,155}},
    {"ULTRAVIOLET", {115,95,220}, {45,35,105}},
    {"CYBER", {60,235,220}, {35,105,175}},
    {"NEON", {180,255,75}, {60,175,145}},
    {"GOLD", {255,210,105}, {155,105,35}},
    {"BRONZE", {205,145,90}, {100,65,40}},
    {"LAVENDER", {210,190,255}, {125,105,175}},
    {"CANDY", {255,145,220}, {115,180,255}},
    {"COTTON", {255,220,225}, {175,220,245}},
    {"TOXIC", {175,235,65}, {65,115,35}},
    {"SAND", {230,195,135}, {145,110,70}},
    {"STORM", {125,155,190}, {55,75,110}},
    {"AURORA", {105,235,210}, {145,125,245}},
    {"VOID", {145,125,190}, {45,40,65}}
}};
int g_style = 0;
}

class $modify(AutoDecorEditorUI, EditorUI) {
    bool init(LevelEditorLayer* layer) {
        if (!EditorUI::init(layer)) return false;

        auto menu = CCMenu::create();
        menu->setID("autodecor-entry-menu");
        menu->setPosition({0.f, 0.f});

        auto label = CCLabelBMFont::create("AD", "bigFont.fnt");
        label->setScale(0.55f);
        auto button = CCMenuItemSpriteExtra::create(
            label, this, menu_selector(AutoDecorEditorUI::onAutoDecor)
        );
        button->setID("autodecor-open-button");
        auto size = CCDirector::sharedDirector()->getWinSize();
        button->setPosition({size.width - 34.f, size.height - 105.f});
        menu->addChild(button);
        this->addChild(menu, 999);
        return true;
    }

    void onAutoDecor(CCObject*) {
        auto selected = this->getSelectedObjects();
        if (!selected || selected->count() == 0) {
            FLAlertLayer::create(
                "AutoDecor",
                "Select one or more objects in the editor, then tap AD again.",
                "OK"
            )->show();
            return;
        }

        auto const& palette = kPalettes[g_style];
        int changed = 0;
        for (unsigned int i = 0; i < selected->count(); ++i) {
            auto object = static_cast<GameObject*>(selected->objectAtIndex(i));
            if (!object) continue;
            object->setColor((i % 2 == 0) ? palette.first : palette.second);
            ++changed;
        }

        FLAlertLayer::create(
            "AutoDecor",
            fmt::format("Style {} applied to {} selected objects.", palette.name, changed),
            "OK"
        )->show();

        g_style = (g_style + 1) % static_cast<int>(kPalettes.size());
    }
};

$on_mod(Loaded) {
    log::info("AutoDecor v0.1.0 loaded for Geometry Dash 2.2091.");
}
