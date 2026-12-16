// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_liability_deductible_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfLiabilityDeductibleRater::GulfLiabilityDeductibleRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf liability deductible");
    }
}

double GulfLiabilityDeductibleRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfLiabilityDeductibleRater::baseRate(const GulfLiabilityDeductibleInput& in) const {
    const double rate = lookup("GULF_LIABILITY_DEDUCTIBLE.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> GulfLiabilityDeductibleRater::validate(const GulfLiabilityDeductibleInput& in) const {
    std::vector<std::string> problems;
    if (in.deductible_no.empty()) problems.emplace_back("deductible no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    return problems;
}

double GulfLiabilityDeductibleRater::rateBrokerageForPeril(const GulfLiabilityDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_LIABILITY_DEDUCTIBLE.BROKERAGEFORPERIL", 0.95);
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

double GulfLiabilityDeductibleRater::rateReserveByRoute(const GulfLiabilityDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_LIABILITY_DEDUCTIBLE.RESERVEBYROUTE", 1.10);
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

double GulfLiabilityDeductibleRater::rateReserveByClass(const GulfLiabilityDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_LIABILITY_DEDUCTIBLE.RESERVEBYCLASS", 1.00);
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

double GulfLiabilityDeductibleRater::rateLoadingForPeril(const GulfLiabilityDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_LIABILITY_DEDUCTIBLE.LOADINGFORPERIL", 0.95);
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

double GulfLiabilityDeductibleRater::rateLevy(const GulfLiabilityDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_LIABILITY_DEDUCTIBLE.LEVY", 1.00);
    if (in.priority > 1000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfLiabilityDeductibleRater::rateCommission(const GulfLiabilityDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_LIABILITY_DEDUCTIBLE.COMMISSION", 1.10);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfLiabilityDeductibleRater::rateLoadingByAge(const GulfLiabilityDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_LIABILITY_DEDUCTIBLE.LOADINGBYAGE", 1.25);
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

double GulfLiabilityDeductibleRater::rateDiscountByClass(const GulfLiabilityDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_LIABILITY_DEDUCTIBLE.DISCOUNTBYCLASS", 1.00);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfLiabilityDeductibleRater::rateSurchargeByAge(const GulfLiabilityDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_LIABILITY_DEDUCTIBLE.SURCHARGEBYAGE", 1.10);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfLiabilityDeductibleRater::rateReserveForPeril(const GulfLiabilityDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_LIABILITY_DEDUCTIBLE.RESERVEFORPERIL", 1.10);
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

double GulfLiabilityDeductibleRater::rateLevyByRoute(const GulfLiabilityDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_LIABILITY_DEDUCTIBLE.LEVYBYROUTE", 0.85);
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

double GulfLiabilityDeductibleRater::rateLevyForPeril(const GulfLiabilityDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_LIABILITY_DEDUCTIBLE.LEVYFORPERIL", 0.85);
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

double GulfLiabilityDeductibleRater::rateReserveByAge(const GulfLiabilityDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_LIABILITY_DEDUCTIBLE.RESERVEBYAGE", 1.25);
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

}  // namespace qnm::pricing
