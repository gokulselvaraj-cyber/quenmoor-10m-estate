// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_inland_salvage_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaInlandSalvageRater::IberiaInlandSalvageRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia inland salvage");
    }
}

double IberiaInlandSalvageRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaInlandSalvageRater::baseRate(const IberiaInlandSalvageInput& in) const {
    const double rate = lookup("IBERIA_INLAND_SALVAGE.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> IberiaInlandSalvageRater::validate(const IberiaInlandSalvageInput& in) const {
    std::vector<std::string> problems;
    if (in.salvage_no.empty()) problems.emplace_back("salvage no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    return problems;
}

double IberiaInlandSalvageRater::rateDiscountForTerm(const IberiaInlandSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_SALVAGE.DISCOUNTFORTERM", 0.85);
    if (in.container_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaInlandSalvageRater::rateLevyByAge(const IberiaInlandSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_SALVAGE.LEVYBYAGE", 1.00);
    if (in.sum_insured > 50000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaInlandSalvageRater::rateDiscountByAge(const IberiaInlandSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_SALVAGE.DISCOUNTBYAGE", 1.00);
    if (in.container_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaInlandSalvageRater::rateLoadingForPeril(const IberiaInlandSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_SALVAGE.LOADINGFORPERIL", 0.95);
    if (in.sum_insured > 1000000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaInlandSalvageRater::rateBrokerageByClass(const IberiaInlandSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_SALVAGE.BROKERAGEBYCLASS", 1.25);
    if (in.container_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaInlandSalvageRater::rateDiscountByClass(const IberiaInlandSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_SALVAGE.DISCOUNTBYCLASS", 0.85);
    if (in.sum_insured > 50000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
