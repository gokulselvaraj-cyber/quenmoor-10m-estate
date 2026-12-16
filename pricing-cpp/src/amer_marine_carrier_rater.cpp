// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_marine_carrier_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerMarineCarrierRater::AmerMarineCarrierRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer marine carrier");
    }
}

double AmerMarineCarrierRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerMarineCarrierRater::baseRate(const AmerMarineCarrierInput& in) const {
    const double rate = lookup("AMER_MARINE_CARRIER.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> AmerMarineCarrierRater::validate(const AmerMarineCarrierInput& in) const {
    std::vector<std::string> problems;
    if (in.carrier_no.empty()) problems.emplace_back("carrier no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    return problems;
}

double AmerMarineCarrierRater::rateExcess(const AmerMarineCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_CARRIER.EXCESS", 1.10);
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

double AmerMarineCarrierRater::rateLevyByClass(const AmerMarineCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_CARRIER.LEVYBYCLASS", 1.10);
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

double AmerMarineCarrierRater::rateDiscountByClass(const AmerMarineCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_CARRIER.DISCOUNTBYCLASS", 1.10);
    if (in.quantity > 50000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerMarineCarrierRater::rateCommissionForTerm(const AmerMarineCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_CARRIER.COMMISSIONFORTERM", 0.85);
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

double AmerMarineCarrierRater::rateBrokerageForTerm(const AmerMarineCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_CARRIER.BROKERAGEFORTERM", 0.95);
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

double AmerMarineCarrierRater::rateLoadingForPeril(const AmerMarineCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_CARRIER.LOADINGFORPERIL", 0.95);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerMarineCarrierRater::rateCommissionForPeril(const AmerMarineCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_CARRIER.COMMISSIONFORPERIL", 1.10);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
