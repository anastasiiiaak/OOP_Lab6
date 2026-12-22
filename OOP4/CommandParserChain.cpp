//
//  CommandParserChain.cpp
//  OOP4
//
//  Created by Анастасия Калегина on 19.12.2026.
//
#include "CommandParserChain.h"
#include <sstream>
#include <stdexcept>
#include <cmath>
#include <cctype>

std::vector<std::string> CommandHandler::tokenize(const std::string& input) {
    std::vector<std::string> tokens;
    std::string current;
    bool inQuotes = false;

    for (size_t i = 0; i < input.size(); ++i) {
        char c = input[i];
        if (c == '"') {
            inQuotes = !inQuotes;
        } else if (std::isspace(static_cast<unsigned char>(c)) && !inQuotes) {
            if (!current.empty()) {
                tokens.push_back(current);
                current.clear();
            }
        } else {
            current += c;
        }
    }
    if (inQuotes) throw std::invalid_argument("Ошибка синтаксиса: незакрытая кавычка в команде");
    if (!current.empty()) tokens.push_back(current);
    return tokens;
}

Price CommandHandler::parseRublesToPrice(const std::string& str) {
    size_t pos = 0;
    double rubles = 0.0;
    try {
        rubles = std::stod(str, &pos);
    } catch (...) {
        throw std::invalid_argument("Некорректный формат цены '" + str + "'");
    }
    if (pos != str.size() || rubles < 0.0) {
        throw std::invalid_argument("Цена должна быть неотрицательным числом: '" + str + "'");
    }
    std::int64_t kopecks = std::llround(rubles * 100.0);
    return Price(kopecks);
}

int CommandHandler::parseIntStrict(const std::string& str, const std::string& fieldName) {
    size_t pos = 0;
    int val = 0;
    try {
        val = std::stoi(str, &pos);
    } catch (...) {
        throw std::invalid_argument("Некорректное целое число для поля '" + fieldName + "': '" + str + "'");
    }
    if (pos != str.size()) {
        throw std::invalid_argument("Лишние символы в поле '" + fieldName + "': '" + str + "'");
    }
    return val;
}

double CommandHandler::parseDoubleStrict(const std::string& str, const std::string& fieldName) {
    size_t pos = 0;
    double val = 0.0;
    try {
        val = std::stod(str, &pos);
    } catch (...) {
        throw std::invalid_argument("Некорректное вещественное число для поля '" + fieldName + "': '" + str + "'");
    }
    if (pos != str.size()) {
        throw std::invalid_argument("Лишние символы в поле '" + fieldName + "': '" + str + "'");
    }
    return val;
}

std::unique_ptr<ICommand> CommandHandler::handle(const std::string& rawInput) {
    auto tokens = tokenize(rawInput);
    if (tokens.empty()) return nullptr;

    auto cmd = tryParse(tokens);
    if (cmd) return cmd;

    if (next_) return next_->handle(rawInput);

    throw std::invalid_argument("Неизвестная команда: '" + tokens[0] + "'. Введите 'help' для списка команд.");
}

std::unique_ptr<ICommand> SaveShopHandler::tryParse(const std::vector<std::string>& tokens) {
    if (tokens[0] == "save") {
        if (tokens.size() != 2) throw std::invalid_argument("Формат команды: save <filename>");
        return std::make_unique<SaveShopCommand>(tokens[1]);
    }
    return nullptr;
}

std::unique_ptr<ICommand> LoadShopHandler::tryParse(const std::vector<std::string>& tokens) {
    if (tokens[0] == "load") {
        if (tokens.size() != 2) throw std::invalid_argument("Формат команды: load <filename>");
        return std::make_unique<LoadShopCommand>(tokens[1]);
    }
    return nullptr;
}

