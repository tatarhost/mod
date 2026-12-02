#include <Geode/Geode.hpp>
#include <Geode/modify/EditorUI.hpp>
#include <array>
#include <algorithm>
#include <limits>

using namespace geode::prelude;

namespace {
struct DecorStyle {
    char const* name;
    ccColor3B primary;
    ccColor3B secondary;
    ccColor3B accent;
    int pattern;
};

constexpr std::array<DecorStyle, 25> kStyles{{
    {"MINIMAL", {235,235,235}, {105,105,105}, {245,245,245}, 0},
    {"GRAPHITE", {190,198,205}, {65,73,82}, {235,240,245}, 1},
    {"PAPER", {244,232,205}, {130,111,82}, {255,248,225}, 2},
    {"ICE", {150,225,255}, {45,115,175}, {220,250,255}, 3},
    {"OCEAN", {35,145,190}, {15,65,115}, {100,220,235}, 4},
    {"MINT", {135,235,195}, {45,135,105}, {210,255,225}, 5},
    {"FOREST", {70,155,105}, {25,75,55}, {165,220,150}, 6},
    {"LIME", {205,245,90}, {105,145,35}, {245,255,165}, 7},
    {"SUNSET", {255,155,105}, {185,65,75}, {255,220,155}, 8},
    {"EMBER", {245,105,65}, {120,35,35}, {255,195,105}, 9},
    {"ROSE", {255,170,195}, {165,70,115}, {255,225,235}, 10},
    {"VIOLET", {185,145,255}, {90,55,155}, {225,205,255}, 11},
    {"ULTRAVIOLET", {115,95,220}, {45,35,105}, {185,165,255}, 12},
    {"CYBER", {60,235,220}, {35,105,175}, {195,255,245}, 13},
    {"NEON", {180,255,75}, {60,175,145}, {245,255,160}, 14},
    {"GOLD", {255,210,105}, {155,105,35}, {255,245,185}, 15},
    {"BRONZE", {205,145,90}, {100,65,40}, {235,195,135}, 16},
    {"LAVENDER", {210,190,255}, {125,105,175}, {245,230,255}, 17},
    {"CANDY", {255,145,220}, {115,180,255}, {255,225,245}, 18},
    {"COTTON", {255,220,225}, {175,220,245}, {255,250,250}, 19},
    {"TOXIC", {175,235,65}, {65,115,35}, {225,255,125}, 20},
    {"SAND", {230,195,135}, {145,110,70}, {255,235,185}, 21},
    {"STORM", {125,155,190}, {55,75,110}, {205,225,245}, 22},
    {"AURORA", {105,235,210}, {145,125,245}, {225,255,245}, 23},
    {"VOID", {145,125,190}, {45,40,65}, {210,195,245}, 24}
}};

int g_style = 0;
int g_density = 1;
bool g_wholeLevel = true;

CCMenuItemSpriteExtra* makeButton(char const* text, CCObject* target, SEL_MenuHandler selector, float scale = 0.42f) {
    auto label = CCLabelBMFont::create(text, "bigFont.fnt");
    label->setScale(scale);
    return CCMenuItemSpriteExtra::create(label, target, selector);
}
}

class $modify(AutoDecorEditorUI, EditorUI) {
    CCLayerColor* m_autoDecorPanel = nullptr;
    CCLabelBMFont* m_autoDecorStyleLabel = nullptr;
    CCLabelBMFont* m_autoDecorTargetLabel = nullptr;
    CCLabelBMFont* m_autoDecorDensityLabel = nullptr;

    bool init(LevelEditorLayer* layer) {
        if (!EditorUI::init(layer)) return false;

        auto entryMenu = CCMenu::create();
        entryMenu->setID("autodecor-entry-menu");
        entryMenu->setPosition({0.f, 0.f});

        auto entry = makeButton("AD", this, menu_selector(AutoDecorEditorUI::onTogglePanel), 0.55f);
        entry->setID("autodecor-open-button");
        auto win = CCDirector::sharedDirector()->getWinSize();
        entry->setPosition({win.width - 34.f, win.height - 105.f});
        entryMenu->addChild(entry);
        this->addChild(entryMenu, 999);

        buildPanel();
        return true;
    }

