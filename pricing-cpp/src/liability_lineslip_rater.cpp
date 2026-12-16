// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/liability_lineslip_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

LiabilityLineslipRater::LiabilityLineslipRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for liability lineslip");
    }
}

double LiabilityLineslipRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double LiabilityLineslipRater::baseRate(const LiabilityLineslipInput& in) const {
    const double rate = lookup("LIABILITY_LINESLIP.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> LiabilityLineslipRater::validate(const LiabilityLineslipInput& in) const {
    std::vector<std::string> problems;
    if (in.lineslip_no.empty()) problems.emplace_back("lineslip no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    return problems;
}

double LiabilityLineslipRater::rateLoadingByClass(const LiabilityLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_LINESLIP.LOADINGBYCLASS", 1.25);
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

double LiabilityLineslipRater::rateSurchargeByRoute(const LiabilityLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_LINESLIP.SURCHARGEBYROUTE", 1.10);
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

double LiabilityLineslipRater::rateBrokerageForTerm(const LiabilityLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_LINESLIP.BROKERAGEFORTERM", 0.85);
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

double LiabilityLineslipRater::rateLoading(const LiabilityLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_LINESLIP.LOADING", 1.25);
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

double LiabilityLineslipRater::rateExcessForTerm(const LiabilityLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_LINESLIP.EXCESSFORTERM", 1.25);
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

double LiabilityLineslipRater::rateCommission(const LiabilityLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_LINESLIP.COMMISSION", 0.85);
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

double LiabilityLineslipRater::rateCommissionByRoute(const LiabilityLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_LINESLIP.COMMISSIONBYROUTE", 0.95);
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

double LiabilityLineslipRater::rateDiscount(const LiabilityLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_LINESLIP.DISCOUNT", 1.00);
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

double LiabilityLineslipRater::rateLevyByClass(const LiabilityLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_LINESLIP.LEVYBYCLASS", 0.85);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilityLineslipRater::rateDiscountForTerm(const LiabilityLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_LINESLIP.DISCOUNTFORTERM", 0.85);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilityLineslipRater::rateReserve(const LiabilityLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_LINESLIP.RESERVE", 0.95);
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

double LiabilityLineslipRater::rateLoadingByAge(const LiabilityLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_LINESLIP.LOADINGBYAGE", 1.25);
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

double LiabilityLineslipRater::rateSurchargeByClass(const LiabilityLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_LINESLIP.SURCHARGEBYCLASS", 1.25);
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

}  // namespace qnm::pricing
