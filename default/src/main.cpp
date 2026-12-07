#include <Geode/Geode.hpp>
#include <Geode/modify/EditorUI.hpp>

using namespace geode::prelude;

class $modify(AutoGlowEditorUI, EditorUI) {
    bool init(LevelEditorLayer* editorLayer) {
        if (!EditorUI::init(editorLayer)) return false;

        // Создаём иконку для кнопки
        auto btnSprite = CCSprite::createWithSpriteFrameName("GJ_starsIcon_001.png");
        btnSprite->setScale(0.8f);

        // Создаём саму кнопку и привязываем нажатие
        auto myButton = CCMenuItemSpriteExtra::create(
            btnSprite,
            this,
            menu_selector(AutoGlowEditorUI::onAutoGlowClick)
        );
        myButton->setID("auto-glow-button"_spr);

        // Добавляем кнопку в верхнюю панель редактора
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

        // Смещения и углы поворота для 4 сторон блока (верх, низ, лево, право)
        struct GlowSide {
            float dx;
            float dy;
            float rot;
        };
        GlowSide sides[4] = {
            { 0.f,  15.f,   0.f }, // Сверху
            { 0.f, -15.f, 180.f }, // Снизу
            {-15.f,  0.f, -90.f }, // Слева
            { 15.f,  0.f,  90.f }  // Справа
        };

        auto createdGlows = CCArray::create();

        // Проходим по каждому выделенному объекту
        for (auto obj : CCArrayExt<GameObject*>(selected)) {
            auto pos = obj->getPosition();

            for (auto& side : sides) {
                // Спавним стандартный объект свечения (ID 503) со смещением
                auto glow = this->createObject(503, { pos.x + side.dx, pos.y + side.dy });
                if (glow) {
                    glow->setRotation(side.rot);
                    glow->m_zOrder = obj->m_zOrder - 1; // Ставим слой свечения под блок
                    createdGlows->addObject(glow);
                }
            }
        }

        // Выделяем созданное свечение и обновляем редактор
        if (createdGlows->count() > 0) {
            this->selectObjects(createdGlows, true);
            this->updateButtons();
        }
    }
};