    void buildPanel() {
        auto win = CCDirector::sharedDirector()->getWinSize();
        m_autoDecorPanel = CCLayerColor::create({17, 19, 23, 238}, 230.f, 190.f);
        m_autoDecorPanel->setID("autodecor-panel");
        m_autoDecorPanel->setPosition({win.width - 246.f, win.height - 310.f});
        m_autoDecorPanel->setVisible(false);
        this->addChild(m_autoDecorPanel, 1000);

        auto menu = CCMenu::create();
        menu->setPosition({0.f, 0.f});
        m_autoDecorPanel->addChild(menu);

        auto title = CCLabelBMFont::create("AUTO DECOR", "bigFont.fnt");
        title->setScale(0.48f);
        title->setPosition({115.f, 168.f});
        m_autoDecorPanel->addChild(title);

        m_autoDecorStyleLabel = CCLabelBMFont::create("", "bigFont.fnt");
        m_autoDecorStyleLabel->setScale(0.39f);
        m_autoDecorStyleLabel->setPosition({115.f, 139.f});
        m_autoDecorPanel->addChild(m_autoDecorStyleLabel);

        m_autoDecorTargetLabel = CCLabelBMFont::create("", "bigFont.fnt");
        m_autoDecorTargetLabel->setScale(0.36f);
        m_autoDecorTargetLabel->setPosition({115.f, 110.f});
        m_autoDecorPanel->addChild(m_autoDecorTargetLabel);

        m_autoDecorDensityLabel = CCLabelBMFont::create("", "bigFont.fnt");
        m_autoDecorDensityLabel->setScale(0.36f);
        m_autoDecorDensityLabel->setPosition({115.f, 82.f});
        m_autoDecorPanel->addChild(m_autoDecorDensityLabel);

        auto style = makeButton("< STYLE >", this, menu_selector(AutoDecorEditorUI::onNextStyle), 0.38f);
        style->setPosition({115.f, 139.f});
        menu->addChild(style);

        auto target = makeButton("TARGET", this, menu_selector(AutoDecorEditorUI::onToggleTarget), 0.38f);
        target->setPosition({115.f, 110.f});
        menu->addChild(target);

        auto density = makeButton("DENSITY", this, menu_selector(AutoDecorEditorUI::onDensity), 0.38f);
        density->setPosition({115.f, 82.f});
        menu->addChild(density);

        auto generate = makeButton("GENERATE DESIGN", this, menu_selector(AutoDecorEditorUI::onGenerate), 0.43f);
        generate->setPosition({115.f, 45.f});
        menu->addChild(generate);

        auto close = makeButton("CLOSE", this, menu_selector(AutoDecorEditorUI::onTogglePanel), 0.34f);
        close->setPosition({205.f, 174.f});
        menu->addChild(close);

        refreshPanelLabels();
    }

    void refreshPanelLabels() {
        if (!m_autoDecorStyleLabel) return;
        auto const& style = kStyles[g_style];
        m_autoDecorStyleLabel->setString(fmt::format("STYLE: {}", style.name).c_str());
        m_autoDecorTargetLabel->setString(g_wholeLevel ? "TARGET: WHOLE LEVEL" : "TARGET: SELECTION");
        char const* density = g_density == 0 ? "LOW" : (g_density == 1 ? "MEDIUM" : "HIGH");
        m_autoDecorDensityLabel->setString(fmt::format("DENSITY: {}", density).c_str());
    }

    void onTogglePanel(CCObject*) {
        if (m_autoDecorPanel) m_autoDecorPanel->setVisible(!m_autoDecorPanel->isVisible());
    }

    void onNextStyle(CCObject*) {
        g_style = (g_style + 1) % static_cast<int>(kStyles.size());
        refreshPanelLabels();
    }

    void onToggleTarget(CCObject*) {
        g_wholeLevel = !g_wholeLevel;
        refreshPanelLabels();
    }

    void onDensity(CCObject*) {
        g_density = (g_density + 1) % 3;
        refreshPanelLabels();
    }

    void onGenerate(CCObject*) {
        if (!m_editorLayer) return;
        auto objects = g_wholeLevel ? m_editorLayer->getAllObjects() : this->getSelectedObjects();
        if (!objects || objects->count() == 0) {
            FLAlertLayer::create("AutoDecor", g_wholeLevel
                ? "This level has no objects to style."
                : "Select objects in the editor, or switch TARGET to WHOLE LEVEL.", "OK")->show();
            return;
        }

        auto const& style = kStyles[g_style];
        float minX = std::numeric_limits<float>::max();
        float maxX = std::numeric_limits<float>::lowest();
        float minY = std::numeric_limits<float>::max();
        float maxY = std::numeric_limits<float>::lowest();
        int styled = 0;

        // First pass: recolor existing level geometry and calculate its bounds.
        for (unsigned int i = 0; i < objects->count(); ++i) {
            auto object = static_cast<GameObject*>(objects->objectAtIndex(i));
            if (!object) continue;

            // Skip trigger/special objects; style visible geometry only.
            if (object->m_objectID >= 899) continue;

            auto pos = object->getPosition();
            minX = std::min(minX, pos.x);
            maxX = std::max(maxX, pos.x);
            minY = std::min(minY, pos.y);
            maxY = std::max(maxY, pos.y);

            int band = static_cast<int>(pos.x / 120.f + pos.y / 120.f + style.pattern);
            object->setObjectColor((band % 3 == 0) ? style.accent : ((band % 2 == 0) ? style.primary : style.secondary));
            ++styled;
        }

        int generated = 0;
        // Whole-level mode adds a restrained decorative border made from small block accents.
        if (g_wholeLevel && styled > 0 && minX < maxX) {
            float spacing = g_density == 0 ? 240.f : (g_density == 1 ? 160.f : 100.f);
            int maxDecor = g_density == 0 ? 36 : (g_density == 1 ? 64 : 96);
            int index = 0;
            for (float x = minX; x <= maxX && generated < maxDecor; x += spacing) {
                for (int row = 0; row < 2 && generated < maxDecor; ++row) {
                    float y = row == 0 ? maxY + 28.f : minY - 28.f;
                    auto decor = m_editorLayer->createObject(1, {x, y}, false);
                    if (!decor) continue;
                    decor->setScale(0.35f);
                    decor->setOpacity(190);
                    decor->setObjectColor((index++ % 2 == 0) ? style.accent : style.secondary);
                    ++generated;
                }
            }
        }

        FLAlertLayer::create(
            "AutoDecor",
            fmt::format("Applied {}.\nStyled objects: {}\nGenerated accents: {}",
                style.name, styled, generated).c_str(),
            "OK"
        )->show();
        m_autoDecorPanel->setVisible(false);
    }
};

$on_mod(Loaded) {
    log::info("AutoDecor editor GUI loaded for Geometry Dash 2.2091.");
}
