#pragma once
#include <string>
#include <vector>

namespace vshlang
{
    struct Concept
    {
        std::string id;
        std::string es;
        std::string category;
    };

    std::vector<Concept> load_concepts();
}