#include <Geode/Geode.hpp>
#include <Geode/modify/EditorUI.hpp>
#include <cmath>

using namespace geode::prelude;

class $modify(AutoGlowEditorUI, EditorUI) {
    bool init(LevelEditorLayer* editorLayer) {
        if (!EditorUI::init(editorLayer)) return false;

        auto btnSprite = CCSprite::createWithSpriteFrameName("GJ_starsIcon_001.png");
        btnSprite->setScale(0.8f);

        auto myButton = CCMenuItemSpriteExtra::create(
            btnSprite,
            this,
            menu_selector(AutoGlowEditorUI::onAutoGlowClick)
        );
        myButton->setID("auto-glow-button"_spr);

        if (auto menu = this->getChildByID("editor-buttons-menu")) {
            menu->addChild(myButton);
            menu->updateLayout();
        }

        return true;
    }

    void onAutoGlowClick(CCObject*) {
        auto selected = this->getSelectedObjects();
        if (!selected || selected->count() == 0) {
            FLAlertLayer::create("Auto-Glow", "Сначала выделите блоки в редакторе!", "ОК")->show();
            return;
        }

        // Проверяем, занята ли соседняя клетка (стандартный шаг сетки в ГД = 30.0)
        auto hasNeighbor = [&](CCPoint pos, float checkDx, float checkDy) -> bool {
            CCPoint target = { pos.x + checkDx, pos.y + checkDy };
            for (auto other : CCArrayExt<GameObject*>(selected)) {
                auto otherPos = other->getPosition();
                if (std::abs(otherPos.x - target.x) < 5.f && std::abs(otherPos.y - target.y) < 5.f) {
                    return true;
                }
            }
            return false;
        };

        struct GlowSide {
            float checkDx; // Куда смотрим соседа (30 ед.)
            float checkDy;
            float glowDx;  // Куда ставим глоу (15 ед.)
            float glowDy;
            float rot;
        };

        GlowSide sides[4] = {
            {   0.f,  30.f,   0.f,  15.f,   0.f }, // Сверху
            {   0.f, -30.f,   0.f, -15.f, 180.f }, // Снизу
            { -30.f,   0.f, -15.f,   0.f, -90.f }, // Слева
            {  30.f,   0.f,  15.f,   0.f,  90.f }  // Справа
        };

        auto createdGlows = CCArray::create();

        for (auto obj : CCArrayExt<GameObject*>(selected)) {
            auto pos = obj->getPosition();

            for (auto& side : sides) {
                // Ставим свечение ТОЛЬКО если с этой стороны нет другого выделенного блока
                if (!hasNeighbor(pos, side.checkDx, side.checkDy)) {
                    auto glow = this->createObject(503, { pos.x + side.glowDx, pos.y + side.glowDy });
                    if (glow) {
                        glow->setRotation(side.rot);
                        glow->m_zOrder = obj->m_zOrder - 1;
                        createdGlows->addObject(glow);
                    }
                }
            }
        }

        if (createdGlows->count() > 0) {
            this->selectObjects(createdGlows, true);
            this->updateButtons();
        }
    }
};
