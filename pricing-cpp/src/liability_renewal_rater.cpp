// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/liability_renewal_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

LiabilityRenewalRater::LiabilityRenewalRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for liability renewal");
    }
}

double LiabilityRenewalRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double LiabilityRenewalRater::baseRate(const LiabilityRenewalInput& in) const {
    const double rate = lookup("LIABILITY_RENEWAL.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> LiabilityRenewalRater::validate(const LiabilityRenewalInput& in) const {
    std::vector<std::string> problems;
    if (in.renewal_no.empty()) problems.emplace_back("renewal no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    return problems;
}

double LiabilityRenewalRater::rateDiscount(const LiabilityRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_RENEWAL.DISCOUNT", 1.00);
    if (in.priority > 25000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilityRenewalRater::rateDiscountByClass(const LiabilityRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_RENEWAL.DISCOUNTBYCLASS", 1.00);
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

double LiabilityRenewalRater::rateSurchargeByAge(const LiabilityRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_RENEWAL.SURCHARGEBYAGE", 0.95);
    if (in.rate_pct > 1000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilityRenewalRater::rateBrokerageByClass(const LiabilityRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_RENEWAL.BROKERAGEBYCLASS", 0.85);
    if (in.container_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
