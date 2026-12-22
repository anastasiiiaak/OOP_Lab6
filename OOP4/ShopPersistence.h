//
//  ShopPersistence.h
//  OOP4
//
//  Created by Анастасия Калегина on 21.12.2026.
//

#pragma once
#include <string>
#include "OrderMediator.h"
#include "ShopMemento.h"

class ShopSaver {
public:
    void save(const OrderMediator& mediator, const std::string& filename) const;
};

class ShopLoader {
public:
    ShopMemento load(const std::string& filename) const;
};
