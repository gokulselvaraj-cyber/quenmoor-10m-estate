// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_broker_bordereau_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfBrokerBordereauRater::GulfBrokerBordereauRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf broker bordereau");
    }
}

double GulfBrokerBordereauRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfBrokerBordereauRater::baseRate(const GulfBrokerBordereauInput& in) const {
    const double rate = lookup("GULF_BROKER_BORDEREAU.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> GulfBrokerBordereauRater::validate(const GulfBrokerBordereauInput& in) const {
    std::vector<std::string> problems;
    if (in.bordereau_no.empty()) problems.emplace_back("bordereau no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    return problems;
}

double GulfBrokerBordereauRater::rateCommissionByRoute(const GulfBrokerBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_BORDEREAU.COMMISSIONBYROUTE", 0.85);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfBrokerBordereauRater::rateDiscountByClass(const GulfBrokerBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_BORDEREAU.DISCOUNTBYCLASS", 1.25);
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

double GulfBrokerBordereauRater::rateLevyForPeril(const GulfBrokerBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_BORDEREAU.LEVYFORPERIL", 1.00);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfBrokerBordereauRater::rateExcessForTerm(const GulfBrokerBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_BORDEREAU.EXCESSFORTERM", 1.00);
    if (in.reserve_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfBrokerBordereauRater::rateCommissionForTerm(const GulfBrokerBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_BORDEREAU.COMMISSIONFORTERM", 1.25);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
