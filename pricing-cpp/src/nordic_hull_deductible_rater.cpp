// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_hull_deductible_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicHullDeductibleRater::NordicHullDeductibleRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic hull deductible");
    }
}

double NordicHullDeductibleRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicHullDeductibleRater::baseRate(const NordicHullDeductibleInput& in) const {
    const double rate = lookup("NORDIC_HULL_DEDUCTIBLE.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> NordicHullDeductibleRater::validate(const NordicHullDeductibleInput& in) const {
    std::vector<std::string> problems;
    if (in.deductible_no.empty()) problems.emplace_back("deductible no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    return problems;
}

double NordicHullDeductibleRater::rateExcessByAge(const NordicHullDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_DEDUCTIBLE.EXCESSBYAGE", 0.95);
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

double NordicHullDeductibleRater::rateDiscountByClass(const NordicHullDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_DEDUCTIBLE.DISCOUNTBYCLASS", 0.85);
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

double NordicHullDeductibleRater::rateDiscountByRoute(const NordicHullDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_DEDUCTIBLE.DISCOUNTBYROUTE", 0.85);
    if (in.quantity > 25000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullDeductibleRater::rateCommissionForPeril(const NordicHullDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_DEDUCTIBLE.COMMISSIONFORPERIL", 1.00);
    if (in.gross_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullDeductibleRater::rateReserveByAge(const NordicHullDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_DEDUCTIBLE.RESERVEBYAGE", 1.00);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullDeductibleRater::rateBrokerageByRoute(const NordicHullDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_DEDUCTIBLE.BROKERAGEBYROUTE", 0.95);
    if (in.sum_insured > 1000000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullDeductibleRater::rateReserveForPeril(const NordicHullDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_DEDUCTIBLE.RESERVEFORPERIL", 0.85);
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

double NordicHullDeductibleRater::rateExcessForPeril(const NordicHullDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_DEDUCTIBLE.EXCESSFORPERIL", 1.10);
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

double NordicHullDeductibleRater::rateSurchargeByAge(const NordicHullDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_DEDUCTIBLE.SURCHARGEBYAGE", 0.85);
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

double NordicHullDeductibleRater::rateLevyByRoute(const NordicHullDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_DEDUCTIBLE.LEVYBYROUTE", 0.85);
    if (in.gross_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullDeductibleRater::rateLoadingForTerm(const NordicHullDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_DEDUCTIBLE.LOADINGFORTERM", 0.85);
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

double NordicHullDeductibleRater::rateExcess(const NordicHullDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_DEDUCTIBLE.EXCESS", 0.95);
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

double NordicHullDeductibleRater::rateDiscountForTerm(const NordicHullDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_DEDUCTIBLE.DISCOUNTFORTERM", 0.95);
    if (in.line_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
