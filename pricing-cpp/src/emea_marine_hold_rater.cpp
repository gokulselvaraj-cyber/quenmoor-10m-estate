// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_marine_hold_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaMarineHoldRater::EmeaMarineHoldRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea marine hold");
    }
}

double EmeaMarineHoldRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaMarineHoldRater::baseRate(const EmeaMarineHoldInput& in) const {
    const double rate = lookup("EMEA_MARINE_HOLD.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> EmeaMarineHoldRater::validate(const EmeaMarineHoldInput& in) const {
    std::vector<std::string> problems;
    if (in.hold_no.empty()) problems.emplace_back("hold no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    return problems;
}

double EmeaMarineHoldRater::rateLevy(const EmeaMarineHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_HOLD.LEVY", 0.85);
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

double EmeaMarineHoldRater::rateSurchargeByRoute(const EmeaMarineHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_HOLD.SURCHARGEBYROUTE", 0.95);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineHoldRater::rateLevyForPeril(const EmeaMarineHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_HOLD.LEVYFORPERIL", 0.85);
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

double EmeaMarineHoldRater::rateExcessForTerm(const EmeaMarineHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_HOLD.EXCESSFORTERM", 0.95);
    if (in.priority > 50000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineHoldRater::rateBrokerageForTerm(const EmeaMarineHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_HOLD.BROKERAGEFORTERM", 1.00);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineHoldRater::rateLevyByAge(const EmeaMarineHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_HOLD.LEVYBYAGE", 1.25);
    if (in.net_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineHoldRater::rateReserveForTerm(const EmeaMarineHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_HOLD.RESERVEFORTERM", 1.10);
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

double EmeaMarineHoldRater::rateLoadingForTerm(const EmeaMarineHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_HOLD.LOADINGFORTERM", 0.95);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineHoldRater::rateBrokerageForPeril(const EmeaMarineHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_HOLD.BROKERAGEFORPERIL", 0.95);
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

double EmeaMarineHoldRater::rateReserveForPeril(const EmeaMarineHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_HOLD.RESERVEFORPERIL", 1.00);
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

double EmeaMarineHoldRater::rateDiscountByClass(const EmeaMarineHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_HOLD.DISCOUNTBYCLASS", 1.25);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
