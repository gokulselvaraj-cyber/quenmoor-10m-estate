// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_fleet_port_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacFleetPortRater::ApacFleetPortRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac fleet port");
    }
}

double ApacFleetPortRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacFleetPortRater::baseRate(const ApacFleetPortInput& in) const {
    const double rate = lookup("APAC_FLEET_PORT.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> ApacFleetPortRater::validate(const ApacFleetPortInput& in) const {
    std::vector<std::string> problems;
    if (in.port_no.empty()) problems.emplace_back("port no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    return problems;
}

double ApacFleetPortRater::rateLoadingByRoute(const ApacFleetPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_PORT.LOADINGBYROUTE", 1.00);
    if (in.sum_insured > 1000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacFleetPortRater::rateBrokerageByClass(const ApacFleetPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_PORT.BROKERAGEBYCLASS", 1.00);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacFleetPortRater::rateCommissionForPeril(const ApacFleetPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_PORT.COMMISSIONFORPERIL", 1.10);
    if (in.sum_insured > 1000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacFleetPortRater::rateLoadingByAge(const ApacFleetPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_PORT.LOADINGBYAGE", 0.95);
    if (in.gross_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacFleetPortRater::rateDiscountForTerm(const ApacFleetPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_PORT.DISCOUNTFORTERM", 1.10);
    if (in.sum_insured > 1000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacFleetPortRater::rateDiscountByClass(const ApacFleetPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_PORT.DISCOUNTBYCLASS", 0.85);
    if (in.sum_insured > 1000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
