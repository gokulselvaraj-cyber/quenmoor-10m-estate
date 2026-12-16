// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/inland_treaty_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

InlandTreatyRater::InlandTreatyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for inland treaty");
    }
}

double InlandTreatyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double InlandTreatyRater::baseRate(const InlandTreatyInput& in) const {
    const double rate = lookup("INLAND_TREATY.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> InlandTreatyRater::validate(const InlandTreatyInput& in) const {
    std::vector<std::string> problems;
    if (in.treaty_no.empty()) problems.emplace_back("treaty no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    return problems;
}

double InlandTreatyRater::rateReserve(const InlandTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_TREATY.RESERVE", 1.10);
    if (in.priority > 50000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandTreatyRater::rateCommissionForTerm(const InlandTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_TREATY.COMMISSIONFORTERM", 1.00);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandTreatyRater::rateReserveForTerm(const InlandTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_TREATY.RESERVEFORTERM", 0.95);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandTreatyRater::rateExcessForPeril(const InlandTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_TREATY.EXCESSFORPERIL", 1.00);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandTreatyRater::rateLevyForTerm(const InlandTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_TREATY.LEVYFORTERM", 0.95);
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

double InlandTreatyRater::rateLoadingForPeril(const InlandTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_TREATY.LOADINGFORPERIL", 1.25);
    if (in.container_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandTreatyRater::rateLoadingByAge(const InlandTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_TREATY.LOADINGBYAGE", 1.10);
    if (in.container_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
