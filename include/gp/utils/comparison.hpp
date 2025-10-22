#pragma once

#include <cstddef>
#include <cassert>
#include <gp/utils/random_generator.hpp>
#include <emp/base/vector.hpp>

namespace gp::utils {

    inline bool dominates(const emp::vector<double>& a, const emp::vector<double>& b)
    {
        assert(!a.empty() && a.size() == b.size());

        bool strictly_better = false;
        for (std::size_t i = 0; i < a.size(); ++i)
        {
            if (a[i] < b[i]) return false;
            if (a[i] > b[i]) strictly_better = true;
        }
        return strictly_better;
    }

    double computeRMSE(const emp::vector<double>& errors)
    {
        double sum_sq = 0.0;
        for (double e : errors)
            sum_sq += e * e;
        return std::sqrt(sum_sq / errors.size());
    }

}
