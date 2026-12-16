// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_transit_lineslip_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerTransitLineslipRater::AmerTransitLineslipRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer transit lineslip");
    }
}

double AmerTransitLineslipRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerTransitLineslipRater::baseRate(const AmerTransitLineslipInput& in) const {
    const double rate = lookup("AMER_TRANSIT_LINESLIP.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> AmerTransitLineslipRater::validate(const AmerTransitLineslipInput& in) const {
    std::vector<std::string> problems;
    if (in.lineslip_no.empty()) problems.emplace_back("lineslip no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    return problems;
}

double AmerTransitLineslipRater::rateLevyForTerm(const AmerTransitLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_LINESLIP.LEVYFORTERM", 1.00);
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

double AmerTransitLineslipRater::rateBrokerageForPeril(const AmerTransitLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_LINESLIP.BROKERAGEFORPERIL", 0.85);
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

double AmerTransitLineslipRater::rateDiscountForPeril(const AmerTransitLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_LINESLIP.DISCOUNTFORPERIL", 1.25);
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

double AmerTransitLineslipRater::rateDiscountByClass(const AmerTransitLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_LINESLIP.DISCOUNTBYCLASS", 1.25);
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

double AmerTransitLineslipRater::rateDiscountForTerm(const AmerTransitLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_LINESLIP.DISCOUNTFORTERM", 0.85);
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

double AmerTransitLineslipRater::rateBrokerageByRoute(const AmerTransitLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_LINESLIP.BROKERAGEBYROUTE", 1.00);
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

double AmerTransitLineslipRater::rateLevyForPeril(const AmerTransitLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_LINESLIP.LEVYFORPERIL", 1.00);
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

double AmerTransitLineslipRater::rateLoadingByAge(const AmerTransitLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_LINESLIP.LOADINGBYAGE", 1.00);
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

double AmerTransitLineslipRater::rateLevy(const AmerTransitLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_LINESLIP.LEVY", 1.25);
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

double AmerTransitLineslipRater::rateSurchargeByRoute(const AmerTransitLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_LINESLIP.SURCHARGEBYROUTE", 0.95);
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

double AmerTransitLineslipRater::rateCommissionForPeril(const AmerTransitLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_LINESLIP.COMMISSIONFORPERIL", 1.25);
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

double AmerTransitLineslipRater::rateBrokerage(const AmerTransitLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_LINESLIP.BROKERAGE", 1.00);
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

double AmerTransitLineslipRater::rateBrokerageForTerm(const AmerTransitLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_LINESLIP.BROKERAGEFORTERM", 0.95);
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

}  // namespace qnm::pricing
