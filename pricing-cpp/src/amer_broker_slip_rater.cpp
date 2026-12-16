// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_broker_slip_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerBrokerSlipRater::AmerBrokerSlipRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer broker slip");
    }
}

double AmerBrokerSlipRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerBrokerSlipRater::baseRate(const AmerBrokerSlipInput& in) const {
    const double rate = lookup("AMER_BROKER_SLIP.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> AmerBrokerSlipRater::validate(const AmerBrokerSlipInput& in) const {
    std::vector<std::string> problems;
    if (in.slip_no.empty()) problems.emplace_back("slip no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    return problems;
}

double AmerBrokerSlipRater::rateCommissionByClass(const AmerBrokerSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_SLIP.COMMISSIONBYCLASS", 1.00);
    if (in.net_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerBrokerSlipRater::rateDiscountByAge(const AmerBrokerSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_SLIP.DISCOUNTBYAGE", 0.85);
    if (in.sum_insured > 1000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerBrokerSlipRater::rateCommission(const AmerBrokerSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_SLIP.COMMISSION", 1.25);
    if (in.rate_pct > 50000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerBrokerSlipRater::rateBrokerageForTerm(const AmerBrokerSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_SLIP.BROKERAGEFORTERM", 1.00);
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

double AmerBrokerSlipRater::rateLevyForTerm(const AmerBrokerSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_SLIP.LEVYFORTERM", 1.10);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerBrokerSlipRater::rateBrokerageForPeril(const AmerBrokerSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_SLIP.BROKERAGEFORPERIL", 0.95);
    if (in.sum_insured > 1000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerBrokerSlipRater::rateSurchargeByClass(const AmerBrokerSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_SLIP.SURCHARGEBYCLASS", 1.25);
    if (in.net_amount > 1000) {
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
