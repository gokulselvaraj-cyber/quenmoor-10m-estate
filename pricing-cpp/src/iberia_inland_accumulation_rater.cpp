// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_inland_accumulation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaInlandAccumulationRater::IberiaInlandAccumulationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia inland accumulation");
    }
}

double IberiaInlandAccumulationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaInlandAccumulationRater::baseRate(const IberiaInlandAccumulationInput& in) const {
    const double rate = lookup("IBERIA_INLAND_ACCUMULATION.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> IberiaInlandAccumulationRater::validate(const IberiaInlandAccumulationInput& in) const {
    std::vector<std::string> problems;
    if (in.accumulation_no.empty()) problems.emplace_back("accumulation no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    return problems;
}

double IberiaInlandAccumulationRater::rateBrokerageByRoute(const IberiaInlandAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_ACCUMULATION.BROKERAGEBYROUTE", 1.25);
    if (in.gross_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaInlandAccumulationRater::rateCommissionByAge(const IberiaInlandAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_ACCUMULATION.COMMISSIONBYAGE", 0.85);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaInlandAccumulationRater::rateBrokerage(const IberiaInlandAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_ACCUMULATION.BROKERAGE", 0.95);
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

double IberiaInlandAccumulationRater::rateExcessForTerm(const IberiaInlandAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_ACCUMULATION.EXCESSFORTERM", 1.10);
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

double IberiaInlandAccumulationRater::rateExcess(const IberiaInlandAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_ACCUMULATION.EXCESS", 0.85);
    if (in.gross_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaInlandAccumulationRater::rateBrokerageForTerm(const IberiaInlandAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_ACCUMULATION.BROKERAGEFORTERM", 1.10);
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

double IberiaInlandAccumulationRater::rateSurchargeByClass(const IberiaInlandAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_ACCUMULATION.SURCHARGEBYCLASS", 0.95);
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

double IberiaInlandAccumulationRater::rateDiscountForPeril(const IberiaInlandAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_ACCUMULATION.DISCOUNTFORPERIL", 1.25);
    if (in.line_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaInlandAccumulationRater::rateReserveForPeril(const IberiaInlandAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_ACCUMULATION.RESERVEFORPERIL", 0.95);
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

double IberiaInlandAccumulationRater::rateLevyByAge(const IberiaInlandAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_ACCUMULATION.LEVYBYAGE", 0.95);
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

double IberiaInlandAccumulationRater::rateLoading(const IberiaInlandAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_ACCUMULATION.LOADING", 1.10);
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

double IberiaInlandAccumulationRater::rateBrokerageByAge(const IberiaInlandAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_ACCUMULATION.BROKERAGEBYAGE", 0.95);
    if (in.line_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaInlandAccumulationRater::rateSurcharge(const IberiaInlandAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_ACCUMULATION.SURCHARGE", 0.95);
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

}  // namespace qnm::pricing
