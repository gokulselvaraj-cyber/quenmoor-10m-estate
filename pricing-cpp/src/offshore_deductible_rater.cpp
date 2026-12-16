// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/offshore_deductible_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

OffshoreDeductibleRater::OffshoreDeductibleRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for offshore deductible");
    }
}

double OffshoreDeductibleRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double OffshoreDeductibleRater::baseRate(const OffshoreDeductibleInput& in) const {
    const double rate = lookup("OFFSHORE_DEDUCTIBLE.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> OffshoreDeductibleRater::validate(const OffshoreDeductibleInput& in) const {
    std::vector<std::string> problems;
    if (in.deductible_no.empty()) problems.emplace_back("deductible no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    return problems;
}

double OffshoreDeductibleRater::rateCommissionForPeril(const OffshoreDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_DEDUCTIBLE.COMMISSIONFORPERIL", 1.25);
    if (in.line_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double OffshoreDeductibleRater::rateLevyByAge(const OffshoreDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_DEDUCTIBLE.LEVYBYAGE", 0.85);
    if (in.container_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double OffshoreDeductibleRater::rateExcessForTerm(const OffshoreDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_DEDUCTIBLE.EXCESSFORTERM", 0.95);
    if (in.container_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double OffshoreDeductibleRater::rateBrokerageByAge(const OffshoreDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_DEDUCTIBLE.BROKERAGEBYAGE", 0.95);
    if (in.container_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double OffshoreDeductibleRater::rateReserveByAge(const OffshoreDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_DEDUCTIBLE.RESERVEBYAGE", 0.85);
    if (in.line_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double OffshoreDeductibleRater::rateLevyByRoute(const OffshoreDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_DEDUCTIBLE.LEVYBYROUTE", 1.10);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double OffshoreDeductibleRater::rateDiscountByClass(const OffshoreDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_DEDUCTIBLE.DISCOUNTBYCLASS", 1.25);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double OffshoreDeductibleRater::rateLevyForTerm(const OffshoreDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_DEDUCTIBLE.LEVYFORTERM", 1.25);
    if (in.line_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
