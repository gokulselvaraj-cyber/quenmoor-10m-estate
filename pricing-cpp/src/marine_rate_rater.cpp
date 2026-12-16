// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/marine_rate_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

MarineRateRater::MarineRateRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for marine rate");
    }
}

double MarineRateRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double MarineRateRater::baseRate(const MarineRateInput& in) const {
    const double rate = lookup("MARINE_RATE.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> MarineRateRater::validate(const MarineRateInput& in) const {
    std::vector<std::string> problems;
    if (in.rate_no.empty()) problems.emplace_back("rate no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    return problems;
}

double MarineRateRater::rateSurcharge(const MarineRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_RATE.SURCHARGE", 1.25);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double MarineRateRater::rateCommissionByClass(const MarineRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_RATE.COMMISSIONBYCLASS", 1.10);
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

double MarineRateRater::rateLoading(const MarineRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_RATE.LOADING", 0.95);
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

double MarineRateRater::rateCommissionForPeril(const MarineRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_RATE.COMMISSIONFORPERIL", 0.95);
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

double MarineRateRater::rateBrokerageForPeril(const MarineRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_RATE.BROKERAGEFORPERIL", 1.10);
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

double MarineRateRater::rateSurchargeByAge(const MarineRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_RATE.SURCHARGEBYAGE", 0.85);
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

double MarineRateRater::rateCommissionForTerm(const MarineRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_RATE.COMMISSIONFORTERM", 1.00);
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

}  // namespace qnm::pricing
