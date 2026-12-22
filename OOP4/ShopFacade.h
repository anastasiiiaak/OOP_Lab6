//
//  ShopFacade.h
//  OOP4
//
//  Created by Анастасия Калегина on 19.12.2026.
//
#pragma once
#include <string>
#include <vector>
#include <utility>
#include <memory>
#include "OrderMediator.h"
#include "Logging.h"

class ShopFacade {
    OrderMediator& mediator_;
    std::shared_ptr<LoggingProxy> loggerProxy_;
public:
    explicit ShopFacade(OrderMediator& mediator, std::shared_ptr<LoggingProxy> loggerProxy)
        : mediator_(mediator), loggerProxy_(std::move(loggerProxy)) {
        mediator_.setLogger(loggerProxy_);
    }

    std::shared_ptr<LoggingProxy> getLoggerProxy() const { return loggerProxy_; }

    std::string logUserAction(const std::string& command);

    std::string addProduct(const std::string& type, Price price, int qty, double weight);
    std::string addCustomProduct(const std::string& type, const std::string& name, Price price, int qty, double weight);
    std::string setProductPrice(int productId, Price newPrice);
    std::string changeProductQuantity(int productId, int delta);
    std::string transferProduct(int productId, const std::string& fromWh, const std::string& toWh);
    std::string removeProduct(int productId);
    std::string activateDiscount(const std::string& type, int param);

    std::string createOrder(const std::string& client,
                            const std::vector<std::pair<int, int>>& itemsSpec,
                            const std::string& deliveryType,
                            const std::vector<std::string>& discountCodes);
    std::string confirmPayment(int orderId);
    std::string packOrder(int orderId);
    std::string shipOrder(int orderId);
    std::string deliverOrder(int orderId);
    std::string cancelOrder(int orderId);

    std::string showProducts() const;
    std::string showOrders() const;
    std::string showStatistics() const;
    std::string showSettings() const;
    std::string getHelp() const;

    std::string setLogger(const std::string& type, const std::string& filename = "");
    std::string setFormat(const std::string& formatType);

    std::string saveShop(const std::string& filename);
    std::string loadShop(const std::string& filename);
};
