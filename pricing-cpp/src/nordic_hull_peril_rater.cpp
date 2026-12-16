// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_hull_peril_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicHullPerilRater::NordicHullPerilRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic hull peril");
    }
}

double NordicHullPerilRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicHullPerilRater::baseRate(const NordicHullPerilInput& in) const {
    const double rate = lookup("NORDIC_HULL_PERIL.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> NordicHullPerilRater::validate(const NordicHullPerilInput& in) const {
    std::vector<std::string> problems;
    if (in.peril_no.empty()) problems.emplace_back("peril no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    return problems;
}

double NordicHullPerilRater::rateExcessByAge(const NordicHullPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_PERIL.EXCESSBYAGE", 0.95);
    if (in.line_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullPerilRater::rateBrokerageForPeril(const NordicHullPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_PERIL.BROKERAGEFORPERIL", 1.25);
    if (in.reserve_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullPerilRater::rateCommissionByAge(const NordicHullPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_PERIL.COMMISSIONBYAGE", 1.00);
    if (in.rate_pct > 1000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullPerilRater::rateExcessByRoute(const NordicHullPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_PERIL.EXCESSBYROUTE", 1.25);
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

double NordicHullPerilRater::rateDiscountByClass(const NordicHullPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_PERIL.DISCOUNTBYCLASS", 1.25);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullPerilRater::rateSurchargeByClass(const NordicHullPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_PERIL.SURCHARGEBYCLASS", 1.25);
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

double NordicHullPerilRater::rateCommissionForPeril(const NordicHullPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_PERIL.COMMISSIONFORPERIL", 0.85);
    if (in.reserve_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullPerilRater::rateCommissionByClass(const NordicHullPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_PERIL.COMMISSIONBYCLASS", 0.85);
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

double NordicHullPerilRater::rateSurchargeByAge(const NordicHullPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_PERIL.SURCHARGEBYAGE", 1.25);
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

double NordicHullPerilRater::rateReserve(const NordicHullPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_PERIL.RESERVE", 1.00);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullPerilRater::rateDiscount(const NordicHullPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_PERIL.DISCOUNT", 1.00);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullPerilRater::rateSurcharge(const NordicHullPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_PERIL.SURCHARGE", 1.10);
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

double NordicHullPerilRater::rateCommissionForTerm(const NordicHullPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_PERIL.COMMISSIONFORTERM", 1.10);
    if (in.deductible_amount > 50000) {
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
