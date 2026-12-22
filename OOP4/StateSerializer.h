//
//  StateSerializer.h
//  OOP4
//
//  Created by Анастасия Калегина on 21.12.2026.
//

#pragma once
#include "ShopMemento.h"

class OrderMediator;

class StateSerializer {
public:
    static ShopMemento createMemento(const OrderMediator& mediator);
    static void restore(OrderMediator& mediator, const ShopMemento& memento);
};
