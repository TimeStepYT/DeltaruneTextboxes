#include <Geode/utils/cocos.hpp>
#include <Geode/ui/Button.hpp>
#include <alphalaneous.alphas-ui-pack/API.hpp>
#include "hooks/FLAlertLayer.hpp"
#include "TextShaders.hpp"

using namespace geode::prelude;

// @geode-ignore(unknown-resource)
auto const fontStr = "Determination.fnt"_spr;

template <class I, class T>
bool iteratorContains(I const& iterator, T const& value) {
    return std::find(iterator.begin(), iterator.end(), value) != iterator.end();
}

void capitalize(std::string& str, bool toUpper = true) {
    bool disable = false;
    std::array<char, 5> constexpr nextFilter = {'c', 'd', '/', 'i', 's'};

    for (auto& c : str) {
        char* const next = (&c + sizeof(c));
        if (c == '<') {
            if (iteratorContains(nextFilter, *next)) {
                disable = true;
                continue;
            }
        } else if (c == '>') {
            disable = false;
            continue;
        }
        if (disable) continue;
        
        if (toUpper)
            c = toupper(c);
        else
            c = tolower(c);
    }
}

void DeltaruneAlertLayer::animateBG(float dt) {
    auto const bg = m_fields->bg;
    int& frame = m_fields->frame;
    bool& reverseAnim = m_fields->reverseAnim;

    std::string const& spriteName = fmt::format("deltaruneSquare_{}.png"_spr, frame);
    
    if (reverseAnim)
        frame--;
    else
        frame++;
    if (frame == 0 || frame == 4)
        reverseAnim = !reverseAnim;

    auto const sprite = CCSprite::create(spriteName.c_str());
    auto const prevContentSize = bg->getContentSize();

    bg->setSpriteFrame(sprite->displayFrame());
    bg->setContentSize(prevContentSize);
}

void DeltaruneAlertLayer::changeBG() {
    auto& bg = m_fields->bg;
    auto const screenSize = m_fields->screenSize;
    auto const imageNode = m_fields->imageNode;
    auto const undertaleBG = Mod::get()->getSettingValue<bool>("undertaleBG");
    auto* const director = CCDirector::sharedDirector();

    bg->removeFromParent();

    if (undertaleBG)
        bg = CCScale9Sprite::create("undertaleSquare.png"_spr);
    else
        bg = CCScale9Sprite::create("deltaruneSquare_0.png"_spr);


    bg->setContentSize({1334.f / 3, 376.f / 3}); // Measured from the game
    bg->setPosition(CCPoint{screenSize / 2, bg->getContentHeight() / 2});
    bg->setID("background");
    bg->setZOrder(-1);

    if (!Mod::get()->getSettingValue<bool>("noAnimation") && !undertaleBG)
        schedule(schedule_selector(DeltaruneAlertLayer::animateBG), 1.f / 5.f);

    if (m_fields->imageNode) {
        imageNode->setZOrder(bg->getZOrder() + 1);
        imageNode->setPosition({bg->getPositionX() - bg->getContentWidth() / 2 + 68, bg->getPositionY()});
    }
    m_mainLayer->addChild(bg);
}

void DeltaruneAlertLayer::changeSingleButton(CCMenuItemSpriteExtra* btn, ButtonSprite* buttonSprite) {
    btn->m_animationEnabled = false;

    auto const buttonTexture = buttonSprite->getChildByType<CCScale9Sprite>(0);
    if (buttonTexture)
        buttonTexture->setVisible(false);

    auto const label = buttonSprite->getChildByType<CCLabelBMFont>(0);
    if (label) {
        label->setFntFile(fontStr);
        label->setScale(1.f);
    }
}

