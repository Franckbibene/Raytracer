#pragma once
#include <vector>
#include <functional>
#include <algorithm>
#include <limits>

class SDF {
    public:
        using SDFType = std::function<float(float, float, float)>;

        void add(const SDFType& sdf) {
            _sdfs.push_back(sdf);
        }

        float operator()(float x, float y, float z) const {
            float d = std::numeric_limits<float>::max();
            for (const auto& sdf : _sdfs)
            d = std::min(d, sdf(x, y, z));
            return d;
        }

    private:
        std::vector<SDFType> _sdfs;
};