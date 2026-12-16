// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_reinsurance_accumulation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaReinsuranceAccumulationRater::EmeaReinsuranceAccumulationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea reinsurance accumulation");
    }
}

double EmeaReinsuranceAccumulationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaReinsuranceAccumulationRater::baseRate(const EmeaReinsuranceAccumulationInput& in) const {
    const double rate = lookup("EMEA_REINSURANCE_ACCUMULATION.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> EmeaReinsuranceAccumulationRater::validate(const EmeaReinsuranceAccumulationInput& in) const {
    std::vector<std::string> problems;
    if (in.accumulation_no.empty()) problems.emplace_back("accumulation no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    return problems;
}

double EmeaReinsuranceAccumulationRater::rateExcessByClass(const EmeaReinsuranceAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_ACCUMULATION.EXCESSBYCLASS", 1.00);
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

double EmeaReinsuranceAccumulationRater::rateDiscountForTerm(const EmeaReinsuranceAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_ACCUMULATION.DISCOUNTFORTERM", 1.10);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaReinsuranceAccumulationRater::rateBrokerageByAge(const EmeaReinsuranceAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_ACCUMULATION.BROKERAGEBYAGE", 0.85);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaReinsuranceAccumulationRater::rateLevyByAge(const EmeaReinsuranceAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_ACCUMULATION.LEVYBYAGE", 1.25);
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

double EmeaReinsuranceAccumulationRater::rateDiscountByRoute(const EmeaReinsuranceAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_ACCUMULATION.DISCOUNTBYROUTE", 1.10);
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

double EmeaReinsuranceAccumulationRater::rateLevyForTerm(const EmeaReinsuranceAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_ACCUMULATION.LEVYFORTERM", 1.10);
    if (in.reserve_amount > 50000) {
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
