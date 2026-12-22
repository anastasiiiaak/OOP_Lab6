//
//  Warehouse.cpp
//  OOP4
//
//  Created by Анастасия Калегина on 19.12.2026.
//

#include "Warehouse.h"
#include <algorithm>
#include <stdexcept>
#include <sstream>

Warehouse::Warehouse(size_t maxSize) : maxSize_(maxSize) {
    if (maxSize == 0) throw std::invalid_argument("Размер склада должен быть больше 0");
}

Warehouse::Warehouse(const Warehouse& other)
    : maxSize_(other.maxSize_), logger_(other.logger_) {
    for (const auto& p : other.products_) {
        products_.push_back(p->clone());
    }
}

Warehouse& Warehouse::operator=(const Warehouse& other) {
    if (this != &other) {
        products_.clear();
        maxSize_ = other.maxSize_;
        logger_ = other.logger_;
        for (const auto& p : other.products_) {
            products_.push_back(p->clone());
        }
    }
    return *this;
}

Warehouse::Warehouse(Warehouse&& other) noexcept
    : products_(std::move(other.products_)),
      maxSize_(other.maxSize_),
      logger_(std::move(other.logger_)) {
    other.maxSize_ = 0;
}

Warehouse& Warehouse::operator=(Warehouse&& other) noexcept {
    if (this != &other) {
        products_ = std::move(other.products_);
        maxSize_ = other.maxSize_;
        logger_ = std::move(other.logger_);
        other.maxSize_ = 0;
    }
    return *this;
}

void Warehouse::addProduct(std::unique_ptr<Product> product) {
    if (products_.size() >= maxSize_) throw std::runtime_error("Склад переполнен!");
    if (findById(product->getId()) != nullptr) {
        throw std::runtime_error("Товар с таким ID уже существует на складе!");
    }
    int id = product->getId();
    std::string name = product->getName();
    int qty = product->getQuantity().getValue();
    std::ostringstream oss;
    oss << "warehouse Main: received " << qty << " units of " << name << " (ID=" << id
        << ", " << *product << ")";
    products_.push_back(std::move(product));
    if (logger_) logger_->log(LogEvent("INFO", "WAREHOUSE", oss.str()));
}

bool Warehouse::removeById(int id) {
    auto it = std::remove_if(products_.begin(), products_.end(),
        [id](const auto& p) { return p->getId() == id; });
    if (it != products_.end()) {
        std::ostringstream oss;
        oss << "warehouse Main: removed product ID=" << id;
        products_.erase(it, products_.end());
        if (logger_) logger_->log(LogEvent("INFO", "WAREHOUSE", oss.str()));
        return true;
    }
    return false;
}

void Warehouse::removeByIndex(size_t index) {
    if (index >= products_.size()) throw std::out_of_range("Индекс вне диапазона");
    int id = products_[index]->getId();
    products_.erase(products_.begin() + index);
    if (logger_) {
        std::ostringstream oss;
        oss << "warehouse Main: removed product at index " << index << " (ID=" << id << ")";
        logger_->log(LogEvent("INFO", "WAREHOUSE", oss.str()));
    }
}

void Warehouse::transferProduct(int id, Warehouse& dest) {
    if (this == &dest) throw std::runtime_error("Нельзя переносить товар в тот же склад!");
    auto it = std::find_if(products_.begin(), products_.end(),
        [id](const auto& p) { return p->getId() == id; });
    if (it == products_.end()) throw std::runtime_error("Товар для переноса не найден!");
    if (dest.products_.size() >= dest.maxSize_) throw std::runtime_error("Склад назначения переполнен!");
    if (dest.findById(id) != nullptr) throw std::runtime_error("Дубликат ID в складе назначения!");

    std::ostringstream oss;
    oss << "warehouse Main: transferred product ID=" << id << " to another warehouse (" << *(*it) << ")";
    dest.products_.push_back(std::move(*it));
    products_.erase(it);
    if (logger_) logger_->log(LogEvent("INFO", "WAREHOUSE", oss.str()));
}

Product* Warehouse::findById(int id) const {
    for (const auto& p : products_) {
        if (p->getId() == id) return p.get();
    }
    return nullptr;
}

std::vector<Product*> Warehouse::findByCategory(const std::string& category) const {
    std::vector<Product*> result;
    for (const auto& p : products_) {
        if (p->getCategory() == category) result.push_back(p.get());
    }
    return result;
}
