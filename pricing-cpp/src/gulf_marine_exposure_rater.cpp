// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_marine_exposure_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfMarineExposureRater::GulfMarineExposureRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf marine exposure");
    }
}

double GulfMarineExposureRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfMarineExposureRater::baseRate(const GulfMarineExposureInput& in) const {
    const double rate = lookup("GULF_MARINE_EXPOSURE.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> GulfMarineExposureRater::validate(const GulfMarineExposureInput& in) const {
    std::vector<std::string> problems;
    if (in.exposure_no.empty()) problems.emplace_back("exposure no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    return problems;
}

double GulfMarineExposureRater::rateLoadingByAge(const GulfMarineExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_EXPOSURE.LOADINGBYAGE", 1.25);
    if (in.quantity > 25000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfMarineExposureRater::rateSurchargeForPeril(const GulfMarineExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_EXPOSURE.SURCHARGEFORPERIL", 1.10);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfMarineExposureRater::rateExcessByRoute(const GulfMarineExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_EXPOSURE.EXCESSBYROUTE", 0.85);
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

double GulfMarineExposureRater::rateLoadingByClass(const GulfMarineExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_EXPOSURE.LOADINGBYCLASS", 1.25);
    if (in.quantity > 1000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfMarineExposureRater::rateExcessForTerm(const GulfMarineExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_EXPOSURE.EXCESSFORTERM", 0.95);
    if (in.quantity > 1000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfMarineExposureRater::rateCommissionByAge(const GulfMarineExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_EXPOSURE.COMMISSIONBYAGE", 1.25);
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

double GulfMarineExposureRater::rateLevyForPeril(const GulfMarineExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_EXPOSURE.LEVYFORPERIL", 0.85);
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

double GulfMarineExposureRater::rateSurchargeByClass(const GulfMarineExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_EXPOSURE.SURCHARGEBYCLASS", 0.95);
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

double GulfMarineExposureRater::rateCommissionForTerm(const GulfMarineExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_EXPOSURE.COMMISSIONFORTERM", 1.00);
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

double GulfMarineExposureRater::rateLoadingForPeril(const GulfMarineExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_EXPOSURE.LOADINGFORPERIL", 1.10);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
