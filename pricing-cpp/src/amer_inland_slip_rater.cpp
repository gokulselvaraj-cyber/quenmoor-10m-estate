// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_inland_slip_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerInlandSlipRater::AmerInlandSlipRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer inland slip");
    }
}

double AmerInlandSlipRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerInlandSlipRater::baseRate(const AmerInlandSlipInput& in) const {
    const double rate = lookup("AMER_INLAND_SLIP.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.exposure_amount)) * rate;
}

std::vector<std::string> AmerInlandSlipRater::validate(const AmerInlandSlipInput& in) const {
    std::vector<std::string> problems;
    if (in.slip_no.empty()) problems.emplace_back("slip no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    return problems;
}

double AmerInlandSlipRater::rateDiscountForPeril(const AmerInlandSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_SLIP.DISCOUNTFORPERIL", 0.95);
    if (in.exposure_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerInlandSlipRater::rateReserveByRoute(const AmerInlandSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_SLIP.RESERVEBYROUTE", 0.95);
    if (in.exposure_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerInlandSlipRater::rateLevyForPeril(const AmerInlandSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_SLIP.LEVYFORPERIL", 0.85);
    if (in.exposure_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerInlandSlipRater::rateLoadingForTerm(const AmerInlandSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_SLIP.LOADINGFORTERM", 1.00);
    if (in.exposure_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerInlandSlipRater::rateSurchargeByAge(const AmerInlandSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_SLIP.SURCHARGEBYAGE", 1.00);
    if (in.exposure_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerInlandSlipRater::rateExcessByAge(const AmerInlandSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_SLIP.EXCESSBYAGE", 1.00);
    if (in.exposure_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerInlandSlipRater::rateBrokerage(const AmerInlandSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_SLIP.BROKERAGE", 0.95);
    if (in.exposure_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
