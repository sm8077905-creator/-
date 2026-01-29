#include <Geode/Geode.hpp>
#include <Geode/modify/MenuLayer.hpp>
#include <Geode/utils/web.hpp>
#include <random>

using namespace geode::prelude;

class $modify(MyMenuLayer, MenuLayer) {
    void onImpossibleRoulette(CCObject*) {
        // Показываем уведомление о начале загрузки
        auto loadingNotification = Notification::create("Загрузка списка...", NotificationIcon::Loading);
        loadingNotification->show();

        // Запрос к данным списка (используем GitHub репозиторий списка)
        utils::web::AsyncWebRequest()
            .fetch("https://raw.githubusercontent.com/impossible-list/website/main/data/levels.json")
            .json()
            .then([this, loadingNotification](matjson::Value const& data) {
                loadingNotification->cancel(); // Убираем загрузку

                if (!data.is_array()) {
                    FLAlertLayer::create("Ошибка", "Данные списка имеют неверный формат.", "ОК")->show();
                    return;
                }

                auto levels = data.as_array();
                if (levels.empty()) return;

                // Генерация случайного числа
                std::random_device rd;
                std::mt19937 gen(rd());
                std::uniform_int_distribution<> dis(0, levels.size() - 1);
                
                auto randomLevel = levels[dis(gen)];

                // Извлекаем название и автора
                std::string name = randomLevel["name"].as_string();
                std::string author = randomLevel.contains("publisher") ? randomLevel["publisher"].as_string() : "Unknown";

                auto alert = FLAlertLayer::create(
                    "Impossible Roulette",
                    fmt::format("Твой уровень:\n<cl>{}</c> от <cg>{}</c>", name, author),
                    "Круто!"
                );
                alert->show();
            })
            .expect([loadingNotification](std::string const& error) {
                loadingNotification->cancel();
                FLAlertLayer::create("Ошибка сети", "Не удалось связаться с сервером Impossible List.", "ОК")->show();
            });
    }

    bool init() {
        if (!MenuLayer::init()) return false;

        auto menu = this->getChildByID("bottom-menu");

        // Создаем кнопку с иконкой кубика
        auto spr = CCSprite::createWithSpriteFrameName("GJ_diceBtn_001.png");
        auto btn = CCMenuItemSpriteExtra::create(
            spr, 
            this, 
            menu_selector(MyMenuLayer::onImpossibleRoulette)
        );

        btn->setID("impossible-roulette-btn");
        menu->addChild(btn);
        menu->updateLayout();

        return true;
    }
};