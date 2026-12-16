// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_project_carrier_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerProjectCarrierRater::AmerProjectCarrierRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer project carrier");
    }
}

double AmerProjectCarrierRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerProjectCarrierRater::baseRate(const AmerProjectCarrierInput& in) const {
    const double rate = lookup("AMER_PROJECT_CARRIER.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> AmerProjectCarrierRater::validate(const AmerProjectCarrierInput& in) const {
    std::vector<std::string> problems;
    if (in.carrier_no.empty()) problems.emplace_back("carrier no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    return problems;
}

double AmerProjectCarrierRater::rateLevyByAge(const AmerProjectCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_CARRIER.LEVYBYAGE", 0.85);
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

double AmerProjectCarrierRater::rateSurcharge(const AmerProjectCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_CARRIER.SURCHARGE", 0.85);
    if (in.sum_insured > 50000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectCarrierRater::rateExcessForPeril(const AmerProjectCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_CARRIER.EXCESSFORPERIL", 0.95);
    if (in.sum_insured > 50000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectCarrierRater::rateDiscountForPeril(const AmerProjectCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_CARRIER.DISCOUNTFORPERIL", 0.85);
    if (in.sum_insured > 25000000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectCarrierRater::rateDiscountByClass(const AmerProjectCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_CARRIER.DISCOUNTBYCLASS", 0.85);
    if (in.sum_insured > 25000000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectCarrierRater::rateBrokerageByAge(const AmerProjectCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_CARRIER.BROKERAGEBYAGE", 0.95);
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

double AmerProjectCarrierRater::rateReserveByClass(const AmerProjectCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_CARRIER.RESERVEBYCLASS", 1.10);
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

double AmerProjectCarrierRater::rateLoading(const AmerProjectCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_CARRIER.LOADING", 0.85);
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

}  // namespace qnm::pricing
