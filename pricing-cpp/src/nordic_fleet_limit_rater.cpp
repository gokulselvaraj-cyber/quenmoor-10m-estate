// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_fleet_limit_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicFleetLimitRater::NordicFleetLimitRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic fleet limit");
    }
}

double NordicFleetLimitRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicFleetLimitRater::baseRate(const NordicFleetLimitInput& in) const {
    const double rate = lookup("NORDIC_FLEET_LIMIT.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> NordicFleetLimitRater::validate(const NordicFleetLimitInput& in) const {
    std::vector<std::string> problems;
    if (in.limit_no.empty()) problems.emplace_back("limit no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    return problems;
}

double NordicFleetLimitRater::rateLevyByRoute(const NordicFleetLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_LIMIT.LEVYBYROUTE", 0.95);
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

double NordicFleetLimitRater::rateExcessForTerm(const NordicFleetLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_LIMIT.EXCESSFORTERM", 0.95);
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

double NordicFleetLimitRater::rateReserveByAge(const NordicFleetLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_LIMIT.RESERVEBYAGE", 1.25);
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

double NordicFleetLimitRater::rateCommissionForTerm(const NordicFleetLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_LIMIT.COMMISSIONFORTERM", 0.95);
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

double NordicFleetLimitRater::rateLevyByClass(const NordicFleetLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_LIMIT.LEVYBYCLASS", 0.95);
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

double NordicFleetLimitRater::rateSurcharge(const NordicFleetLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_LIMIT.SURCHARGE", 1.10);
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

double NordicFleetLimitRater::rateExcessByRoute(const NordicFleetLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_LIMIT.EXCESSBYROUTE", 0.95);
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

double NordicFleetLimitRater::rateReserveForPeril(const NordicFleetLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_LIMIT.RESERVEFORPERIL", 1.00);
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

double NordicFleetLimitRater::rateSurchargeForTerm(const NordicFleetLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_LIMIT.SURCHARGEFORTERM", 0.95);
    if (in.line_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicFleetLimitRater::rateReserveByRoute(const NordicFleetLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_LIMIT.RESERVEBYROUTE", 0.85);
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

}  // namespace qnm::pricing
