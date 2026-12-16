// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_transit_accumulation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerTransitAccumulationRater::AmerTransitAccumulationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer transit accumulation");
    }
}

double AmerTransitAccumulationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerTransitAccumulationRater::baseRate(const AmerTransitAccumulationInput& in) const {
    const double rate = lookup("AMER_TRANSIT_ACCUMULATION.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> AmerTransitAccumulationRater::validate(const AmerTransitAccumulationInput& in) const {
    std::vector<std::string> problems;
    if (in.accumulation_no.empty()) problems.emplace_back("accumulation no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    return problems;
}

double AmerTransitAccumulationRater::rateReserveByAge(const AmerTransitAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_ACCUMULATION.RESERVEBYAGE", 1.25);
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

double AmerTransitAccumulationRater::rateLoadingForPeril(const AmerTransitAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_ACCUMULATION.LOADINGFORPERIL", 1.10);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitAccumulationRater::rateBrokerageForPeril(const AmerTransitAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_ACCUMULATION.BROKERAGEFORPERIL", 1.10);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitAccumulationRater::rateLevyForTerm(const AmerTransitAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_ACCUMULATION.LEVYFORTERM", 0.95);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitAccumulationRater::rateSurcharge(const AmerTransitAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_ACCUMULATION.SURCHARGE", 1.25);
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

double AmerTransitAccumulationRater::rateCommissionByRoute(const AmerTransitAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_ACCUMULATION.COMMISSIONBYROUTE", 1.00);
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

double AmerTransitAccumulationRater::rateLevyByClass(const AmerTransitAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_ACCUMULATION.LEVYBYCLASS", 1.25);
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

}  // namespace qnm::pricing
