#ifndef COMA_GENERATOR_H_
#define COMA_GENERATOR_H_

#include <vector>
#include "Theme.h"

namespace Coma {
class Generator {
public:

    inline void addTheme(RefCountPtr<Theme> theme) {
        m_themes.push_back(theme);
    }

    void generate();

private:
    std::vector<RefCountPtr<Theme>> m_themes;
};
}

#endif