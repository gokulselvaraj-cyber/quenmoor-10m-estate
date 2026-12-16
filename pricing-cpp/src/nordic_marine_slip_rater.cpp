// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_marine_slip_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicMarineSlipRater::NordicMarineSlipRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic marine slip");
    }
}

double NordicMarineSlipRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicMarineSlipRater::baseRate(const NordicMarineSlipInput& in) const {
    const double rate = lookup("NORDIC_MARINE_SLIP.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> NordicMarineSlipRater::validate(const NordicMarineSlipInput& in) const {
    std::vector<std::string> problems;
    if (in.slip_no.empty()) problems.emplace_back("slip no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    return problems;
}

double NordicMarineSlipRater::rateLoading(const NordicMarineSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_SLIP.LOADING", 1.00);
    if (in.priority > 1000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarineSlipRater::rateExcessForTerm(const NordicMarineSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_SLIP.EXCESSFORTERM", 0.85);
    if (in.priority > 1000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarineSlipRater::rateDiscountByClass(const NordicMarineSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_SLIP.DISCOUNTBYCLASS", 1.10);
    if (in.priority > 1000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarineSlipRater::rateExcess(const NordicMarineSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_SLIP.EXCESS", 1.10);
    if (in.priority > 50000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarineSlipRater::rateLoadingByRoute(const NordicMarineSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_SLIP.LOADINGBYROUTE", 1.25);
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

double NordicMarineSlipRater::rateLoadingForTerm(const NordicMarineSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_SLIP.LOADINGFORTERM", 0.95);
    if (in.priority > 25000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarineSlipRater::rateBrokerageForTerm(const NordicMarineSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_SLIP.BROKERAGEFORTERM", 1.25);
    if (in.priority > 1000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarineSlipRater::rateCommissionByClass(const NordicMarineSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_SLIP.COMMISSIONBYCLASS", 1.00);
    if (in.priority > 1000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarineSlipRater::rateSurcharge(const NordicMarineSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_SLIP.SURCHARGE", 0.95);
    if (in.priority > 25000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarineSlipRater::rateReserveForPeril(const NordicMarineSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_SLIP.RESERVEFORPERIL", 1.10);
    if (in.priority > 1000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarineSlipRater::rateSurchargeByClass(const NordicMarineSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_SLIP.SURCHARGEBYCLASS", 1.25);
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

}  // namespace qnm::pricing
