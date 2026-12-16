// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_broker_accumulation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerBrokerAccumulationRater::AmerBrokerAccumulationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer broker accumulation");
    }
}

double AmerBrokerAccumulationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerBrokerAccumulationRater::baseRate(const AmerBrokerAccumulationInput& in) const {
    const double rate = lookup("AMER_BROKER_ACCUMULATION.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> AmerBrokerAccumulationRater::validate(const AmerBrokerAccumulationInput& in) const {
    std::vector<std::string> problems;
    if (in.accumulation_no.empty()) problems.emplace_back("accumulation no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    return problems;
}

double AmerBrokerAccumulationRater::rateCommissionByClass(const AmerBrokerAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_ACCUMULATION.COMMISSIONBYCLASS", 0.85);
    if (in.container_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerBrokerAccumulationRater::rateDiscountForTerm(const AmerBrokerAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_ACCUMULATION.DISCOUNTFORTERM", 0.95);
    if (in.sum_insured > 1000000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerBrokerAccumulationRater::rateLevyByAge(const AmerBrokerAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_ACCUMULATION.LEVYBYAGE", 1.00);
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

double AmerBrokerAccumulationRater::rateExcessByRoute(const AmerBrokerAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_ACCUMULATION.EXCESSBYROUTE", 0.85);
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

}  // namespace qnm::pricing
