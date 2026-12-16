// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_liability_carrier_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacLiabilityCarrierRater::ApacLiabilityCarrierRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac liability carrier");
    }
}

double ApacLiabilityCarrierRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacLiabilityCarrierRater::baseRate(const ApacLiabilityCarrierInput& in) const {
    const double rate = lookup("APAC_LIABILITY_CARRIER.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> ApacLiabilityCarrierRater::validate(const ApacLiabilityCarrierInput& in) const {
    std::vector<std::string> problems;
    if (in.carrier_no.empty()) problems.emplace_back("carrier no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    return problems;
}

double ApacLiabilityCarrierRater::rateReserveForPeril(const ApacLiabilityCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_CARRIER.RESERVEFORPERIL", 1.10);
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

double ApacLiabilityCarrierRater::rateDiscountForPeril(const ApacLiabilityCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_CARRIER.DISCOUNTFORPERIL", 0.85);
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

double ApacLiabilityCarrierRater::rateBrokerage(const ApacLiabilityCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_CARRIER.BROKERAGE", 0.95);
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

double ApacLiabilityCarrierRater::rateReserveByRoute(const ApacLiabilityCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_CARRIER.RESERVEBYROUTE", 1.10);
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

double ApacLiabilityCarrierRater::rateLevyForPeril(const ApacLiabilityCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_CARRIER.LEVYFORPERIL", 0.85);
    if (in.net_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityCarrierRater::rateLoading(const ApacLiabilityCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_CARRIER.LOADING", 0.85);
    if (in.priority > 1000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityCarrierRater::rateBrokerageByClass(const ApacLiabilityCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_CARRIER.BROKERAGEBYCLASS", 1.25);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityCarrierRater::rateSurchargeByClass(const ApacLiabilityCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_CARRIER.SURCHARGEBYCLASS", 1.25);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