void DeltaruneAlertLayer::changeButtons() {
    if (!this->m_buttonMenu) return;

    // I don't know how many ways of removing controller glyphs I have in my code already
    for (auto child : this->m_mainLayer->getChildrenExt()) {
        if (auto sprite = typeinfo_cast<CCSprite*>(child)) {
            sprite->setVisible(false);
        }
    }

    auto* const fields = this->m_fields.self();
    auto* const bg = fields->bg;
    bool const emptyText = fields->emptyText;
    
    this->m_buttonMenu->removeFromParent();
    this->m_buttonMenu = nullptr;

    fields->buttonMenu = CCMenu::create();
    fields->buttonMenu->setPositionX(bg->getContentWidth() / 2);
    fields->buttonMenu->setPositionY(emptyText ? bg->getContentHeight() / 2 : 32);
    fields->buttonMenu->setVisible(false);

    if (!m_button2) return;
    float const positionStart = bg->getPositionX() - fields->buttonMenu->getPositionX() - fields->screenSize / 2;
    Button* newBtn1 = Button::createWithLabel(this->m_button1->m_caption, fontStr);
    newBtn1->setTag(0);
    newBtn1->setPositionX(positionStart + bg->getContentWidth() / 4);
    newBtn1->setPositionY(emptyText ? 0 : fields->old_btnY - 1);
    newBtn1->setAnimationType(Button::AnimationType::None);
    newBtn1->setTouchPriority(-1000);
    newBtn1->setActivateCallback([this](Button* button) {
        this->onButtonTagCustom(0);
    });

    Button* newBtn2 = Button::createWithLabel(this->m_button2->m_caption, fontStr);
    newBtn2->setTag(1);
    newBtn2->setPositionX(positionStart + (bg->getContentWidth() / 4) * 3);
    newBtn2->setPositionY(emptyText ? 0 : fields->old_btnY - 1);
    newBtn2->setAnimationType(Button::AnimationType::None);
    newBtn2->setTouchPriority(-1000);
    newBtn2->setActivateCallback([this](Button* button) {
        this->onButtonTagCustom(1);
    });

    newBtn1->setSelectCallback([this, newBtn2](Button* button){
        this->clickedOnButton(button, newBtn2, 1);
    });
    newBtn2->setSelectCallback([this, newBtn1](Button* button){
        this->clickedOnButton(button, newBtn1, 2);
    });

    fields->buttonMenu->addChild(newBtn1);
    fields->buttonMenu->addChild(newBtn2);

    fields->btn1 = newBtn1;
    fields->btn2 = newBtn2;

    if (fields->old_btn1)
        fields->old_btn1->removeFromParent();
    if (fields->old_btn2)
        fields->old_btn2->removeFromParent();

    auto const heart = CCSprite::create("heart.png"_spr);
    heart->setVisible(false);
    heart->setPositionY(fields->buttonMenu->getPositionY());
    heart->setPositionX(fields->screenSize / 2);
    heart->setID("heart"_spr);
    m_mainLayer->addChild(heart);
    fields->heart = heart;
}

void DeltaruneAlertLayer::changeTitle() {
    auto const title = m_fields->title;
    auto const bg = m_fields->bg;
    title->setAnchorPoint(CCPoint{0, 0});
    title->setFntFile(fontStr);
    title->setPosition(CCPoint{bg->getPositionX() - bg->getContentWidth() / 2 + 24, bg->getContentHeight() - 5.f});
}

void DeltaruneAlertLayer::handleSound() {
    auto const& titleToChar = DeltaruneMaps::titleToCharacter;
    auto const titleString = m_fields->title->getString();
    auto& sound = m_fields->textSound;

    if (titleToChar.find(titleString) != titleToChar.end())
        sound = titleToChar.at(titleString);
    else if (m_fields->dialog)
        sound = DeltaruneMaps::Character::DEFAULT;

    initSoundRate();
}

geode::Label* DeltaruneAlertLayer::createStar() {
    auto const fields = m_fields.self();
    bool const noShadow = fields->noShadow;
    bool const noGradient = fields->noGradient;
    float const screenSize = fields->screenSize;
    auto const bg = fields->bg;

    auto star = geode::Label::create("*", fontStr);

    float xOffset = star->getContentWidth();

    if (fields->imageNode)
        xOffset = fields->imageNode->getContentWidth() + star->getContentWidth();

    star->setPositionX(xOffset - star->getContentWidth() + 27);
    star->setPositionY(bg->getContentHeight() - 33.f);
    star->setZOrder(1);
    star->setID("star"_spr);

    fields->contentXOffset = xOffset;
    
    return star;
}

