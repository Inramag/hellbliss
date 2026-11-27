#pragma once

#include <concepts>
#include <type_traits>

namespace hellbliss {
  class Object;
  
  class Script {
    friend class Object;

  public:
    virtual ~Script() = default;
  
    Object& object() { return *object_; }

  protected:
    virtual void start() {}
    virtual void update(float dt) {}

    virtual void render() {}

    Object* object_ = nullptr;
  };

  template<typename T>
  concept ScriptConcept = std::derived_from<T, Script> && !std::is_abstract_v<T> && std::default_initializable<T>;

  template<typename... Ts>
  inline constexpr bool are_unique_v = true;

  template<typename T, typename... Rest>
  inline constexpr bool are_unique_v<T, Rest...> = (!std::is_same_v<T, Rest> && ...) && are_unique_v<Rest...>;

  template<typename... Ts>
  concept ScriptsConcept = (ScriptConcept<Ts> && ...) && are_unique_v<Ts...>;
}
