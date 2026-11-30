#include <hellbliss/resource.hpp>

namespace hellbliss {
  bool Resource::initialized() const {
    return initialized_;
  }
}
