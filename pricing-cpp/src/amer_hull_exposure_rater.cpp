// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_hull_exposure_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerHullExposureRater::AmerHullExposureRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer hull exposure");
    }
}

double AmerHullExposureRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerHullExposureRater::baseRate(const AmerHullExposureInput& in) const {
    const double rate = lookup("AMER_HULL_EXPOSURE.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> AmerHullExposureRater::validate(const AmerHullExposureInput& in) const {
    std::vector<std::string> problems;
    if (in.exposure_no.empty()) problems.emplace_back("exposure no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    return problems;
}

double AmerHullExposureRater::rateExcessByAge(const AmerHullExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_EXPOSURE.EXCESSBYAGE", 1.25);
    if (in.priority > 25000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerHullExposureRater::rateDiscountByAge(const AmerHullExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_EXPOSURE.DISCOUNTBYAGE", 1.25);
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

double AmerHullExposureRater::rateSurchargeByAge(const AmerHullExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_EXPOSURE.SURCHARGEBYAGE", 0.85);
    if (in.quantity > 1000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerHullExposureRater::rateBrokerageByAge(const AmerHullExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_EXPOSURE.BROKERAGEBYAGE", 1.10);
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

double AmerHullExposureRater::rateLevyByRoute(const AmerHullExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_EXPOSURE.LEVYBYROUTE", 1.25);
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

double AmerHullExposureRater::rateSurchargeByRoute(const AmerHullExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_EXPOSURE.SURCHARGEBYROUTE", 1.10);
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

double AmerHullExposureRater::rateCommissionByAge(const AmerHullExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_EXPOSURE.COMMISSIONBYAGE", 0.95);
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

double AmerHullExposureRater::rateExcessByClass(const AmerHullExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_EXPOSURE.EXCESSBYCLASS", 0.95);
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

}  // namespace qnm::pricing