std::unique_ptr<ICommand> SystemCommandHandler::tryParse(const std::vector<std::string>& tokens) {
    if (tokens[0] == "help") {
        if (tokens.size() != 1) throw std::invalid_argument("Команда 'help' не принимает аргументов");
        return std::make_unique<HelpCommand>();
    }
    if (tokens[0] == "status") {
        if (tokens.size() != 1) throw std::invalid_argument("Команда 'status' не принимает аргументов");
        return std::make_unique<ShowStatisticsCommand>();
    }
    if (tokens[0] == "show") {
        if (tokens.size() != 2) throw std::invalid_argument("Неверные аргументы для 'show'");
        if (tokens[1] == "products" || tokens[1] == "warehouse") return std::make_unique<ShowProductsCommand>();
        if (tokens[1] == "orders") return std::make_unique<ShowOrdersCommand>();
        if (tokens[1] == "statistics") return std::make_unique<ShowStatisticsCommand>();
        if (tokens[1] == "settings") return std::make_unique<ShowSettingsCommand>();
        throw std::invalid_argument("Неизвестный объект просмотра '" + tokens[1] + "'");
    }
    if (tokens[0] == "set_logger") {
        if (tokens.size() < 2 || tokens.size() > 3) throw std::invalid_argument("Формат: set_logger <console|file|null> [filename]");
        return std::make_unique<SetLoggerCommand>(tokens[1], (tokens.size() == 3) ? tokens[2] : "");
    }
    if (tokens[0] == "set_format") {
        if (tokens.size() != 2) throw std::invalid_argument("Формат: set_format <text|json|csv>");
        return std::make_unique<SetFormatCommand>(tokens[1]);
    }
    if (tokens.size() >= 2 && tokens[0] == "activate" && tokens[1] == "discount") {
        if (tokens.size() < 3 || tokens.size() > 4) throw std::invalid_argument("Формат: activate discount <type> [param]");
        int param = (tokens.size() == 4) ? parseIntStrict(tokens[3], "param") : 0;
        return std::make_unique<ActivateDiscountCommand>(tokens[2], param);
    }
    return nullptr;
}

std::unique_ptr<ICommand> ProductCommandHandler::tryParse(const std::vector<std::string>& tokens) {
    if (tokens.size() >= 2 && tokens[0] == "add" && tokens[1] == "product") {
        if (tokens.size() == 6) {
            bool isCustomName = false;
            try {
                (void)parseRublesToPrice(tokens[3]);
            } catch (...) {
                isCustomName = true;
            }
            if (!isCustomName) {
                std::string type = tokens[2];
                for (char& c : type) c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
                return std::make_unique<AddProductCommand>(type, parseRublesToPrice(tokens[3]),
                    parseIntStrict(tokens[4], "qty"), parseDoubleStrict(tokens[5], "weight"));
            } else {
                return std::make_unique<AddCustomProductCommand>(tokens[2], tokens[3],
                    parseRublesToPrice(tokens[4]), parseIntStrict(tokens[5], "qty"), 0.2);
            }
        }
        if (tokens.size() == 7) {
            return std::make_unique<AddCustomProductCommand>(tokens[2], tokens[3],
                parseRublesToPrice(tokens[4]), parseIntStrict(tokens[5], "qty"),
                parseDoubleStrict(tokens[6], "weight"));
        }
        throw std::invalid_argument("Неверные аргументы: add product <type> [\"name\"] <price_rub> <qty> [weight]");
    }
    if (tokens.size() >= 2 && (tokens[0] == "set" || tokens[0] == "change") && tokens[1] == "price") {
        if (tokens.size() != 4) throw std::invalid_argument("Неверные аргументы: set price <id> <price_rub>");
        return std::make_unique<SetPriceCommand>(parseIntStrict(tokens[2], "id"), parseRublesToPrice(tokens[3]));
    }
    if (tokens.size() >= 2 && tokens[0] == "change" && tokens[1] == "qty") {
        if (tokens.size() != 4) throw std::invalid_argument("Неверные аргументы: change qty <id> <delta>");
        return std::make_unique<ChangeQuantityCommand>(parseIntStrict(tokens[2], "id"), parseIntStrict(tokens[3], "delta"));
    }
    if (tokens.size() >= 2 && tokens[0] == "transfer" && tokens[1] == "product") {
        if (tokens.size() != 5) throw std::invalid_argument("Неверные аргументы: transfer product <id> <from_wh> <to_wh>");
        return std::make_unique<TransferProductCommand>(parseIntStrict(tokens[2], "id"), tokens[3], tokens[4]);
    }
    if (tokens.size() >= 2 && tokens[0] == "remove" && tokens[1] == "product") {
        if (tokens.size() != 3) throw std::invalid_argument("Неверные аргументы: remove product <id>");
        return std::make_unique<RemoveProductCommand>(parseIntStrict(tokens[2], "id"));
    }
    if (tokens[0] == "add" || tokens[0] == "set" || tokens[0] == "change" || tokens[0] == "transfer" || tokens[0] == "remove") {
        throw std::invalid_argument("Неполная или неверная товарная команда '" + tokens[0] + "'");
    }
    return nullptr;
}

