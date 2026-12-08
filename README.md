# Traversal — Unreal Engine 5 Gameplay Project

**Traversal** — учебно-практический проект на Unreal Engine 5.5, разрабатываемый на C++ с использованием Blueprint. Проект посвящён изучению Gameplay Programming, GAS и построению расширяемой архитектуры игровых систем.

## Technologies

- Unreal Engine 5.5
- C++ / Blueprint
- Gameplay Ability System (GAS)
- Gameplay Effects, Gameplay Tags, Attribute Sets
- Gameplay Ability Execution Calculations
- Niagara
- Motion Warping
- Root Motion
- Actor Components
- Data Assets

---

## Implemented Systems

### 1. Traversal System

Система расширенного перемещения персонажа с использованием GAS и Motion Warping.

- **Vaulting** — преодоление невысоких препятствий.
- **Mantling** — взбирание на поверхности.
- Обнаружение и проверка препятствий с помощью трассировок.
- Управление перемещением через Gameplay Abilities.
- Интеграция Animation Montage и Root Motion.
- Адаптация анимаций к препятствиям с помощью Motion Warping.
- Настройка параметров перемещения через данные.

### 2. Combat System (GAS)

Боевая система построена на Gameplay Ability System и разделена на независимые компоненты.

- Интеграция ASC в персонажа и противников.
- Система Health и Mana.
- Управление способностями через Gameplay Abilities.
- Расход ресурсов и перезарядка через Gameplay Effects.
- Использование Gameplay Tags для способностей, состояний и типов урона.
- Настройка параметров способностей через Data Assets.

**Основные компоненты:**

 Component / Class | Responsibility 

 `ATraversalCharacter`  Основной игровой персонаж 
 `UAtackComponent`  Управление атакующими способностями 
 `UCombatAttributeSet`  Боевые характеристики 
 `UStatusEffectComponent`  Обработка статусных эффектов 
 `UAbilitySystemComponent`  Управление GAS 

### 3. Fireball Ability

Первая полноценная атакующая способность на базе GAS.

**Gameplay:**
- Реализация `GA_Fireball`.
- Создание и запуск снаряда через `AFireballProjectile`.
- Управление скоростью и временем жизни через Data Asset.
- Обработка столкновений и нанесение урона.
- Передача параметров урона через SetByCaller.
- Расход маны и перезарядка способности через Gameplay Effects.

**Damage Calculation:**

Итоговый урон рассчитывается с учётом бонуса атакующего и сопротивления цели:

`FinalDamage = BaseDamage * (1 + FireDamageBonus) * (1 - FireResistance / 100)`

Для расчёта используется собственный `UDamageExecution`, наследующий `UGameplayEffectExecutionCalculation`.

### 4. Burning System

Система накопления огненного воздействия и последующего поджигания цели.

- Накопление `BurnBuildup` при попадании огненного снаряда.
- Уменьшение накопления со временем через Gameplay Effect.
- Проверка сопротивления огню.
- Расчёт вероятности поджога и длительности горения.
- Применение `GE_Burning`.
- Периодический урон во время горения.
- Отслеживание изменений атрибутов через Gameplay Attribute Change Delegate.

Сопротивление огню влияет на вероятность поджога, длительность горения и итоговый урон.

### 5. Niagara Visual Effects

Реализованы визуальные эффекты для Fireball Ability с использованием Niagara.

- Визуализация летящего огненного снаряда.
- Эффект взрыва при столкновении.
- Использование Niagara для создания и настройки частиц.
- Разделение визуальной составляющей снаряда и игровой логики projectile.

---

## Architecture

В проекте используются интерфейсы, Actor Components и GAS для разделения ответственности между игровыми системами.

Основные архитектурные решения:

- **IAbilitySystemInterface** — унифицированный доступ к ASC персонажа и противников.
- **Actor Components** — разделение боевой логики и обработки статусных эффектов.
- **Gameplay Tags** — идентификация способностей, состояний и типов урона.
- **Gameplay Effects** — управление характеристиками, ресурсами и эффектами.
- **Attribute Delegates** — отслеживание изменений характеристик без постоянного Tick.
- **Data Assets** — настройка параметров способностей и снарядов без изменения C++ логики.
- **Gameplay Effect Context** — передача информации об источнике эффекта и атакующем.


## Planned Features

- IceBall Ability.
- Дополнительные типы урона и сопротивлений.
- Взаимодействие между статусными эффектами.
- Расширение системы Gameplay Cues.
- Анимации и звуковое сопровождение способностей.
- Дальнейшее развитие Niagara Effects.
- Улучшение архитектуры и масштабируемости боевой системы.

---

## Project Focus

**Gameplay Programming · C++ · Unreal Engine 5 · GAS · Gameplay Architecture · Niagara**