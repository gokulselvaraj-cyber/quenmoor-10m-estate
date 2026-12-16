// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/hull_treaty_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

HullTreatyRater::HullTreatyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for hull treaty");
    }
}

double HullTreatyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double HullTreatyRater::baseRate(const HullTreatyInput& in) const {
    const double rate = lookup("HULL_TREATY.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> HullTreatyRater::validate(const HullTreatyInput& in) const {
    std::vector<std::string> problems;
    if (in.treaty_no.empty()) problems.emplace_back("treaty no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    return problems;
}

double HullTreatyRater::rateLevyForPeril(const HullTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_TREATY.LEVYFORPERIL", 1.00);
    if (in.container_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double HullTreatyRater::rateExcessForPeril(const HullTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_TREATY.EXCESSFORPERIL", 1.10);
    if (in.container_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double HullTreatyRater::rateBrokerageForTerm(const HullTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_TREATY.BROKERAGEFORTERM", 1.10);
    if (in.reserve_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double HullTreatyRater::rateExcessForTerm(const HullTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_TREATY.EXCESSFORTERM", 1.10);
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

double HullTreatyRater::rateLoadingByAge(const HullTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_TREATY.LOADINGBYAGE", 0.85);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double HullTreatyRater::rateSurcharge(const HullTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_TREATY.SURCHARGE", 0.85);
    if (in.reserve_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double HullTreatyRater::rateLevyByClass(const HullTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_TREATY.LEVYBYCLASS", 0.95);
    if (in.sum_insured > 1000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double HullTreatyRater::rateCommission(const HullTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_TREATY.COMMISSION", 0.95);
    if (in.container_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
