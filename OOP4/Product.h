//
//  Product.h
//  OOP4
//
//  Created by Анастасия Калегина on 19.12.2026.
//
#pragma once
#include <string>
#include <memory>
#include <iostream>
#include "Attributes.h"

class Product {
protected:
    int id_;
    std::string name_;
    Price price_;
    Quantity quantity_;
    Weight weight_;
    std::string category_;
    std::string manufacturer_ = "DefaultBrand";
    std::string baseCharacteristics_ = "Standard";
    static int nextId_;

public:
    Product(std::string name, std::int64_t price, int quantity, double weight, std::string category)
        : name_(std::move(name)), price_(price), quantity_(quantity),
          weight_(weight), category_(std::move(category)) {
        id_ = nextId_++;
    }
    virtual ~Product() = default;

    static int getNextId() { return nextId_; }
    static void setNextId(int val) { nextId_ = val; }

    int getId() const { return id_; }
    std::string getName() const { return name_; }
    Price getPrice() const { return price_; }
    Quantity getQuantity() const { return quantity_; }
    Weight getWeight() const { return weight_; }
    std::string getCategory() const { return category_; }
    std::string getManufacturer() const { return manufacturer_; }
    std::string getBaseCharacteristics() const { return baseCharacteristics_; }

    void forceId(int id) { id_ = id; }
    void setName(std::string newName) { name_ = std::move(newName); }
    void setPrice(const Price& newPrice) { price_ = newPrice; }
    void changeQuantity(int delta) { quantity_.change(delta); }
    void setManufacturer(std::string m) { manufacturer_ = std::move(m); }
    void setBaseCharacteristics(std::string c) { baseCharacteristics_ = std::move(c); }

    virtual std::string getTypeCode() const = 0;
    virtual std::unique_ptr<Product> clone() const = 0;
};

inline std::ostream& operator<<(std::ostream& os, const Product& p) {
    os << "Product[id=" << p.getId()
       << ", name=" << p.getName()
       << ", category=" << p.getCategory()
       << ", price=" << (p.getPrice().getValue() / 100.0) << " RUB"
       << ", qty=" << p.getQuantity().getValue()
       << ", weight=" << p.getWeight().getValue() << " kg]";
    return os;
}

class Electronics : public Product {
public:
    Electronics(std::string name, std::int64_t price, int quantity, double weight)
        : Product(std::move(name), price, quantity, weight, "electronics") {}
};

class Clothing : public Product {
public:
    Clothing(std::string name, std::int64_t price, int quantity, double weight)
        : Product(std::move(name), price, quantity, weight, "clothing") {}
};

class Food : public Product {
public:
    Food(std::string name, std::int64_t price, int quantity, double weight)
        : Product(std::move(name), price, quantity, weight, "food") {}
};

class Smartphone : public Electronics {
public:
    Smartphone(std::int64_t price, int quantity, double weight)
        : Electronics("Смартфон", price, quantity, weight) {}
    std::string getTypeCode() const override { return "smartphone"; }
    std::unique_ptr<Product> clone() const override { return std::make_unique<Smartphone>(*this); }
};

class Laptop : public Electronics {
public:
    Laptop(std::int64_t price, int quantity, double weight)
        : Electronics("Ноутбук", price, quantity, weight) {}
    std::string getTypeCode() const override { return "laptop"; }
    std::unique_ptr<Product> clone() const override { return std::make_unique<Laptop>(*this); }
};

class TShirt : public Clothing {
public:
    TShirt(std::int64_t price, int quantity, double weight)
        : Clothing("Футболка", price, quantity, weight) {}
    std::string getTypeCode() const override { return "tshirt"; }
    std::unique_ptr<Product> clone() const override { return std::make_unique<TShirt>(*this); }
};

class Jacket : public Clothing {
public:
    Jacket(std::int64_t price, int quantity, double weight)
        : Clothing("Куртка", price, quantity, weight) {}
    std::string getTypeCode() const override { return "jacket"; }
    std::unique_ptr<Product> clone() const override { return std::make_unique<Jacket>(*this); }
};

class Milk : public Food {
public:
    Milk(std::int64_t price, int quantity, double weight)
        : Food("Молоко", price, quantity, weight) {}
    std::string getTypeCode() const override { return "milk"; }
    std::unique_ptr<Product> clone() const override { return std::make_unique<Milk>(*this); }
};

class Bread : public Food {
public:
    Bread(std::int64_t price, int quantity, double weight)
        : Food("Хлеб", price, quantity, weight) {}
    std::string getTypeCode() const override { return "bread"; }
    std::unique_ptr<Product> clone() const override { return std::make_unique<Bread>(*this); }
};

class GenericProduct : public Product {
    std::string typeCode_;
public:
    GenericProduct(int id, std::string name, std::string category,
                   std::int64_t price, int quantity, double weight,
                   std::string typeCode = "custom")
        : Product(std::move(name), price, quantity, weight, std::move(category)),
          typeCode_(std::move(typeCode)) {
        id_ = id;
    }

    GenericProduct(std::string name, std::string category,
                   std::int64_t price, int quantity, double weight,
                   std::string typeCode = "custom")
        : Product(std::move(name), price, quantity, weight, std::move(category)),
          typeCode_(std::move(typeCode)) {}

    std::string getTypeCode() const override { return typeCode_; }
    std::unique_ptr<Product> clone() const override {
        return std::make_unique<GenericProduct>(*this);
    }
};
