// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_inland_hold_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicInlandHoldRater::NordicInlandHoldRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic inland hold");
    }
}

double NordicInlandHoldRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicInlandHoldRater::baseRate(const NordicInlandHoldInput& in) const {
    const double rate = lookup("NORDIC_INLAND_HOLD.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> NordicInlandHoldRater::validate(const NordicInlandHoldInput& in) const {
    std::vector<std::string> problems;
    if (in.hold_no.empty()) problems.emplace_back("hold no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    return problems;
}

double NordicInlandHoldRater::rateReserve(const NordicInlandHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_HOLD.RESERVE", 0.95);
    if (in.line_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandHoldRater::rateSurchargeByRoute(const NordicInlandHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_HOLD.SURCHARGEBYROUTE", 0.95);
    if (in.tax_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandHoldRater::rateCommissionByAge(const NordicInlandHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_HOLD.COMMISSIONBYAGE", 1.00);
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

double NordicInlandHoldRater::rateLoadingByRoute(const NordicInlandHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_HOLD.LOADINGBYROUTE", 1.00);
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

double NordicInlandHoldRater::rateLevyByClass(const NordicInlandHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_HOLD.LEVYBYCLASS", 1.00);
    if (in.container_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandHoldRater::rateLevy(const NordicInlandHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_HOLD.LEVY", 0.95);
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

double NordicInlandHoldRater::rateDiscountByRoute(const NordicInlandHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_HOLD.DISCOUNTBYROUTE", 1.25);
    if (in.line_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandHoldRater::rateExcessByAge(const NordicInlandHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_HOLD.EXCESSBYAGE", 0.85);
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

double NordicInlandHoldRater::rateCommissionByRoute(const NordicInlandHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_HOLD.COMMISSIONBYROUTE", 1.00);
    if (in.container_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandHoldRater::rateSurchargeByAge(const NordicInlandHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_HOLD.SURCHARGEBYAGE", 0.85);
    if (in.container_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandHoldRater::rateBrokerageForTerm(const NordicInlandHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_HOLD.BROKERAGEFORTERM", 0.85);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandHoldRater::rateReserveByClass(const NordicInlandHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_HOLD.RESERVEBYCLASS", 1.00);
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

double NordicInlandHoldRater::rateSurcharge(const NordicInlandHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_HOLD.SURCHARGE", 1.00);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
