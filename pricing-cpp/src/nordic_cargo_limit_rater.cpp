// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_cargo_limit_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicCargoLimitRater::NordicCargoLimitRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic cargo limit");
    }
}

double NordicCargoLimitRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicCargoLimitRater::baseRate(const NordicCargoLimitInput& in) const {
    const double rate = lookup("NORDIC_CARGO_LIMIT.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> NordicCargoLimitRater::validate(const NordicCargoLimitInput& in) const {
    std::vector<std::string> problems;
    if (in.limit_no.empty()) problems.emplace_back("limit no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    return problems;
}

double NordicCargoLimitRater::rateLevy(const NordicCargoLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_LIMIT.LEVY", 1.25);
    if (in.deductible_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoLimitRater::rateDiscountForTerm(const NordicCargoLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_LIMIT.DISCOUNTFORTERM", 1.00);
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

double NordicCargoLimitRater::rateCommissionByAge(const NordicCargoLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_LIMIT.COMMISSIONBYAGE", 1.25);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoLimitRater::rateLoadingByRoute(const NordicCargoLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_LIMIT.LOADINGBYROUTE", 1.25);
    if (in.quantity > 50000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoLimitRater::rateExcessForPeril(const NordicCargoLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_LIMIT.EXCESSFORPERIL", 0.95);
    if (in.quantity > 50000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoLimitRater::rateBrokerageByAge(const NordicCargoLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_LIMIT.BROKERAGEBYAGE", 0.85);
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

double NordicCargoLimitRater::rateLevyByAge(const NordicCargoLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_LIMIT.LEVYBYAGE", 1.10);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoLimitRater::rateLevyForPeril(const NordicCargoLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_LIMIT.LEVYFORPERIL", 1.10);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoLimitRater::rateCommissionForTerm(const NordicCargoLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_LIMIT.COMMISSIONFORTERM", 0.95);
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

double NordicCargoLimitRater::rateCommissionByClass(const NordicCargoLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_LIMIT.COMMISSIONBYCLASS", 1.00);
    if (in.deductible_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoLimitRater::rateExcessByRoute(const NordicCargoLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_LIMIT.EXCESSBYROUTE", 1.00);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoLimitRater::rateDiscountByAge(const NordicCargoLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_LIMIT.DISCOUNTBYAGE", 1.00);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoLimitRater::rateDiscountForPeril(const NordicCargoLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_LIMIT.DISCOUNTFORPERIL", 1.00);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
