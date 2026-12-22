//
//  OrderMediator.cpp
//  OOP4
//
//  Created by Анастасия Калегина on 19.12.2026.
//
#include "OrderMediator.h"
#include <sstream>
#include <iomanip>
#include <stdexcept>
#include <algorithm>
#include <cmath>

void ConsoleEventObserver::onStatusChanged(int orderId, OrderStatus oldStatus, OrderStatus newStatus) {
    std::string msg = "[OBSERVER] Заказ #" + std::to_string(orderId) +
                      ": " + statusToString(oldStatus) + " -> " + statusToString(newStatus);
    eventLog_.push_back(msg);
    std::cout << msg << std::endl;
    if (logger_) logger_->log(LogEvent("INFO", "ORDER", "observer: " + msg));
}

OrderMediator::OrderMediator(size_t mainCapacity, size_t backupCapacity)
    : mainWarehouse_(mainCapacity), backupWarehouse_(backupCapacity) {
    factories_["smartphone"] = std::make_unique<SmartphoneFactory>();
    factories_["laptop"]     = std::make_unique<LaptopFactory>();
    factories_["tshirt"]     = std::make_unique<TShirtFactory>();
    factories_["jacket"]     = std::make_unique<JacketFactory>();
    factories_["milk"]       = std::make_unique<MilkFactory>();
    factories_["bread"]      = std::make_unique<BreadFactory>();
    activeDiscounts_ = {"discount10", "cashback5", "freedelivery", "gift"};
}

void OrderMediator::setLogger(std::shared_ptr<ILogger> logger) {
    logger_ = logger;
    mainWarehouse_.setLogger(logger_);
    backupWarehouse_.setLogger(logger_);
    observer_.setLogger(logger_);
}

int OrderMediator::getReservedQty(int productId) const {
    auto it = reservedQuantities_.find(productId);
    return (it != reservedQuantities_.end()) ? it->second : 0;
}

int OrderMediator::getAvailableQty(const Product* product) const {
    if (!product) return 0;
    return product->getQuantity().getValue() - getReservedQty(product->getId());
}

std::unique_ptr<Delivery> OrderMediator::createDeliveryWithProxy(const std::string& type) const {
    if (type == "courier") return std::make_unique<DeliveryProxy>(std::make_unique<CourierDelivery>());
    if (type == "post")    return std::make_unique<DeliveryProxy>(std::make_unique<PostDelivery>());
    if (type == "pickup")  return std::make_unique<DeliveryProxy>(std::make_unique<PickupDelivery>());
    throw std::invalid_argument("Неизвестный тип доставки '" + type + "'. Доступны: courier, post, pickup");
}

std::unique_ptr<DiscountStrategy> OrderMediator::createDiscount(const std::string& code) const {
    if (code == "discount10")   return std::make_unique<PercentageDiscount>(10);
    if (code == "cashback5")    return std::make_unique<CashbackDiscount>(5);
    if (code == "freedelivery") return std::make_unique<FreeDeliveryDiscount>();
    if (code == "gift")         return std::make_unique<GiftDiscount>();
    throw std::invalid_argument("Неизвестная акция '" + code + "'. Доступны: discount10, cashback5, freedelivery, gift");
}

void OrderMediator::releaseOrderReservation(const Order& order) {
    for (const auto& item : order.getItems()) {
        if (item->sourceProductId <= 0) continue;
        auto it = reservedQuantities_.find(item->sourceProductId);
        if (it != reservedQuantities_.end()) {
            it->second = std::max(0, it->second - item->quantity);
            if (it->second == 0) reservedQuantities_.erase(it);
        }
    }
}

int OrderMediator::createAndAddProduct(const std::string& type, Price price, int qty, double weight) {
    if (qty <= 0) throw std::invalid_argument("Начальное количество товара должно быть > 0");
    if (weight < 0.0) throw std::invalid_argument("Масса единицы товара не может быть отрицательной");
    auto it = factories_.find(type);
    if (it == factories_.end()) {
        throw std::invalid_argument("Неизвестный тип товара '" + type + "'. Доступны: smartphone, laptop, tshirt, jacket, milk, bread");
    }
    auto prod = it->second->createProduct(price.getValue(), qty, weight);
    int id = prod->getId();
    mainWarehouse_.addProduct(std::move(prod));
    return id;
}

