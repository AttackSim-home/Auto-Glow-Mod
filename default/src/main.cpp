#include <Geode/Geode.hpp>
#include <Geode/modify/EditorUI.hpp>
#include <Geode/ui/Popup.hpp>
#include <cmath>
#include <random>

using namespace geode::prelude;

enum class LayoutDifficulty { Easy, Hard, Extreme };
enum class LayoutStyle { Normal, Timings, Spam };

// Всплывающее меню выбора параметров (синтаксис Geode v6)
class LayoutGenPopup : public geode::Popup {
protected:
    EditorUI* m_editorUI;
    LayoutDifficulty m_diff = LayoutDifficulty::Hard;
    LayoutStyle m_style = LayoutStyle::Normal;

    CCLabelBMFont* m_diffLabel = nullptr;
    CCLabelBMFont* m_styleLabel = nullptr;

    bool init(EditorUI* editorUI) {
        if (!Popup::init(320.f, 220.f)) return false;

        m_editorUI = editorUI;
        this->setTitle("Генератор Лейаута");

        auto winSize = m_mainLayer->getContentSize();

        m_diffLabel = CCLabelBMFont::create("Сложность: Hard", "bigFont.fnt");
        m_diffLabel->setScale(0.45f);
        m_diffLabel->setPosition({ winSize.width / 2, winSize.height - 65.f });
        m_mainLayer->addChild(m_diffLabel);

        auto diffBtnSpr = ButtonSprite::create("Сменить сложность", "goldFont.fnt", "GJ_button_04.png", 0.7f);
        diffBtnSpr->setScale(0.75f);
        auto diffBtn = CCMenuItemSpriteExtra::create(diffBtnSpr, this, menu_selector(LayoutGenPopup::onCycleDiff));
        diffBtn->setPosition({ winSize.width / 2, winSize.height - 95.f });

        m_styleLabel = CCLabelBMFont::create("Режим: Обычный", "bigFont.fnt");
        m_styleLabel->setScale(0.45f);
        m_styleLabel->setPosition({ winSize.width / 2, winSize.height - 135.f });
        m_mainLayer->addChild(m_styleLabel);

        auto styleBtnSpr = ButtonSprite::create("Сменить стиль", "goldFont.fnt", "GJ_button_05.png", 0.7f);
        styleBtnSpr->setScale(0.75f);
        auto styleBtn = CCMenuItemSpriteExtra::create(styleBtnSpr, this, menu_selector(LayoutGenPopup::onCycleStyle));
        styleBtn->setPosition({ winSize.width / 2, winSize.height - 165.f });

        auto buildSpr = ButtonSprite::create("Построить!", "goldFont.fnt", "GJ_button_01.png", 0.9f);
        auto buildBtn = CCMenuItemSpriteExtra::create(buildSpr, this, menu_selector(LayoutGenPopup::onBuild));
        buildBtn->setPosition({ winSize.width / 2, 35.f });

        auto menu = CCMenu::create();
        menu->setPosition({ 0, 0 });
        menu->addChild(diffBtn);
        menu->addChild(styleBtn);
        menu->addChild(buildBtn);
        m_mainLayer->addChild(menu);

        return true;
    }

    void onCycleDiff(CCObject*) {
        if (m_diff == LayoutDifficulty::Easy) {
            m_diff = LayoutDifficulty::Hard;
            m_diffLabel->setString("Сложность: Hard");
        } else if (m_diff == LayoutDifficulty::Hard) {
            m_diff = LayoutDifficulty::Extreme;
            m_diffLabel->setString("Сложность: Extreme");
        } else {
            m_diff = LayoutDifficulty::Easy;
            m_diffLabel->setString("Сложность: Easy");
        }
    }

    void onCycleStyle(CCObject*) {
        if (m_style == LayoutStyle::Normal) {
            m_style = LayoutStyle::Timings;
            m_styleLabel->setString("Режим: Тайминги");
        } else if (m_style == LayoutStyle::Timings) {
            m_style = LayoutStyle::Spam;
            m_styleLabel->setString("Режим: Спам");
        } else {
            m_style = LayoutStyle::Normal;
            m_styleLabel->setString("Режим: Обычный");
        }
    }

