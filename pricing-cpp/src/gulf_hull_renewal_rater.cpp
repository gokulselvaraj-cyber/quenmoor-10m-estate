// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_hull_renewal_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfHullRenewalRater::GulfHullRenewalRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf hull renewal");
    }
}

double GulfHullRenewalRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfHullRenewalRater::baseRate(const GulfHullRenewalInput& in) const {
    const double rate = lookup("GULF_HULL_RENEWAL.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> GulfHullRenewalRater::validate(const GulfHullRenewalInput& in) const {
    std::vector<std::string> problems;
    if (in.renewal_no.empty()) problems.emplace_back("renewal no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    return problems;
}

double GulfHullRenewalRater::rateSurchargeByClass(const GulfHullRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_RENEWAL.SURCHARGEBYCLASS", 1.10);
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

double GulfHullRenewalRater::rateDiscountForPeril(const GulfHullRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_RENEWAL.DISCOUNTFORPERIL", 0.85);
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

double GulfHullRenewalRater::rateSurchargeForPeril(const GulfHullRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_RENEWAL.SURCHARGEFORPERIL", 1.00);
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

double GulfHullRenewalRater::rateLevyByRoute(const GulfHullRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_RENEWAL.LEVYBYROUTE", 1.25);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfHullRenewalRater::rateDiscount(const GulfHullRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_RENEWAL.DISCOUNT", 1.00);
    if (in.sum_insured > 50000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfHullRenewalRater::rateLoadingByClass(const GulfHullRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_RENEWAL.LOADINGBYCLASS", 1.25);
    if (in.rate_pct > 1000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfHullRenewalRater::rateExcessByAge(const GulfHullRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_RENEWAL.EXCESSBYAGE", 1.00);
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

double GulfHullRenewalRater::rateReserve(const GulfHullRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_RENEWAL.RESERVE", 1.10);
    if (in.sum_insured > 50000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfHullRenewalRater::rateSurchargeForTerm(const GulfHullRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_RENEWAL.SURCHARGEFORTERM", 1.00);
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

double GulfHullRenewalRater::rateLoadingByAge(const GulfHullRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_RENEWAL.LOADINGBYAGE", 1.00);
    if (in.sum_insured > 1000000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