int OrderMediator::createAndAddCustomProduct(const std::string& type, const std::string& name,
                                             Price price, int qty, double weight) {
    if (qty <= 0) throw std::invalid_argument("Начальное количество товара должно быть > 0");
    if (weight < 0.0) throw std::invalid_argument("Масса единицы товара не может быть отрицательной");
    auto prod = std::make_unique<GenericProduct>(name, "custom", price.getValue(), qty, weight, type);
    int id = prod->getId();
    mainWarehouse_.addProduct(std::move(prod));
    return id;
}

void OrderMediator::updateProductPrice(int productId, Price newPrice) {
    Product* prod = mainWarehouse_.findById(productId);
    if (!prod) prod = backupWarehouse_.findById(productId);
    if (!prod) throw std::runtime_error("Товар с ID " + std::to_string(productId) + " не найден");

    std::int64_t oldVal = prod->getPrice().getValue();
    prod->setPrice(newPrice);

    if (logger_) {
        std::ostringstream oss;
        oss << "price change: " << prod->getName()
            << " old=" << (oldVal / 100.0) << " RUB"
            << " new=" << (newPrice.getValue() / 100.0) << " RUB"
            << " (user: admin; " << *prod << ")";
        logger_->log(LogEvent("INFO", "PRICE", oss.str()));
    }
}

void OrderMediator::changeProductQuantity(int productId, int delta) {
    Product* prod = mainWarehouse_.findById(productId);
    if (!prod) prod = backupWarehouse_.findById(productId);
    if (!prod) throw std::runtime_error("Товар с ID " + std::to_string(productId) + " не найден");

    int currentPhysical = prod->getQuantity().getValue();
    int reserved = getReservedQty(productId);
    if (currentPhysical + delta < reserved) {
        throw std::runtime_error("Нельзя уменьшить остаток ниже активного резерва (" +
                                 std::to_string(reserved) + " шт.) для товара ID " + std::to_string(productId));
    }
    prod->changeQuantity(delta);
}

void OrderMediator::transferProductBetweenWarehouses(int productId, const std::string& fromWh, const std::string& toWh) {
    if (getReservedQty(productId) > 0) {
        throw std::runtime_error("Нельзя переместить товар ID " + std::to_string(productId) +
                                 ": есть активный резерв по заказам (" + std::to_string(getReservedQty(productId)) + " шт.)");
    }
    Warehouse* src = nullptr;
    Warehouse* dst = nullptr;
    if (fromWh == "main") src = &mainWarehouse_;
    else if (fromWh == "backup") src = &backupWarehouse_;
    else throw std::invalid_argument("Неизвестный склад-источник '" + fromWh + "' (допустимы: main, backup)");

    if (toWh == "main") dst = &mainWarehouse_;
    else if (toWh == "backup") dst = &backupWarehouse_;
    else throw std::invalid_argument("Неизвестный склад-назначение '" + toWh + "' (допустимы: main, backup)");

    src->transferProduct(productId, *dst);
}

void OrderMediator::removeProduct(int productId) {
    if (getReservedQty(productId) > 0) {
        throw std::runtime_error("Нельзя удалить товар ID " + std::to_string(productId) +
                                 ": он зарезервирован в активных заказах!");
    }
    if (mainWarehouse_.removeById(productId)) return;
    if (backupWarehouse_.removeById(productId)) return;
    throw std::runtime_error("Товар с ID " + std::to_string(productId) + " не найден для удаления");
}

void OrderMediator::activateShopDiscount(const std::string& type, int param) {
    std::string code;
    if (type == "percent" || type == "discount") code = "discount" + std::to_string(param);
    else if (type == "cashback") code = "cashback" + std::to_string(param);
    else if (type == "freedelivery" || type == "gift") code = type;
    else code = type;

    if (std::find(activeDiscounts_.begin(), activeDiscounts_.end(), code) == activeDiscounts_.end()) {
        activeDiscounts_.push_back(code);
    }
}

