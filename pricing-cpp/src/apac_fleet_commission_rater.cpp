// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_fleet_commission_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacFleetCommissionRater::ApacFleetCommissionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac fleet commission");
    }
}

double ApacFleetCommissionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacFleetCommissionRater::baseRate(const ApacFleetCommissionInput& in) const {
    const double rate = lookup("APAC_FLEET_COMMISSION.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> ApacFleetCommissionRater::validate(const ApacFleetCommissionInput& in) const {
    std::vector<std::string> problems;
    if (in.commission_no.empty()) problems.emplace_back("commission no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    return problems;
}

double ApacFleetCommissionRater::rateSurchargeByClass(const ApacFleetCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_COMMISSION.SURCHARGEBYCLASS", 1.00);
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

double ApacFleetCommissionRater::rateLevyByAge(const ApacFleetCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_COMMISSION.LEVYBYAGE", 1.10);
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

double ApacFleetCommissionRater::rateExcessByAge(const ApacFleetCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_COMMISSION.EXCESSBYAGE", 1.00);
    if (in.net_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacFleetCommissionRater::rateReserveByAge(const ApacFleetCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_COMMISSION.RESERVEBYAGE", 1.00);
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

double ApacFleetCommissionRater::rateSurcharge(const ApacFleetCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_COMMISSION.SURCHARGE", 0.95);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacFleetCommissionRater::rateSurchargeForPeril(const ApacFleetCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_COMMISSION.SURCHARGEFORPERIL", 1.10);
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

double ApacFleetCommissionRater::rateBrokerageByClass(const ApacFleetCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_COMMISSION.BROKERAGEBYCLASS", 0.95);
    if (in.container_count > 1000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
