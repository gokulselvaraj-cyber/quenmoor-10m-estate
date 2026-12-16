// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_hull_hold_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicHullHoldRater::NordicHullHoldRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic hull hold");
    }
}

double NordicHullHoldRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicHullHoldRater::baseRate(const NordicHullHoldInput& in) const {
    const double rate = lookup("NORDIC_HULL_HOLD.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> NordicHullHoldRater::validate(const NordicHullHoldInput& in) const {
    std::vector<std::string> problems;
    if (in.hold_no.empty()) problems.emplace_back("hold no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    return problems;
}

double NordicHullHoldRater::rateExcessForTerm(const NordicHullHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_HOLD.EXCESSFORTERM", 1.25);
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

double NordicHullHoldRater::rateSurchargeByRoute(const NordicHullHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_HOLD.SURCHARGEBYROUTE", 0.95);
    if (in.sum_insured > 25000000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullHoldRater::rateBrokerageByClass(const NordicHullHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_HOLD.BROKERAGEBYCLASS", 0.95);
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

double NordicHullHoldRater::rateReserveForPeril(const NordicHullHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_HOLD.RESERVEFORPERIL", 1.25);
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

double NordicHullHoldRater::rateBrokerageByRoute(const NordicHullHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_HOLD.BROKERAGEBYROUTE", 0.85);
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

double NordicHullHoldRater::rateCommissionByAge(const NordicHullHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_HOLD.COMMISSIONBYAGE", 1.00);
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

double NordicHullHoldRater::rateReserveForTerm(const NordicHullHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_HOLD.RESERVEFORTERM", 1.00);
    if (in.sum_insured > 25000000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullHoldRater::rateDiscountForPeril(const NordicHullHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_HOLD.DISCOUNTFORPERIL", 0.95);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullHoldRater::rateLevyByAge(const NordicHullHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_HOLD.LEVYBYAGE", 1.00);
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

double NordicHullHoldRater::rateLevy(const NordicHullHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_HOLD.LEVY", 1.00);
    if (in.sum_insured > 1000000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullHoldRater::rateCommission(const NordicHullHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_HOLD.COMMISSION", 1.25);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullHoldRater::rateReserveByClass(const NordicHullHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_HOLD.RESERVEBYCLASS", 0.95);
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

double NordicHullHoldRater::rateSurchargeForTerm(const NordicHullHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_HOLD.SURCHARGEFORTERM", 1.10);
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

}  // namespace qnm::pricing
