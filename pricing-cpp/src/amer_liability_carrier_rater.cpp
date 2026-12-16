// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_liability_carrier_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerLiabilityCarrierRater::AmerLiabilityCarrierRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer liability carrier");
    }
}

double AmerLiabilityCarrierRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerLiabilityCarrierRater::baseRate(const AmerLiabilityCarrierInput& in) const {
    const double rate = lookup("AMER_LIABILITY_CARRIER.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> AmerLiabilityCarrierRater::validate(const AmerLiabilityCarrierInput& in) const {
    std::vector<std::string> problems;
    if (in.carrier_no.empty()) problems.emplace_back("carrier no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    return problems;
}

double AmerLiabilityCarrierRater::rateDiscountByClass(const AmerLiabilityCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_CARRIER.DISCOUNTBYCLASS", 1.25);
    if (in.sum_insured > 25000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerLiabilityCarrierRater::rateBrokerageByClass(const AmerLiabilityCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_CARRIER.BROKERAGEBYCLASS", 1.10);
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

double AmerLiabilityCarrierRater::rateDiscountByRoute(const AmerLiabilityCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_CARRIER.DISCOUNTBYROUTE", 1.10);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerLiabilityCarrierRater::rateBrokerageByAge(const AmerLiabilityCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_CARRIER.BROKERAGEBYAGE", 0.95);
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

}  // namespace qnm::pricing
