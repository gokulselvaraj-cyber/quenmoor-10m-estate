// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_marine_hold_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicMarineHoldRater::NordicMarineHoldRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic marine hold");
    }
}

double NordicMarineHoldRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicMarineHoldRater::baseRate(const NordicMarineHoldInput& in) const {
    const double rate = lookup("NORDIC_MARINE_HOLD.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> NordicMarineHoldRater::validate(const NordicMarineHoldInput& in) const {
    std::vector<std::string> problems;
    if (in.hold_no.empty()) problems.emplace_back("hold no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    return problems;
}

double NordicMarineHoldRater::rateDiscountForPeril(const NordicMarineHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_HOLD.DISCOUNTFORPERIL", 1.00);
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

double NordicMarineHoldRater::rateReserveForPeril(const NordicMarineHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_HOLD.RESERVEFORPERIL", 0.95);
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

double NordicMarineHoldRater::rateDiscountByRoute(const NordicMarineHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_HOLD.DISCOUNTBYROUTE", 1.00);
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

double NordicMarineHoldRater::rateLevyForTerm(const NordicMarineHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_HOLD.LEVYFORTERM", 0.95);
    if (in.tax_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarineHoldRater::rateLoadingForTerm(const NordicMarineHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_HOLD.LOADINGFORTERM", 1.10);
    if (in.tax_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarineHoldRater::rateSurchargeForPeril(const NordicMarineHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_HOLD.SURCHARGEFORPERIL", 0.85);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarineHoldRater::rateExcess(const NordicMarineHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_HOLD.EXCESS", 0.95);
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

double NordicMarineHoldRater::rateBrokerageByRoute(const NordicMarineHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_HOLD.BROKERAGEBYROUTE", 0.95);
    if (in.quantity > 50000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarineHoldRater::rateExcessByAge(const NordicMarineHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_HOLD.EXCESSBYAGE", 0.95);
    if (in.quantity > 50000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarineHoldRater::rateLoadingForPeril(const NordicMarineHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_HOLD.LOADINGFORPERIL", 1.10);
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

double NordicMarineHoldRater::rateBrokerageByAge(const NordicMarineHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_HOLD.BROKERAGEBYAGE", 1.00);
    if (in.quantity > 50000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
