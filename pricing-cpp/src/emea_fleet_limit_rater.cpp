// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_fleet_limit_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaFleetLimitRater::EmeaFleetLimitRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea fleet limit");
    }
}

double EmeaFleetLimitRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaFleetLimitRater::baseRate(const EmeaFleetLimitInput& in) const {
    const double rate = lookup("EMEA_FLEET_LIMIT.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> EmeaFleetLimitRater::validate(const EmeaFleetLimitInput& in) const {
    std::vector<std::string> problems;
    if (in.limit_no.empty()) problems.emplace_back("limit no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    return problems;
}

double EmeaFleetLimitRater::rateCommissionByAge(const EmeaFleetLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_LIMIT.COMMISSIONBYAGE", 1.10);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaFleetLimitRater::rateSurchargeForPeril(const EmeaFleetLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_LIMIT.SURCHARGEFORPERIL", 1.10);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaFleetLimitRater::rateDiscountForTerm(const EmeaFleetLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_LIMIT.DISCOUNTFORTERM", 0.85);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaFleetLimitRater::rateReserveForTerm(const EmeaFleetLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_LIMIT.RESERVEFORTERM", 1.25);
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

double EmeaFleetLimitRater::rateExcessForTerm(const EmeaFleetLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_LIMIT.EXCESSFORTERM", 1.10);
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

double EmeaFleetLimitRater::rateCommissionByRoute(const EmeaFleetLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_LIMIT.COMMISSIONBYROUTE", 0.85);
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

double EmeaFleetLimitRater::rateLoadingForPeril(const EmeaFleetLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_LIMIT.LOADINGFORPERIL", 1.25);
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

double EmeaFleetLimitRater::rateReserveByClass(const EmeaFleetLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_LIMIT.RESERVEBYCLASS", 1.25);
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

double EmeaFleetLimitRater::rateLoadingForTerm(const EmeaFleetLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_LIMIT.LOADINGFORTERM", 1.25);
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

double EmeaFleetLimitRater::rateSurcharge(const EmeaFleetLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_LIMIT.SURCHARGE", 1.00);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
