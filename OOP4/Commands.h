//
//  Commands.h
//  OOP4
//
//  Created by Анастасия Калегина on 19.12.2026.
//
#pragma once
#include <string>
#include <vector>
#include <utility>
#include "ShopFacade.h"

class ICommand {
public:
    virtual ~ICommand() = default;
    virtual std::string execute(ShopFacade& facade) = 0;
};

class AddProductCommand : public ICommand {
    std::string type_; Price price_; int qty_; double weight_;
public:
    AddProductCommand(std::string type, Price price, int qty, double weight)
        : type_(std::move(type)), price_(price), qty_(qty), weight_(weight) {}
    std::string execute(ShopFacade& facade) override { return facade.addProduct(type_, price_, qty_, weight_); }
};

class AddCustomProductCommand : public ICommand {
    std::string type_; std::string name_; Price price_; int qty_; double weight_;
public:
    AddCustomProductCommand(std::string type, std::string name, Price price, int qty, double weight)
        : type_(std::move(type)), name_(std::move(name)), price_(price), qty_(qty), weight_(weight) {}
    std::string execute(ShopFacade& facade) override { return facade.addCustomProduct(type_, name_, price_, qty_, weight_); }
};

class SetPriceCommand : public ICommand {
    int productId_; Price newPrice_;
public:
    SetPriceCommand(int productId, Price newPrice) : productId_(productId), newPrice_(newPrice) {}
    std::string execute(ShopFacade& facade) override { return facade.setProductPrice(productId_, newPrice_); }
};

class ChangeQuantityCommand : public ICommand {
    int productId_; int delta_;
public:
    ChangeQuantityCommand(int productId, int delta) : productId_(productId), delta_(delta) {}
    std::string execute(ShopFacade& facade) override { return facade.changeProductQuantity(productId_, delta_); }
};

class TransferProductCommand : public ICommand {
    int productId_; std::string fromWh_, toWh_;
public:
    TransferProductCommand(int productId, std::string fromWh, std::string toWh)
        : productId_(productId), fromWh_(std::move(fromWh)), toWh_(std::move(toWh)) {}
    std::string execute(ShopFacade& facade) override { return facade.transferProduct(productId_, fromWh_, toWh_); }
};

class RemoveProductCommand : public ICommand {
    int productId_;
public:
    explicit RemoveProductCommand(int productId) : productId_(productId) {}
    std::string execute(ShopFacade& facade) override { return facade.removeProduct(productId_); }
};

class ActivateDiscountCommand : public ICommand {
    std::string type_; int param_;
public:
    ActivateDiscountCommand(std::string type, int param) : type_(std::move(type)), param_(param) {}
    std::string execute(ShopFacade& facade) override { return facade.activateDiscount(type_, param_); }
};

class CreateOrderCommand : public ICommand {
    std::string client_;
    std::vector<std::pair<int, int>> items_;
    std::string deliveryType_;
    std::vector<std::string> discounts_;
public:
    CreateOrderCommand(std::string client, std::vector<std::pair<int, int>> items,
                       std::string deliveryType, std::vector<std::string> discounts)
        : client_(std::move(client)), items_(std::move(items)),
          deliveryType_(std::move(deliveryType)), discounts_(std::move(discounts)) {}
    std::string execute(ShopFacade& facade) override { return facade.createOrder(client_, items_, deliveryType_, discounts_); }
};

class ConfirmPaymentCommand : public ICommand {
    int orderId_;
public:
    explicit ConfirmPaymentCommand(int orderId) : orderId_(orderId) {}
    std::string execute(ShopFacade& facade) override { return facade.confirmPayment(orderId_); }
};

class PackOrderCommand : public ICommand {
    int orderId_;
public:
    explicit PackOrderCommand(int orderId) : orderId_(orderId) {}
    std::string execute(ShopFacade& facade) override { return facade.packOrder(orderId_); }
};

class ShipOrderCommand : public ICommand {
    int orderId_;
public:
    explicit ShipOrderCommand(int orderId) : orderId_(orderId) {}
    std::string execute(ShopFacade& facade) override { return facade.shipOrder(orderId_); }
};

class DeliverOrderCommand : public ICommand {
    int orderId_;
public:
    explicit DeliverOrderCommand(int orderId) : orderId_(orderId) {}
    std::string execute(ShopFacade& facade) override { return facade.deliverOrder(orderId_); }
};

class CancelOrderCommand : public ICommand {
    int orderId_;
public:
    explicit CancelOrderCommand(int orderId) : orderId_(orderId) {}
    std::string execute(ShopFacade& facade) override { return facade.cancelOrder(orderId_); }
};

class ShowProductsCommand : public ICommand {
public:
    std::string execute(ShopFacade& facade) override { return facade.showProducts(); }
};
class ShowOrdersCommand : public ICommand {
public:
    std::string execute(ShopFacade& facade) override { return facade.showOrders(); }
};
class ShowStatisticsCommand : public ICommand {
public:
    std::string execute(ShopFacade& facade) override { return facade.showStatistics(); }
};
class ShowSettingsCommand : public ICommand {
public:
    std::string execute(ShopFacade& facade) override { return facade.showSettings(); }
};
class HelpCommand : public ICommand {
public:
    std::string execute(ShopFacade& facade) override { return facade.getHelp(); }
};

class SetLoggerCommand : public ICommand {
    std::string type_;
    std::string filename_;
public:
    explicit SetLoggerCommand(std::string type, std::string filename = "")
        : type_(std::move(type)), filename_(std::move(filename)) {}
    std::string execute(ShopFacade& facade) override { return facade.setLogger(type_, filename_); }
};

class SetFormatCommand : public ICommand {
    std::string format_;
public:
    explicit SetFormatCommand(std::string format) : format_(std::move(format)) {}
    std::string execute(ShopFacade& facade) override { return facade.setFormat(format_); }
};

class SaveShopCommand : public ICommand {
    std::string filename_;
public:
    explicit SaveShopCommand(std::string filename) : filename_(std::move(filename)) {}
    std::string execute(ShopFacade& facade) override { return facade.saveShop(filename_); }
};

class LoadShopCommand : public ICommand {
    std::string filename_;
public:
    explicit LoadShopCommand(std::string filename) : filename_(std::move(filename)) {}
    std::string execute(ShopFacade& facade) override { return facade.loadShop(filename_); }
};
