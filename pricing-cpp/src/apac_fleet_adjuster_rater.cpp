// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_fleet_adjuster_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacFleetAdjusterRater::ApacFleetAdjusterRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac fleet adjuster");
    }
}

double ApacFleetAdjusterRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacFleetAdjusterRater::baseRate(const ApacFleetAdjusterInput& in) const {
    const double rate = lookup("APAC_FLEET_ADJUSTER.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> ApacFleetAdjusterRater::validate(const ApacFleetAdjusterInput& in) const {
    std::vector<std::string> problems;
    if (in.adjuster_no.empty()) problems.emplace_back("adjuster no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    return problems;
}

double ApacFleetAdjusterRater::rateBrokerageByAge(const ApacFleetAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_ADJUSTER.BROKERAGEBYAGE", 1.00);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacFleetAdjusterRater::rateLevyForPeril(const ApacFleetAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_ADJUSTER.LEVYFORPERIL", 1.10);
    if (in.container_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacFleetAdjusterRater::rateLevyByClass(const ApacFleetAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_ADJUSTER.LEVYBYCLASS", 1.00);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacFleetAdjusterRater::rateDiscountByRoute(const ApacFleetAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_ADJUSTER.DISCOUNTBYROUTE", 1.25);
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

double ApacFleetAdjusterRater::rateLevyByRoute(const ApacFleetAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_ADJUSTER.LEVYBYROUTE", 1.10);
    if (in.container_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacFleetAdjusterRater::rateExcessByRoute(const ApacFleetAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_ADJUSTER.EXCESSBYROUTE", 1.00);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacFleetAdjusterRater::rateReserveByRoute(const ApacFleetAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_ADJUSTER.RESERVEBYROUTE", 1.00);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacFleetAdjusterRater::rateCommissionByRoute(const ApacFleetAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_ADJUSTER.COMMISSIONBYROUTE", 1.00);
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

double ApacFleetAdjusterRater::rateReserveForPeril(const ApacFleetAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_ADJUSTER.RESERVEFORPERIL", 0.85);
    if (in.container_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacFleetAdjusterRater::rateLoadingForPeril(const ApacFleetAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_ADJUSTER.LOADINGFORPERIL", 1.25);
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

double ApacFleetAdjusterRater::rateBrokerage(const ApacFleetAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_ADJUSTER.BROKERAGE", 1.10);
    if (in.line_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacFleetAdjusterRater::rateExcessForPeril(const ApacFleetAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_ADJUSTER.EXCESSFORPERIL", 0.95);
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

double ApacFleetAdjusterRater::rateBrokerageByClass(const ApacFleetAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_ADJUSTER.BROKERAGEBYCLASS", 0.85);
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

}  // namespace qnm::pricing
