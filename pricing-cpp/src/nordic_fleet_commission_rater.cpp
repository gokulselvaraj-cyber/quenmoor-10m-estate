// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_fleet_commission_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicFleetCommissionRater::NordicFleetCommissionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic fleet commission");
    }
}

double NordicFleetCommissionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicFleetCommissionRater::baseRate(const NordicFleetCommissionInput& in) const {
    const double rate = lookup("NORDIC_FLEET_COMMISSION.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> NordicFleetCommissionRater::validate(const NordicFleetCommissionInput& in) const {
    std::vector<std::string> problems;
    if (in.commission_no.empty()) problems.emplace_back("commission no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    return problems;
}

double NordicFleetCommissionRater::rateLevyByAge(const NordicFleetCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_COMMISSION.LEVYBYAGE", 0.85);
    if (in.net_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicFleetCommissionRater::rateExcessByClass(const NordicFleetCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_COMMISSION.EXCESSBYCLASS", 1.10);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicFleetCommissionRater::rateSurchargeByAge(const NordicFleetCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_COMMISSION.SURCHARGEBYAGE", 1.10);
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

double NordicFleetCommissionRater::rateExcessByAge(const NordicFleetCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_COMMISSION.EXCESSBYAGE", 1.25);
    if (in.net_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicFleetCommissionRater::rateLevy(const NordicFleetCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_COMMISSION.LEVY", 0.95);
    if (in.net_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicFleetCommissionRater::rateDiscountForPeril(const NordicFleetCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_COMMISSION.DISCOUNTFORPERIL", 1.10);
    if (in.gross_weight_kg > 1000000) {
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
