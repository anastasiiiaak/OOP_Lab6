//
//  StateSerializer.cpp
//  OOP4
//
//  Created by Анастасия Калегина on 21.12.2026.
//
#include "StateSerializer.h"
#include "OrderMediator.h"
#include "Order.h"
#include "Warehouse.h"
#include "Product.h"
#include "DeliveryProxy.h"
#include <stdexcept>
#include <algorithm>
#include <sstream>

static OrderStatus parseOrderStatus(const std::string& s) {
    if (s == "CREATED" || s == "PENDING") return OrderStatus::CREATED;
    if (s == "PAID") return OrderStatus::PAID;
    if (s == "PACKED") return OrderStatus::PACKED;
    if (s == "SHIPPED") return OrderStatus::SHIPPED;
    if (s == "DELIVERED") return OrderStatus::DELIVERED;
    if (s == "CANCELLED") return OrderStatus::CANCELLED;
    throw std::runtime_error("Неизвестный статус заказа в файле: " + s);
}

ShopMemento StateSerializer::createMemento(const OrderMediator& mediator) {
    std::vector<ProductData> products;
    std::vector<WarehouseStockData> stock;
    std::vector<OrderData> orders;
    std::vector<DiscountData> discounts;
    ShopSettingsData settings;

    auto collectWh = [&](const Warehouse& wh, const std::string& whId) {
        for (const auto& p : wh.getProducts()) {
            ProductData pd;
            pd.id = p->getId();
            pd.type = p->getTypeCode();
            pd.name = p->getName();
            pd.category = p->getCategory();
            pd.price = p->getPrice().getValue();
            pd.quantity = p->getQuantity().getValue();
            pd.weight = p->getWeight().getValue();
            pd.manufacturer = p->getManufacturer();
            pd.baseCharacteristics = p->getBaseCharacteristics();
            products.push_back(pd);

            WarehouseStockData sd;
            sd.warehouseId = whId;
            sd.productId = p->getId();
            sd.quantity = p->getQuantity().getValue();
            sd.reserved = (whId == "main") ? mediator.getReservedQtyForMemento(p->getId()) : 0;
            stock.push_back(sd);
        }
    };

    collectWh(mediator.mainWarehouse_, "main");
    collectWh(mediator.backupWarehouse_, "backup");

    for (const auto& o : mediator.orderManager_.orders_) {
        OrderData od;
        od.id = o->getId();
        od.customer = o->getClient();
        od.status = statusToString(o->getStatus());
        od.deliveryType = o->getDeliveryType();
        od.paidAmount = o->getPaidAmount().getValue();
        od.goodsPrice = o->getGoodsPrice().getValue();
        od.deliveryCost = o->getDeliveryCost().getValue();
        od.cashback = o->getCashback().getValue();
        od.isPaid = o->isPaid();
        od.hasGift = o->hasGift();
        od.createdAt = o->getCreatedAt();
        od.appliedDiscounts = o->getDiscountCodes();

        for (const auto& it : o->getItems()) {
            OrderItemData idata;
            idata.productId = it->sourceProductId;
            idata.quantity = it->quantity;
            idata.priceAtOrder = it->productSnapshot->getPrice().getValue();
            idata.name = it->productSnapshot->getName();
            idata.type = it->productSnapshot->getTypeCode();
            idata.category = it->productSnapshot->getCategory();
            idata.weight = it->productSnapshot->getWeight().getValue();
            idata.isGift = (it->sourceProductId == -1);
            od.items.push_back(idata);
        }
        orders.push_back(od);
    }

    for (const auto& code : mediator.activeDiscounts_) {
        DiscountData d;
        d.type = code;
        if (code == "discount10") d.percent = 10;
        else if (code == "cashback5") { d.percent = 5; d.cashbackRate = 5; }
        d.isActive = true;
        d.validUntil = "none";
        discounts.push_back(d);
    }

    settings.maxActiveOrders = 5;
    settings.warehouseLoadLimit = mediator.mainWarehouse_.getMaxSize();
    settings.backupWarehouseLimit = mediator.backupWarehouse_.getMaxSize();
    settings.defaultDeliveryType = "courier";
    settings.region = "RU";
    settings.vatRate = 20.0;

    return ShopMemento(std::move(products), std::move(stock), std::move(orders),
                       std::move(discounts), settings,
                       Product::getNextId(), mediator.orderManager_.getNextId(),
                       1, "");
}