std::unique_ptr<ICommand> OrderCommandHandler::tryParse(const std::vector<std::string>& tokens) {
    if (tokens.size() >= 2 && tokens[0] == "create" && tokens[1] == "order") {
        if (tokens.size() < 5) throw std::invalid_argument("Неверные аргументы: create order <client> <id:qty,...> <delivery> [discounts...]");
        std::vector<std::pair<int, int>> items;
        std::stringstream ss(tokens[3]);
        std::string pairToken;
        while (std::getline(ss, pairToken, ',')) {
            size_t colon = pairToken.find(':');
            if (colon == std::string::npos) {
                items.emplace_back(parseIntStrict(pairToken, "productId"), 1);
            } else {
                if (colon == 0 || colon + 1 >= pairToken.size()) throw std::invalid_argument("Неверный формат позиции заказа '" + pairToken + "'");
                items.emplace_back(parseIntStrict(pairToken.substr(0, colon), "productId"),
                                   parseIntStrict(pairToken.substr(colon + 1), "quantity"));
            }
        }
        std::vector<std::string> discounts;
        for (size_t i = 5; i < tokens.size(); ++i) discounts.push_back(tokens[i]);
        return std::make_unique<CreateOrderCommand>(tokens[2], std::move(items), tokens[4], std::move(discounts));
    }
    if (tokens.size() >= 2 && tokens[0] == "confirm" && tokens[1] == "payment") {
        if (tokens.size() != 3) throw std::invalid_argument("Неверные аргументы: confirm payment <orderId>");
        return std::make_unique<ConfirmPaymentCommand>(parseIntStrict(tokens[2], "orderId"));
    }
    if (tokens.size() >= 2 && tokens[0] == "pack" && tokens[1] == "order") {
        if (tokens.size() != 3) throw std::invalid_argument("Неверные аргументы: pack order <orderId>");
        return std::make_unique<PackOrderCommand>(parseIntStrict(tokens[2], "orderId"));
    }
    if (tokens.size() >= 2 && tokens[0] == "ship" && tokens[1] == "order") {
        if (tokens.size() != 3) throw std::invalid_argument("Неверные аргументы: ship order <orderId>");
        return std::make_unique<ShipOrderCommand>(parseIntStrict(tokens[2], "orderId"));
    }
    if (tokens.size() >= 2 && tokens[0] == "deliver" && tokens[1] == "order") {
        if (tokens.size() != 3) throw std::invalid_argument("Неверные аргументы: deliver order <orderId>");
        return std::make_unique<DeliverOrderCommand>(parseIntStrict(tokens[2], "orderId"));
    }
    if (tokens.size() >= 2 && tokens[0] == "cancel" && tokens[1] == "order") {
        if (tokens.size() != 3) throw std::invalid_argument("Неверные аргументы: cancel order <orderId>");
        return std::make_unique<CancelOrderCommand>(parseIntStrict(tokens[2], "orderId"));
    }
    if (tokens[0] == "create" || tokens[0] == "confirm" || tokens[0] == "pack" ||
        tokens[0] == "ship" || tokens[0] == "deliver" || tokens[0] == "cancel") {
        throw std::invalid_argument("Неполная или неверная команда заказа '" + tokens[0] + "'");
    }
    return nullptr;
}

std::unique_ptr<CommandHandler> buildDefaultCommandChain() {
    auto saveH = std::make_unique<SaveShopHandler>();
    auto loadH = std::make_unique<LoadShopHandler>();
    auto sys   = std::make_unique<SystemCommandHandler>();
    auto prod  = std::make_unique<ProductCommandHandler>();
    auto ord   = std::make_unique<OrderCommandHandler>();

    prod->setNext(std::move(ord));
    sys->setNext(std::move(prod));
    loadH->setNext(std::move(sys));
    saveH->setNext(std::move(loadH));
    return saveH;
}
