// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/liability_carrier_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

LiabilityCarrierRater::LiabilityCarrierRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for liability carrier");
    }
}

double LiabilityCarrierRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double LiabilityCarrierRater::baseRate(const LiabilityCarrierInput& in) const {
    const double rate = lookup("LIABILITY_CARRIER.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> LiabilityCarrierRater::validate(const LiabilityCarrierInput& in) const {
    std::vector<std::string> problems;
    if (in.carrier_no.empty()) problems.emplace_back("carrier no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    return problems;
}

double LiabilityCarrierRater::rateBrokerageForTerm(const LiabilityCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_CARRIER.BROKERAGEFORTERM", 1.25);
    if (in.rate_pct > 25000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilityCarrierRater::rateBrokerageByClass(const LiabilityCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_CARRIER.BROKERAGEBYCLASS", 1.25);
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

double LiabilityCarrierRater::rateCommissionForPeril(const LiabilityCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_CARRIER.COMMISSIONFORPERIL", 0.85);
    if (in.net_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilityCarrierRater::rateLoading(const LiabilityCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_CARRIER.LOADING", 1.10);
    if (in.net_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilityCarrierRater::rateLoadingByClass(const LiabilityCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_CARRIER.LOADINGBYCLASS", 1.25);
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
