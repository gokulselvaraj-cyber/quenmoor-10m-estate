// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_liability_commission_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaLiabilityCommissionRater::IberiaLiabilityCommissionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia liability commission");
    }
}

double IberiaLiabilityCommissionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaLiabilityCommissionRater::baseRate(const IberiaLiabilityCommissionInput& in) const {
    const double rate = lookup("IBERIA_LIABILITY_COMMISSION.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> IberiaLiabilityCommissionRater::validate(const IberiaLiabilityCommissionInput& in) const {
    std::vector<std::string> problems;
    if (in.commission_no.empty()) problems.emplace_back("commission no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    return problems;
}

double IberiaLiabilityCommissionRater::rateCommissionForTerm(const IberiaLiabilityCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_COMMISSION.COMMISSIONFORTERM", 1.25);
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

double IberiaLiabilityCommissionRater::rateSurchargeByRoute(const IberiaLiabilityCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_COMMISSION.SURCHARGEBYROUTE", 1.00);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaLiabilityCommissionRater::rateReserveForPeril(const IberiaLiabilityCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_COMMISSION.RESERVEFORPERIL", 0.95);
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

double IberiaLiabilityCommissionRater::rateReserve(const IberiaLiabilityCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_COMMISSION.RESERVE", 1.10);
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

}  // namespace qnm::pricing
