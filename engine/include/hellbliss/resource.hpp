#pragma once

#include <string>

namespace hellbliss {
  class Resource {
  public:
    enum struct Type {
      Shader, Texture
    };
    
    const std::string id;
    const Type type;

    const std::string path;

    bool initialized() const;

    virtual bool reload() = 0;
    virtual void unload() = 0;

    virtual ~Resource() = default;

  protected:
    Resource(std::string id, Type type, std::string path) : id(std::move(id)), type(type), path(std::move(path)) {}
    
    bool initialized_ = false;
  };
}
