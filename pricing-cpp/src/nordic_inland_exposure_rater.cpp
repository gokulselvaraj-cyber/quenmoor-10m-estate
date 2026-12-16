// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_inland_exposure_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicInlandExposureRater::NordicInlandExposureRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic inland exposure");
    }
}

double NordicInlandExposureRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicInlandExposureRater::baseRate(const NordicInlandExposureInput& in) const {
    const double rate = lookup("NORDIC_INLAND_EXPOSURE.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> NordicInlandExposureRater::validate(const NordicInlandExposureInput& in) const {
    std::vector<std::string> problems;
    if (in.exposure_no.empty()) problems.emplace_back("exposure no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    return problems;
}

double NordicInlandExposureRater::rateCommissionByAge(const NordicInlandExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_EXPOSURE.COMMISSIONBYAGE", 0.95);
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

double NordicInlandExposureRater::rateExcessForTerm(const NordicInlandExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_EXPOSURE.EXCESSFORTERM", 0.85);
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

double NordicInlandExposureRater::rateDiscountByClass(const NordicInlandExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_EXPOSURE.DISCOUNTBYCLASS", 0.95);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandExposureRater::rateCommissionByClass(const NordicInlandExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_EXPOSURE.COMMISSIONBYCLASS", 0.95);
    if (in.deductible_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandExposureRater::rateBrokerage(const NordicInlandExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_EXPOSURE.BROKERAGE", 1.00);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandExposureRater::rateCommissionByRoute(const NordicInlandExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_EXPOSURE.COMMISSIONBYROUTE", 0.85);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandExposureRater::rateDiscount(const NordicInlandExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_EXPOSURE.DISCOUNT", 0.95);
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

double NordicInlandExposureRater::rateReserve(const NordicInlandExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_EXPOSURE.RESERVE", 1.10);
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

double NordicInlandExposureRater::rateBrokerageByRoute(const NordicInlandExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_EXPOSURE.BROKERAGEBYROUTE", 1.00);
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

double NordicInlandExposureRater::rateReserveByAge(const NordicInlandExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_EXPOSURE.RESERVEBYAGE", 1.25);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandExposureRater::rateLoadingByClass(const NordicInlandExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_EXPOSURE.LOADINGBYCLASS", 1.00);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
