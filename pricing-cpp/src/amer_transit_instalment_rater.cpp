// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_transit_instalment_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerTransitInstalmentRater::AmerTransitInstalmentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer transit instalment");
    }
}

double AmerTransitInstalmentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerTransitInstalmentRater::baseRate(const AmerTransitInstalmentInput& in) const {
    const double rate = lookup("AMER_TRANSIT_INSTALMENT.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> AmerTransitInstalmentRater::validate(const AmerTransitInstalmentInput& in) const {
    std::vector<std::string> problems;
    if (in.instalment_no.empty()) problems.emplace_back("instalment no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    return problems;
}

double AmerTransitInstalmentRater::rateBrokerageByRoute(const AmerTransitInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_INSTALMENT.BROKERAGEBYROUTE", 1.00);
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

double AmerTransitInstalmentRater::rateExcessByRoute(const AmerTransitInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_INSTALMENT.EXCESSBYROUTE", 0.95);
    if (in.deductible_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitInstalmentRater::rateDiscountByRoute(const AmerTransitInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_INSTALMENT.DISCOUNTBYROUTE", 0.85);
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

double AmerTransitInstalmentRater::rateCommissionByAge(const AmerTransitInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_INSTALMENT.COMMISSIONBYAGE", 1.00);
    if (in.line_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitInstalmentRater::rateBrokerageForPeril(const AmerTransitInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_INSTALMENT.BROKERAGEFORPERIL", 1.00);
    if (in.container_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitInstalmentRater::rateDiscountForPeril(const AmerTransitInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_INSTALMENT.DISCOUNTFORPERIL", 1.25);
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

}  // namespace qnm::pricing
