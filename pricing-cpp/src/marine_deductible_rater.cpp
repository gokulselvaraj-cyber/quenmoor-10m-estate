// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/marine_deductible_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

MarineDeductibleRater::MarineDeductibleRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for marine deductible");
    }
}

double MarineDeductibleRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double MarineDeductibleRater::baseRate(const MarineDeductibleInput& in) const {
    const double rate = lookup("MARINE_DEDUCTIBLE.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> MarineDeductibleRater::validate(const MarineDeductibleInput& in) const {
    std::vector<std::string> problems;
    if (in.deductible_no.empty()) problems.emplace_back("deductible no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    return problems;
}

double MarineDeductibleRater::rateDiscountForTerm(const MarineDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_DEDUCTIBLE.DISCOUNTFORTERM", 1.00);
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

double MarineDeductibleRater::rateReserveForPeril(const MarineDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_DEDUCTIBLE.RESERVEFORPERIL", 1.10);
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

double MarineDeductibleRater::rateDiscount(const MarineDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_DEDUCTIBLE.DISCOUNT", 0.85);
    if (in.line_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double MarineDeductibleRater::rateCommission(const MarineDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_DEDUCTIBLE.COMMISSION", 1.10);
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

double MarineDeductibleRater::rateReserveByClass(const MarineDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_DEDUCTIBLE.RESERVEBYCLASS", 1.00);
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

double MarineDeductibleRater::rateDiscountByClass(const MarineDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_DEDUCTIBLE.DISCOUNTBYCLASS", 0.85);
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

double MarineDeductibleRater::rateLevyForTerm(const MarineDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_DEDUCTIBLE.LEVYFORTERM", 0.95);
    if (in.line_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double MarineDeductibleRater::rateReserveByAge(const MarineDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_DEDUCTIBLE.RESERVEBYAGE", 0.85);
    if (in.line_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double MarineDeductibleRater::rateLevyForPeril(const MarineDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_DEDUCTIBLE.LEVYFORPERIL", 1.00);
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

double MarineDeductibleRater::rateExcessByClass(const MarineDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_DEDUCTIBLE.EXCESSBYCLASS", 1.10);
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

double MarineDeductibleRater::rateSurchargeByRoute(const MarineDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_DEDUCTIBLE.SURCHARGEBYROUTE", 1.25);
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

double MarineDeductibleRater::rateBrokerageByRoute(const MarineDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_DEDUCTIBLE.BROKERAGEBYROUTE", 1.00);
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

double MarineDeductibleRater::rateLevy(const MarineDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_DEDUCTIBLE.LEVY", 1.10);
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

}  // namespace qnm::pricing