    void onBuild(CCObject*) {
        if (!m_editorUI) return;

        std::random_device rd;
        std::mt19937 gen(rd());
        std::uniform_int_distribution<> dist(1, 3);

        auto created = CCArray::create();
        float curX = 300.f;
        float curY = 15.f;

        int sections = (m_diff == LayoutDifficulty::Easy) ? 15 : (m_diff == LayoutDifficulty::Hard ? 25 : 35);

        for (int i = 0; i < sections; ++i) {
            if (m_style == LayoutStyle::Spam) {
                float step = (m_diff == LayoutDifficulty::Extreme) ? 60.f : 90.f;
                int spikeId = (m_diff == LayoutDifficulty::Easy) ? 39 : 8;
                if (auto s = m_editorUI->createObject(spikeId, { curX, curY })) created->addObject(s);
                curX += step;
            }
            else if (m_style == LayoutStyle::Timings) {
                if (auto b1 = m_editorUI->createObject(1, { curX, curY })) created->addObject(b1);
                if (auto s1 = m_editorUI->createObject(8, { curX, curY + 30.f })) created->addObject(s1);

                float orbDist = (m_diff == LayoutDifficulty::Extreme) ? 75.f : 90.f;
                int orbId = (m_diff == LayoutDifficulty::Extreme) ? 141 : 36;
                if (auto orb = m_editorUI->createObject(orbId, { curX + orbDist, curY + 75.f })) created->addObject(orb);

                float landX = curX + orbDist + 120.f;
                for (int b = 0; b < 3; ++b) {
                    if (auto plat = m_editorUI->createObject(1, { landX + b * 30.f, curY + 30.f })) created->addObject(plat);
                }
                curX = landX + 150.f;
            }
            else {
                int pattern = dist(gen);
                if (pattern == 1) {
                    int count = (m_diff == LayoutDifficulty::Easy) ? 1 : (m_diff == LayoutDifficulty::Hard ? 2 : 3);
                    for (int k = 0; k < count; ++k) {
                        if (auto sp = m_editorUI->createObject(8, { curX + k * 30.f, curY })) created->addObject(sp);
                    }
                    curX += 180.f;
                } else if (pattern == 2) {
                    for (int k = 0; k < 3; ++k) {
                        if (auto bl = m_editorUI->createObject(1, { curX + k * 30.f, curY + 30.f })) created->addObject(bl);
                    }
                    if (m_diff != LayoutDifficulty::Easy) {
                        if (auto sp = m_editorUI->createObject(8, { curX + 90.f, curY })) created->addObject(sp);
                    }
                    curX += 210.f;
                } else {
                    if (auto sp = m_editorUI->createObject(8, { curX, curY })) created->addObject(sp);
                    if (auto orb = m_editorUI->createObject(36, { curX + 60.f, curY + 60.f })) created->addObject(orb);
                    if (auto sp2 = m_editorUI->createObject(8, { curX + 120.f, curY })) created->addObject(sp2);
                    curX += 240.f;
                }
            }
        }

        if (created->count() > 0) {
            m_editorUI->selectObjects(created, true);
            m_editorUI->updateButtons();
        }
        this->onClose(nullptr);
    }

public:
    static LayoutGenPopup* create(EditorUI* editorUI) {
        auto ret = new LayoutGenPopup();
        if (ret->init(editorUI)) {
            ret->autorelease();
            return ret;
        }
        delete ret;
        return nullptr;
    }
};

class $modify(AutoGlowEditorUI, EditorUI) {
    bool init(LevelEditorLayer* editorLayer) {
        if (!EditorUI::init(editorLayer)) return false;

        auto glowSpr = CCSprite::createWithSpriteFrameName("GJ_starsIcon_001.png");
        glowSpr->setScale(0.8f);
        auto glowBtn = CCMenuItemSpriteExtra::create(glowSpr, this, menu_selector(AutoGlowEditorUI::onAutoGlowClick));
        glowBtn->setID("auto-glow-button"_spr);

        auto genSpr = CCSprite::createWithSpriteFrameName("GJ_optionsBtn_001.png");
        genSpr->setScale(0.65f);
        auto genBtn = CCMenuItemSpriteExtra::create(genSpr, this, menu_selector(AutoGlowEditorUI::onOpenLayoutGen));
        genBtn->setID("layout-gen-button"_spr);

        if (auto menu = this->getChildByID("editor-buttons-menu")) {
            menu->addChild(glowBtn);
            menu->addChild(genBtn);
            menu->updateLayout();
        }

        return true;
    }

    void onOpenLayoutGen(CCObject*) {
        LayoutGenPopup::create(this)->show();
    }

    void onAutoGlowClick(CCObject*) {
        auto selected = this->getSelectedObjects();
        if (!selected || selected->count() == 0) {
            FLAlertLayer::create("Auto-Glow", "Сначала выделите блоки в редакторе!", "ОК")->show();
            return;
        }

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
            float checkDx, checkDy, glowDx, glowDy, rot;
        };

        GlowSide sides[4] = {
            {   0.f,  30.f,   0.f,  15.f,   0.f },
            {   0.f, -30.f,   0.f, -15.f, 180.f },
            { -30.f,   0.f, -15.f,   0.f, -90.f },
            {  30.f,   0.f,  15.f,   0.f,  90.f }
        };

        auto createdGlows = CCArray::create();

        for (auto obj : CCArrayExt<GameObject*>(selected)) {
            auto pos = obj->getPosition();
            for (auto& side : sides) {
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