int OrderMediator::createOrder(const std::string& client,
                               const std::vector<std::pair<int, int>>& itemsSpec,
                               const std::string& deliveryType,
                               const std::vector<std::string>& discountCodes) {
    if (itemsSpec.empty()) throw std::invalid_argument("Заказ должен содержать хотя бы одну позицию");

    std::unordered_map<int, int> requestedTotals;
    double totalWeightKg = 0.0;

    for (const auto& [prodId, qty] : itemsSpec) {
        if (qty <= 0) throw std::invalid_argument("Количество в строке заказа должно быть > 0");
        Product* prod = mainWarehouse_.findById(prodId);
        if (!prod) {
            throw std::runtime_error("Товар ID " + std::to_string(prodId) + " не найден на основном складе");
        }
        requestedTotals[prodId] += qty;
        if (getAvailableQty(prod) < requestedTotals[prodId]) {
            throw std::runtime_error("Недостаточно доступного остатка для товара ID " + std::to_string(prodId) +
                                     " («" + prod->getName() + "»): доступно " +
                                     std::to_string(getAvailableQty(prod)) + " шт., запрошено " +
                                     std::to_string(requestedTotals[prodId]) + " шт.");
        }
        totalWeightKg += prod->getWeight().getValue() * qty;
    }

    auto delivery = createDeliveryWithProxy(deliveryType);
    if (!delivery->isAvailableForWeight(totalWeightKg)) {
        throw std::runtime_error("Доставка «" + delivery->getName() +
                                 "» недоступна для веса заказа " + std::to_string(totalWeightKg) + " кг");
    }

    std::vector<std::unique_ptr<DiscountStrategy>> discounts;
    for (const auto& code : discountCodes) {
        discounts.push_back(createDiscount(code));
    }

    Order* order = orderManager_.createOrder(client);
    order->setContext(this);
    order->setLogger(logger_);
    order->addObserver(&observer_);
    order->setDeliveryType(deliveryType);

    try {
        for (const auto& [prodId, qty] : itemsSpec) {
            Product* prod = mainWarehouse_.findById(prodId);
            order->addItem(prodId, prod->clone(), qty);
            reservedQuantities_[prodId] += qty;
        }
        order->setDelivery(std::move(delivery));
        for (size_t i = 0; i < discounts.size(); ++i) {
            order->applyDiscount(std::move(discounts[i]));
            order->addDiscountCode(discountCodes[i]);
        }
    } catch (...) {
        releaseOrderReservation(*order);
        order->restoreStatus(OrderStatus::CANCELLED);
        throw;
    }

    if (logger_) {
        std::ostringstream oss;
        oss << "order #" << order->getId() << ": created for client '" << client << "'";
        logger_->log(LogEvent("INFO", "ORDER", oss.str()));
    }

    return order->getId();
}

void OrderMediator::confirmPayment(int orderId) {
    Order* order = orderManager_.findById(orderId);
    if (!order) throw std::runtime_error("Заказ #" + std::to_string(orderId) + " не найден");
    order->handleAction("pay");
}

void OrderMediator::packOrder(int orderId) {
    Order* order = orderManager_.findById(orderId);
    if (!order) throw std::runtime_error("Заказ #" + std::to_string(orderId) + " не найден");
    order->handleAction("pack");
}

void OrderMediator::shipOrder(int orderId) {
    Order* order = orderManager_.findById(orderId);
    if (!order) throw std::runtime_error("Заказ #" + std::to_string(orderId) + " не найден");
    order->handleAction("ship");
}

void OrderMediator::deliverOrder(int orderId) {
    Order* order = orderManager_.findById(orderId);
    if (!order) throw std::runtime_error("Заказ #" + std::to_string(orderId) + " не найден");
    order->handleAction("deliver");
}

void OrderMediator::cancelOrder(int orderId) {
    Order* order = orderManager_.findById(orderId);
    if (!order) throw std::runtime_error("Заказ #" + std::to_string(orderId) + " не найден");
    order->handleAction("cancel");
}

void OrderMediator::releaseReservation(const Order& order) {
    releaseOrderReservation(order);
}

