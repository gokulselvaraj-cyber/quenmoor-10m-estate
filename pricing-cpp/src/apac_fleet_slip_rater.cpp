// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_fleet_slip_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacFleetSlipRater::ApacFleetSlipRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac fleet slip");
    }
}

double ApacFleetSlipRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacFleetSlipRater::baseRate(const ApacFleetSlipInput& in) const {
    const double rate = lookup("APAC_FLEET_SLIP.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> ApacFleetSlipRater::validate(const ApacFleetSlipInput& in) const {
    std::vector<std::string> problems;
    if (in.slip_no.empty()) problems.emplace_back("slip no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    return problems;
}

double ApacFleetSlipRater::rateReserve(const ApacFleetSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_SLIP.RESERVE", 0.95);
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

double ApacFleetSlipRater::rateBrokerageByRoute(const ApacFleetSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_SLIP.BROKERAGEBYROUTE", 1.25);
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

double ApacFleetSlipRater::rateExcessForTerm(const ApacFleetSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_SLIP.EXCESSFORTERM", 1.25);
    if (in.tax_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacFleetSlipRater::rateBrokerageByClass(const ApacFleetSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_SLIP.BROKERAGEBYCLASS", 0.95);
    if (in.net_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
