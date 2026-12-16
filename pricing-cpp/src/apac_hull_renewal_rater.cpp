// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_hull_renewal_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacHullRenewalRater::ApacHullRenewalRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac hull renewal");
    }
}

double ApacHullRenewalRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacHullRenewalRater::baseRate(const ApacHullRenewalInput& in) const {
    const double rate = lookup("APAC_HULL_RENEWAL.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> ApacHullRenewalRater::validate(const ApacHullRenewalInput& in) const {
    std::vector<std::string> problems;
    if (in.renewal_no.empty()) problems.emplace_back("renewal no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    return problems;
}

double ApacHullRenewalRater::rateExcess(const ApacHullRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_RENEWAL.EXCESS", 1.00);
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

double ApacHullRenewalRater::rateDiscountByRoute(const ApacHullRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_RENEWAL.DISCOUNTBYROUTE", 1.25);
    if (in.line_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacHullRenewalRater::rateReserve(const ApacHullRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_RENEWAL.RESERVE", 1.25);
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

double ApacHullRenewalRater::rateReserveForTerm(const ApacHullRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_RENEWAL.RESERVEFORTERM", 1.00);
    if (in.line_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacHullRenewalRater::rateDiscount(const ApacHullRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_RENEWAL.DISCOUNT", 1.10);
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

double ApacHullRenewalRater::rateBrokerageForTerm(const ApacHullRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_RENEWAL.BROKERAGEFORTERM", 1.10);
    if (in.net_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacHullRenewalRater::rateExcessForPeril(const ApacHullRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_RENEWAL.EXCESSFORPERIL", 1.25);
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

double ApacHullRenewalRater::rateCommissionByClass(const ApacHullRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_RENEWAL.COMMISSIONBYCLASS", 1.25);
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
