// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_cargo_excess_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerCargoExcessRater::AmerCargoExcessRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer cargo excess");
    }
}

double AmerCargoExcessRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerCargoExcessRater::baseRate(const AmerCargoExcessInput& in) const {
    const double rate = lookup("AMER_CARGO_EXCESS.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> AmerCargoExcessRater::validate(const AmerCargoExcessInput& in) const {
    std::vector<std::string> problems;
    if (in.excess_no.empty()) problems.emplace_back("excess no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    return problems;
}

double AmerCargoExcessRater::rateReserveByAge(const AmerCargoExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_EXCESS.RESERVEBYAGE", 0.85);
    if (in.line_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerCargoExcessRater::rateExcessForTerm(const AmerCargoExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_EXCESS.EXCESSFORTERM", 1.10);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerCargoExcessRater::rateLevyForPeril(const AmerCargoExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_EXCESS.LEVYFORPERIL", 1.10);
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

double AmerCargoExcessRater::rateSurchargeByAge(const AmerCargoExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_EXCESS.SURCHARGEBYAGE", 1.00);
    if (in.quantity > 25000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerCargoExcessRater::rateReserveForPeril(const AmerCargoExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_EXCESS.RESERVEFORPERIL", 1.25);
    if (in.line_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerCargoExcessRater::rateSurchargeForPeril(const AmerCargoExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_EXCESS.SURCHARGEFORPERIL", 0.85);
    if (in.line_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerCargoExcessRater::rateBrokerageByClass(const AmerCargoExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_EXCESS.BROKERAGEBYCLASS", 0.95);
    if (in.line_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
