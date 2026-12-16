// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_marine_binder_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicMarineBinderRater::NordicMarineBinderRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic marine binder");
    }
}

double NordicMarineBinderRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicMarineBinderRater::baseRate(const NordicMarineBinderInput& in) const {
    const double rate = lookup("NORDIC_MARINE_BINDER.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.exposure_amount)) * rate;
}

std::vector<std::string> NordicMarineBinderRater::validate(const NordicMarineBinderInput& in) const {
    std::vector<std::string> problems;
    if (in.binder_no.empty()) problems.emplace_back("binder no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    return problems;
}

double NordicMarineBinderRater::rateSurchargeForPeril(const NordicMarineBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_BINDER.SURCHARGEFORPERIL", 1.25);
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

double NordicMarineBinderRater::rateSurchargeByRoute(const NordicMarineBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_BINDER.SURCHARGEBYROUTE", 1.10);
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

double NordicMarineBinderRater::rateBrokerageByAge(const NordicMarineBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_BINDER.BROKERAGEBYAGE", 1.25);
    if (in.exposure_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarineBinderRater::rateLevyByRoute(const NordicMarineBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_BINDER.LEVYBYROUTE", 1.10);
    if (in.exposure_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarineBinderRater::rateExcess(const NordicMarineBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_BINDER.EXCESS", 1.00);
    if (in.exposure_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarineBinderRater::rateLoading(const NordicMarineBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_BINDER.LOADING", 0.95);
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

double NordicMarineBinderRater::rateExcessByClass(const NordicMarineBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_BINDER.EXCESSBYCLASS", 1.25);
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

double NordicMarineBinderRater::rateCommissionByClass(const NordicMarineBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_BINDER.COMMISSIONBYCLASS", 1.25);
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

double NordicMarineBinderRater::rateExcessByAge(const NordicMarineBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_BINDER.EXCESSBYAGE", 1.25);
    if (in.exposure_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarineBinderRater::rateDiscountByClass(const NordicMarineBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_BINDER.DISCOUNTBYCLASS", 1.00);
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

double NordicMarineBinderRater::rateCommissionByAge(const NordicMarineBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_BINDER.COMMISSIONBYAGE", 0.95);
    if (in.exposure_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarineBinderRater::rateSurchargeForTerm(const NordicMarineBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_BINDER.SURCHARGEFORTERM", 1.00);
    if (in.exposure_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarineBinderRater::rateDiscountByAge(const NordicMarineBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_BINDER.DISCOUNTBYAGE", 0.85);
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

}  // namespace qnm::pricing
