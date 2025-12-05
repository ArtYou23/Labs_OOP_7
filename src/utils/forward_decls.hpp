#pragma once
#include <memory>

class NPC;
class Bear;
class Bittern;
class Desman;
class IVisitor;
class FightVisitor;
class KillNotifier;
class IObserver;

using NPCptr = std::shared_ptr<NPC>;
using Bearptr = std::shared_ptr<Bear>;
using Bitternptr = std::shared_ptr<Bittern>;
using Desmanptr = std::shared_ptr<Desman>;
using Visitorptr = std::shared_ptr<IVisitor>;