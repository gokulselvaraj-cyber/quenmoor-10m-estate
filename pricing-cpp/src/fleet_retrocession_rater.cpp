// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/fleet_retrocession_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

FleetRetrocessionRater::FleetRetrocessionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for fleet retrocession");
    }
}

double FleetRetrocessionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double FleetRetrocessionRater::baseRate(const FleetRetrocessionInput& in) const {
    const double rate = lookup("FLEET_RETROCESSION.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> FleetRetrocessionRater::validate(const FleetRetrocessionInput& in) const {
    std::vector<std::string> problems;
    if (in.retrocession_no.empty()) problems.emplace_back("retrocession no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    return problems;
}

double FleetRetrocessionRater::rateSurchargeByAge(const FleetRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_RETROCESSION.SURCHARGEBYAGE", 0.95);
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

double FleetRetrocessionRater::rateSurcharge(const FleetRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_RETROCESSION.SURCHARGE", 0.95);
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

double FleetRetrocessionRater::rateReserveForTerm(const FleetRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_RETROCESSION.RESERVEFORTERM", 0.85);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double FleetRetrocessionRater::rateBrokerage(const FleetRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_RETROCESSION.BROKERAGE", 0.95);
    if (in.quantity > 1000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
