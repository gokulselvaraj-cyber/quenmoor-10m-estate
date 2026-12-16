// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_hull_renewal_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerHullRenewalRater::AmerHullRenewalRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer hull renewal");
    }
}

double AmerHullRenewalRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerHullRenewalRater::baseRate(const AmerHullRenewalInput& in) const {
    const double rate = lookup("AMER_HULL_RENEWAL.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> AmerHullRenewalRater::validate(const AmerHullRenewalInput& in) const {
    std::vector<std::string> problems;
    if (in.renewal_no.empty()) problems.emplace_back("renewal no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    return problems;
}

double AmerHullRenewalRater::rateBrokerageByClass(const AmerHullRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_RENEWAL.BROKERAGEBYCLASS", 0.85);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerHullRenewalRater::rateLoadingByAge(const AmerHullRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_RENEWAL.LOADINGBYAGE", 1.10);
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

double AmerHullRenewalRater::rateCommissionByAge(const AmerHullRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_RENEWAL.COMMISSIONBYAGE", 1.00);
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

double AmerHullRenewalRater::rateLevyByClass(const AmerHullRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_RENEWAL.LEVYBYCLASS", 1.00);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerHullRenewalRater::rateLevy(const AmerHullRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_RENEWAL.LEVY", 0.95);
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

double AmerHullRenewalRater::rateCommissionByClass(const AmerHullRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_RENEWAL.COMMISSIONBYCLASS", 1.25);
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

double AmerHullRenewalRater::rateLevyByAge(const AmerHullRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_RENEWAL.LEVYBYAGE", 1.25);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerHullRenewalRater::rateSurchargeByClass(const AmerHullRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_RENEWAL.SURCHARGEBYCLASS", 1.10);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerHullRenewalRater::rateBrokerageByAge(const AmerHullRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_RENEWAL.BROKERAGEBYAGE", 1.00);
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

double AmerHullRenewalRater::rateDiscountForTerm(const AmerHullRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_RENEWAL.DISCOUNTFORTERM", 1.25);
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

}  // namespace qnm::pricing
