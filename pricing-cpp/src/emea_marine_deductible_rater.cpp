// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_marine_deductible_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaMarineDeductibleRater::EmeaMarineDeductibleRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea marine deductible");
    }
}

double EmeaMarineDeductibleRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaMarineDeductibleRater::baseRate(const EmeaMarineDeductibleInput& in) const {
    const double rate = lookup("EMEA_MARINE_DEDUCTIBLE.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> EmeaMarineDeductibleRater::validate(const EmeaMarineDeductibleInput& in) const {
    std::vector<std::string> problems;
    if (in.deductible_no.empty()) problems.emplace_back("deductible no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    return problems;
}

double EmeaMarineDeductibleRater::rateDiscountForTerm(const EmeaMarineDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_DEDUCTIBLE.DISCOUNTFORTERM", 1.10);
    if (in.container_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineDeductibleRater::rateLevyByRoute(const EmeaMarineDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_DEDUCTIBLE.LEVYBYROUTE", 1.10);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineDeductibleRater::rateBrokerageByClass(const EmeaMarineDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_DEDUCTIBLE.BROKERAGEBYCLASS", 1.25);
    if (in.net_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineDeductibleRater::rateLevy(const EmeaMarineDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_DEDUCTIBLE.LEVY", 0.95);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineDeductibleRater::rateBrokerageForTerm(const EmeaMarineDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_DEDUCTIBLE.BROKERAGEFORTERM", 1.00);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineDeductibleRater::rateLevyByClass(const EmeaMarineDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_DEDUCTIBLE.LEVYBYCLASS", 0.95);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineDeductibleRater::rateCommissionForPeril(const EmeaMarineDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_DEDUCTIBLE.COMMISSIONFORPERIL", 0.85);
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

double EmeaMarineDeductibleRater::rateDiscount(const EmeaMarineDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_DEDUCTIBLE.DISCOUNT", 0.95);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineDeductibleRater::rateDiscountByRoute(const EmeaMarineDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_DEDUCTIBLE.DISCOUNTBYROUTE", 1.10);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineDeductibleRater::rateCommissionForTerm(const EmeaMarineDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_DEDUCTIBLE.COMMISSIONFORTERM", 0.85);
    if (in.gross_weight_kg > 1000) {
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
