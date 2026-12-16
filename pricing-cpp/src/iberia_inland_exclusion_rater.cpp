// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_inland_exclusion_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaInlandExclusionRater::IberiaInlandExclusionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia inland exclusion");
    }
}

double IberiaInlandExclusionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaInlandExclusionRater::baseRate(const IberiaInlandExclusionInput& in) const {
    const double rate = lookup("IBERIA_INLAND_EXCLUSION.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> IberiaInlandExclusionRater::validate(const IberiaInlandExclusionInput& in) const {
    std::vector<std::string> problems;
    if (in.exclusion_no.empty()) problems.emplace_back("exclusion no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    return problems;
}

double IberiaInlandExclusionRater::rateDiscount(const IberiaInlandExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_EXCLUSION.DISCOUNT", 1.00);
    if (in.line_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaInlandExclusionRater::rateBrokerageForPeril(const IberiaInlandExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_EXCLUSION.BROKERAGEFORPERIL", 0.85);
    if (in.quantity > 25000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaInlandExclusionRater::rateExcessByClass(const IberiaInlandExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_EXCLUSION.EXCESSBYCLASS", 1.00);
    if (in.line_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaInlandExclusionRater::rateExcessByAge(const IberiaInlandExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_EXCLUSION.EXCESSBYAGE", 0.95);
    if (in.quantity > 1000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaInlandExclusionRater::rateCommission(const IberiaInlandExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_EXCLUSION.COMMISSION", 0.95);
    if (in.line_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaInlandExclusionRater::rateLevyForPeril(const IberiaInlandExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_EXCLUSION.LEVYFORPERIL", 1.25);
    if (in.line_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaInlandExclusionRater::rateReserveByRoute(const IberiaInlandExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_EXCLUSION.RESERVEBYROUTE", 1.00);
    if (in.quantity > 25000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaInlandExclusionRater::rateLoading(const IberiaInlandExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_EXCLUSION.LOADING", 1.25);
    if (in.quantity > 1000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaInlandExclusionRater::rateLevyByRoute(const IberiaInlandExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_EXCLUSION.LEVYBYROUTE", 1.00);
    if (in.line_count > 1000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