void DeltaruneAlertLayer::changeText() {
    auto const fields = m_fields.self();
    auto& oldTextArea = fields->old_textArea;
    if (!oldTextArea) return;

    auto const& sound = fields->textSound;
    auto const size = fields->textSize;
    bool& noShadow = fields->noShadow;
    bool& noGradient = fields->noGradient;

    noShadow = Mod::get()->getSettingValue<bool>("noShadow");
    noGradient = Mod::get()->getSettingValue<bool>("noGradientOverlay");

    
    auto& str = fields->text;
    auto const screenSize = fields->screenSize;
    auto const bg = fields->bg;
    
    
    DeltaruneAlertLayer::handleSound();
    
    std::string font = fontStr;
    
    if (sound == DeltaruneMaps::Character::SANS) {
        // @geode-ignore(unknown-resource)
        font = "ComicSans.fnt"_spr;
        capitalize(str, false);
    }
    else if (sound == DeltaruneMaps::Character::PAPYRUS) {
        // @geode-ignore(unknown-resource)
        font = "Papyrus.fnt"_spr;
        capitalize(str);
    }
    
    bool const emptyTwoButtonAlert = fields->emptyText && m_button2;
    auto const star = emptyTwoButtonAlert ? nullptr : this->createStar();

    float xOffset = emptyTwoButtonAlert ? 0.f : fields->contentXOffset;
    float creatingWidth = bg->getContentWidth() - 60 - xOffset;
    auto const deltaruneTextArea = DeltaruneTextArea::create(
        str,
        font,
        creatingWidth,
        size
    );
    auto const newDesc = deltaruneTextArea->getTextArea();
    
    newDesc->setPositionX(24 + xOffset + (star ? star->getContentWidth() : 0.f));
    newDesc->setPositionY(bg->getContentHeight() - 23.f);
    newDesc->setZOrder(oldTextArea->getZOrder());
    newDesc->setID("content-text-area");

    auto const& lines = deltaruneTextArea->getLines();

    for (auto const line : lines) {
        auto const& letters = line->getChildrenExt();
        for (auto const letter : letters) {
            letter->setVisible(false);
        }
    }
    oldTextArea->removeFromParent();
    
    auto const rect = CCLayerColor::create(
        {0, 0, 0, 0},
        0, 0
    );
    
    auto const clippingNode = CCClippingNode::create(rect);
    clippingNode->setID("getoutijustneedyouforrendernodeandthebuttons"_spr);
    clippingNode->setZOrder(bg->getZOrder() - 1);
    clippingNode->setContentSize(rect->getContentSize());
    
    auto const textContentNode = CCNode::create();
    textContentNode->setID("text-content"_spr);
    textContentNode->setContentSize(bg->getContentSize());
    textContentNode->setPosition(bg->getPosition());
    textContentNode->setAnchorPoint({0.5f, 0.5f});
    fields->textContentNode = textContentNode;
    
    if (star)
        textContentNode->addChild(star);
    textContentNode->addChild(newDesc);
        
    textContentNode->addChild(fields->buttonMenu);
    
    clippingNode->addChild(textContentNode);
    this->m_mainLayer->addChild(clippingNode);

    auto renderNode = alpha::ui::RenderNode::create(textContentNode, true);
    renderNode->setPosition(bg->getPosition());
    renderNode->setZOrder(bg->getZOrder() + 1);
    fields->renderedSprite = renderNode;

    auto shaderInstance = DeltaruneTextShaders::create(bg);
    auto program = shaderInstance.getShader(noShadow, noGradient);

    if (program)
        renderNode->setShaderProgram(program);

    m_mainLayer->addChild(renderNode);

    m_fields->m_textArea = std::move(deltaruneTextArea);
    /*
    if (newDescGrad) clippingNode->addChild(newDescGrad);
    fields->gradientOverlay = newDescGrad;
    */

    fields->linesProgressed += emptyLinesAmount();
    newDesc->setPositionY(newDesc->getPositionY() + fields->textSize * fields->linesProgressed);
    /*
    if (newDescGrad) newDescGrad->setPositionY(newDesc->getPositionY());
    */

    this->setState(TextboxState::ROLLING_TEXT);
}

void DeltaruneAlertLayer::changeLook() {
    changeBG();
    changeButtons();
    changeTitle();
    changeText();
}