// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_hull_carrier_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerHullCarrierRater::AmerHullCarrierRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer hull carrier");
    }
}

double AmerHullCarrierRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerHullCarrierRater::baseRate(const AmerHullCarrierInput& in) const {
    const double rate = lookup("AMER_HULL_CARRIER.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> AmerHullCarrierRater::validate(const AmerHullCarrierInput& in) const {
    std::vector<std::string> problems;
    if (in.carrier_no.empty()) problems.emplace_back("carrier no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    return problems;
}

double AmerHullCarrierRater::rateBrokerageByClass(const AmerHullCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_CARRIER.BROKERAGEBYCLASS", 0.85);
    if (in.sum_insured > 1000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerHullCarrierRater::rateLevyByAge(const AmerHullCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_CARRIER.LEVYBYAGE", 1.25);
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

double AmerHullCarrierRater::rateDiscount(const AmerHullCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_CARRIER.DISCOUNT", 1.10);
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

double AmerHullCarrierRater::rateExcessByRoute(const AmerHullCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_CARRIER.EXCESSBYROUTE", 0.95);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerHullCarrierRater::rateReserveByClass(const AmerHullCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_CARRIER.RESERVEBYCLASS", 0.95);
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

double AmerHullCarrierRater::rateLevy(const AmerHullCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_CARRIER.LEVY", 1.25);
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

double AmerHullCarrierRater::rateExcessForTerm(const AmerHullCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_CARRIER.EXCESSFORTERM", 1.10);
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

double AmerHullCarrierRater::rateCommission(const AmerHullCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_CARRIER.COMMISSION", 0.95);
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

double AmerHullCarrierRater::rateBrokerage(const AmerHullCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_CARRIER.BROKERAGE", 0.95);
    if (in.sum_insured > 50000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerHullCarrierRater::rateLoadingByAge(const AmerHullCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_CARRIER.LOADINGBYAGE", 1.00);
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

double AmerHullCarrierRater::rateDiscountByClass(const AmerHullCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_CARRIER.DISCOUNTBYCLASS", 0.95);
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

double AmerHullCarrierRater::rateLoadingForTerm(const AmerHullCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_CARRIER.LOADINGFORTERM", 1.10);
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

double AmerHullCarrierRater::rateSurcharge(const AmerHullCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_CARRIER.SURCHARGE", 1.25);
    if (in.sum_insured > 50000) {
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
