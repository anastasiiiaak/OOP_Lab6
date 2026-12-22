# ЛР 6 — параметризация: правила и число участников

C++17, Xcode (macOS). Запуск: открыть проект, Cmd+B, Cmd+R. В начале идут 5 сценариев: B2C с 1 оператором, B2B с 1 оператором, B2C с 2 операторами, смена статусов заказа, победа/поражение.

## Шаблон и Singleton
`ShopSystem<Rules, OperatorsCount>` — шаблонный Singleton. `getInstance()` возвращает единственный экземпляр, копирование и присваивание запрещены, `resetInstance()` сбрасывает сессию. Для `OperatorsCount == 2` сделана частичная специализация: ходы чередуются, очки считаются раздельно.

## Правила
`BusinessRules` — общий интерфейс.
- `B2CRules`: 12 товаров по 3 шт, бюджет 100 000 руб., победа — 20 оплаченных заказов.
- `B2BRules`: 4 товара крупными партиями, бюджет 1 000 000 руб., победа — оборот 500 000 руб.

## Состояние заказа
Паттерн «Состояние»: `OrderState` и классы `CreatedState`, `PaidState`, `PackedState`, `ShippedState`, `DeliveredState`, `CancelledState`. `Order::handleAction` делегирует действие текущему состоянию. Отмена до `SHIPPED` возвращает резерв один раз.

## Команды
В цепочку добавлены `start_simulation`, `next_turn`, `end_simulation`; остальные команды из ЛР3–4. Логирование — через `LoggingProxy`, сохранение/загрузка — через Memento.

## Единицы
Цены в копейках (`int64_t`), ввод в рублях; вес в кг (`double`), для кеша доставки переводится в граммы. Лимит — 5 активных заказов на клиента.

## Пример
```text
start_simulation
create order "Клиент1" 1:1 courier
confirm payment 1
pack order 1
ship order 1
deliver order 1
next_turn
end_simulation