void StateSerializer::restore(OrderMediator& mediator, const ShopMemento& m) {
    mediator.mainWarehouse_.clear();
    mediator.backupWarehouse_.clear();
    mediator.orderManager_.clear();
    mediator.reservedQuantities_.clear();

    for (const auto& pd : m.getProductsData()) {
        auto p = std::make_unique<GenericProduct>(pd.id, pd.name, pd.category, pd.price, pd.quantity, pd.weight, pd.type);
        p->setManufacturer(pd.manufacturer);
        p->setBaseCharacteristics(pd.baseCharacteristics);

        std::string target = "main";
        for (const auto& s : m.getWarehouseStock()) {
            if (s.productId == pd.id) { target = s.warehouseId; break; }
        }
        if (target == "backup") mediator.backupWarehouse_.addProduct(std::move(p));
        else mediator.mainWarehouse_.addProduct(std::move(p));
    }

    for (const auto& s : m.getWarehouseStock()) {
        if (s.warehouseId == "main" && s.reserved > 0) {
            mediator.reservedQuantities_[s.productId] = s.reserved;
        }
    }

    Product::setNextId(m.getNextProductId());

    int maxOrderId = 0;
    for (const auto& od : m.getOrdersData()) {
        auto order = std::make_unique<Order>(od.id, od.customer);
        order->setCreatedAt(od.createdAt);
        order->setDeliveryType(od.deliveryType);
        order->setContext(&mediator);
        order->setLogger(mediator.logger_);

        for (const auto& it : od.items) {
            if (it.isGift) {
                order->restoreGift(std::make_unique<Milk>(0, 1, 0.0));
            } else {
                auto snap = std::make_unique<GenericProduct>(it.productId, it.name, it.category,
                                                             it.priceAtOrder, 1, it.weight, it.type);
                order->addItem(it.productId, std::move(snap), it.quantity);
            }
        }

        if (!od.deliveryType.empty() && od.deliveryType != "none") {
            order->setDelivery(mediator.createDeliveryWithProxy(od.deliveryType));
        }

        for (const auto& code : od.appliedDiscounts) {
            order->applyDiscount(mediator.createDiscount(code));
            order->addDiscountCode(code);
        }

        order->restoreStatus(parseOrderStatus(od.status));
        order->setGoodsPrice(Price(od.goodsPrice));
        order->setDeliveryCost(Price(od.deliveryCost));
        order->setCashback(Price(od.cashback));
        order->setPaidAmount(Price(od.paidAmount));
        order->setIsPaid(od.isPaid);
        order->setHasGift(od.hasGift);
        order->setIsRefunded(od.status == "CANCELLED" && od.isPaid);

        order->addObserver(&mediator.observer_);
        maxOrderId = std::max(maxOrderId, od.id);
        mediator.orderManager_.orders_.push_back(std::move(order));
    }

    mediator.orderManager_.setNextId(std::max(m.getNextOrderId(), maxOrderId + 1));

    mediator.activeDiscounts_.clear();
    for (const auto& d : m.getActiveDiscounts()) {
        if (d.isActive) mediator.activeDiscounts_.push_back(d.type);
    }

    mediator.mainWarehouse_.setMaxSize(m.getShopSettings().warehouseLoadLimit);
    mediator.backupWarehouse_.setMaxSize(m.getShopSettings().backupWarehouseLimit);

    if (mediator.logger_) {
        mediator.logger_->log(LogEvent("INFO", "LOAD", "State restored from memento"));
    }
}
