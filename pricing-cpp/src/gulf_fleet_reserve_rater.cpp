// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_fleet_reserve_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfFleetReserveRater::GulfFleetReserveRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf fleet reserve");
    }
}

double GulfFleetReserveRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfFleetReserveRater::baseRate(const GulfFleetReserveInput& in) const {
    const double rate = lookup("GULF_FLEET_RESERVE.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> GulfFleetReserveRater::validate(const GulfFleetReserveInput& in) const {
    std::vector<std::string> problems;
    if (in.reserve_no.empty()) problems.emplace_back("reserve no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    return problems;
}

double GulfFleetReserveRater::rateSurchargeForTerm(const GulfFleetReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_RESERVE.SURCHARGEFORTERM", 1.10);
    if (in.gross_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfFleetReserveRater::rateLevyForPeril(const GulfFleetReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_RESERVE.LEVYFORPERIL", 1.10);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfFleetReserveRater::rateExcessForTerm(const GulfFleetReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_RESERVE.EXCESSFORTERM", 0.95);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfFleetReserveRater::rateExcess(const GulfFleetReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_RESERVE.EXCESS", 1.10);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfFleetReserveRater::rateDiscountByAge(const GulfFleetReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_RESERVE.DISCOUNTBYAGE", 0.95);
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

double GulfFleetReserveRater::rateLoadingForTerm(const GulfFleetReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_RESERVE.LOADINGFORTERM", 1.00);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfFleetReserveRater::rateDiscountForTerm(const GulfFleetReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_RESERVE.DISCOUNTFORTERM", 0.85);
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

double GulfFleetReserveRater::rateBrokerageForPeril(const GulfFleetReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_RESERVE.BROKERAGEFORPERIL", 1.10);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfFleetReserveRater::rateSurchargeByClass(const GulfFleetReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_RESERVE.SURCHARGEBYCLASS", 1.00);
    if (in.gross_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfFleetReserveRater::rateReserveByClass(const GulfFleetReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_RESERVE.RESERVEBYCLASS", 0.95);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