void OrderMediator::shipOrderItems(const Order& order) {
    const Delivery* delivery = order.getDelivery();
    if (!delivery) throw std::runtime_error("Для заказа #" + std::to_string(order.getId()) + " не назначена доставка");
    if (!delivery->isAvailable(order)) {
        throw std::runtime_error("Доставка недоступна для заказа #" + std::to_string(order.getId()));
    }
    (void)delivery->getCost(order);

    for (const auto& item : order.getItems()) {
        if (item->sourceProductId <= 0) continue;
        Product* prod = mainWarehouse_.findById(item->sourceProductId);
        if (!prod) {
            throw std::runtime_error("Критическая ошибка: зарезервированный товар ID " +
                                     std::to_string(item->sourceProductId) + " отсутствует на складе");
        }
        prod->changeQuantity(-item->quantity);
        if (logger_) {
            std::ostringstream oss;
            oss << "warehouse Main: shipped " << item->quantity
                << " units of " << prod->getName() << " (ID=" << prod->getId()
                << ") for order #" << order.getId();
            logger_->log(LogEvent("INFO", "WAREHOUSE", oss.str()));
        }
    }
    releaseOrderReservation(order);
}

void OrderMediator::onOrderStatusChanged(Order& order, OrderStatus oldStatus, OrderStatus newStatus) {
    if (logger_) {
        std::ostringstream oss;
        oss << "order #" << order.getId() << ": status changed to " << statusToString(newStatus)
            << " (" << order << ")";
        logger_->log(LogEvent("INFO", "ORDER", oss.str()));
    }
}

int OrderMediator::getTotalStock() const {
    int total = 0;
    for (const auto& p : mainWarehouse_.getProducts()) total += p->getQuantity().getValue();
    for (const auto& p : backupWarehouse_.getProducts()) total += p->getQuantity().getValue();
    return total;
}

std::string OrderMediator::formatProductsReport() const {
    std::ostringstream oss;
    oss << std::fixed << std::setprecision(2);
    oss << "=== ОСНОВНОЙ СКЛАД (main) ===\n" << mainWarehouse_ << "\n";
    oss << "=== РЕЗЕРВНЫЙ СКЛАД (backup) ===\n" << backupWarehouse_ << "\n";
    return oss.str();
}

std::string OrderMediator::formatOrdersReport() const {
    std::ostringstream oss;
    oss << std::fixed << std::setprecision(2);
    oss << "=== СПИСОК ЗАКАЗОВ ===\n";
    const auto& orders = orderManager_.getAllOrders();
    if (orders.empty()) {
        oss << "  (заказов пока нет)\n";
        return oss.str();
    }
    for (const auto& o : orders) oss << "  " << *o << "\n";
    return oss.str();
}

std::string OrderMediator::formatStatisticsReport() const {
    std::ostringstream oss;
    oss << std::fixed << std::setprecision(2);
    int total = static_cast<int>(orderManager_.getAllOrders().size());
    int paid = orderManager_.getPaidOrdersCount();
    oss << "=== СТАТИСТИКА МАГАЗИНА ===\n"
        << "  Всего заказов: " << total << "\n"
        << "  Оплаченных: " << paid << "\n"
        << "  Уникальных клиентов: " << orderManager_.getUniqueClientsCount() << "\n"
        << "  Оборот: " << (orderManager_.getTurnover().getValue() / 100.0) << " руб.\n";
    return oss.str();
}

std::string OrderMediator::formatSettingsReport() const {
    std::ostringstream oss;
    oss << "=== НАСТРОЙКИ МАГАЗИНА И СКЛАДА ===\n"
        << "  Валюта: RUB, хранение в копейках (int64_t)\n"
        << "  Вместимость складов: main = " << mainWarehouse_.getMaxSize()
        << ", backup = " << backupWarehouse_.getMaxSize() << "\n"
        << "  Лимит активных заказов на клиента: 5\n"
        << "  Доставка: courier (до 20.0 кг, 500.00 руб.), post (до 10.0 кг, 200.00 руб.), pickup (0.00 руб.)\n"
        << "  Акции: discount10, cashback5, freedelivery, gift\n";
    return oss.str();
}
