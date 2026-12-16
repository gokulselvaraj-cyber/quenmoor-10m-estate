// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/project_settlement_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ProjectSettlementRater::ProjectSettlementRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for project settlement");
    }
}

double ProjectSettlementRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ProjectSettlementRater::baseRate(const ProjectSettlementInput& in) const {
    const double rate = lookup("PROJECT_SETTLEMENT.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> ProjectSettlementRater::validate(const ProjectSettlementInput& in) const {
    std::vector<std::string> problems;
    if (in.settlement_no.empty()) problems.emplace_back("settlement no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    return problems;
}

double ProjectSettlementRater::rateLevy(const ProjectSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_SETTLEMENT.LEVY", 1.10);
    if (in.deductible_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ProjectSettlementRater::rateDiscountByRoute(const ProjectSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_SETTLEMENT.DISCOUNTBYROUTE", 0.95);
    if (in.sum_insured > 1000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ProjectSettlementRater::rateLoadingByClass(const ProjectSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_SETTLEMENT.LOADINGBYCLASS", 1.25);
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

double ProjectSettlementRater::rateBrokerageByClass(const ProjectSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_SETTLEMENT.BROKERAGEBYCLASS", 0.95);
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

double ProjectSettlementRater::rateCommissionForTerm(const ProjectSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_SETTLEMENT.COMMISSIONFORTERM", 1.00);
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

}  // namespace qnm::pricing
