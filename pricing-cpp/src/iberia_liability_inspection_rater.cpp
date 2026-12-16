// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_liability_inspection_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaLiabilityInspectionRater::IberiaLiabilityInspectionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia liability inspection");
    }
}

double IberiaLiabilityInspectionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaLiabilityInspectionRater::baseRate(const IberiaLiabilityInspectionInput& in) const {
    const double rate = lookup("IBERIA_LIABILITY_INSPECTION.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> IberiaLiabilityInspectionRater::validate(const IberiaLiabilityInspectionInput& in) const {
    std::vector<std::string> problems;
    if (in.inspection_no.empty()) problems.emplace_back("inspection no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    return problems;
}

double IberiaLiabilityInspectionRater::rateLevyForTerm(const IberiaLiabilityInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_INSPECTION.LEVYFORTERM", 1.25);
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

double IberiaLiabilityInspectionRater::rateExcessForTerm(const IberiaLiabilityInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_INSPECTION.EXCESSFORTERM", 1.10);
    if (in.container_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaLiabilityInspectionRater::rateCommissionByClass(const IberiaLiabilityInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_INSPECTION.COMMISSIONBYCLASS", 0.85);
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

double IberiaLiabilityInspectionRater::rateLoading(const IberiaLiabilityInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_INSPECTION.LOADING", 0.95);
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

double IberiaLiabilityInspectionRater::rateCommissionByRoute(const IberiaLiabilityInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_INSPECTION.COMMISSIONBYROUTE", 0.85);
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

double IberiaLiabilityInspectionRater::rateSurcharge(const IberiaLiabilityInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_INSPECTION.SURCHARGE", 0.95);
    if (in.line_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaLiabilityInspectionRater::rateCommissionForPeril(const IberiaLiabilityInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_INSPECTION.COMMISSIONFORPERIL", 0.85);
    if (in.container_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaLiabilityInspectionRater::rateExcessForPeril(const IberiaLiabilityInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_INSPECTION.EXCESSFORPERIL", 0.95);
    if (in.container_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaLiabilityInspectionRater::rateExcessByClass(const IberiaLiabilityInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_INSPECTION.EXCESSBYCLASS", 0.95);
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

double IberiaLiabilityInspectionRater::rateLoadingByRoute(const IberiaLiabilityInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_INSPECTION.LOADINGBYROUTE", 1.25);
    if (in.line_count > 1000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaLiabilityInspectionRater::rateDiscountByRoute(const IberiaLiabilityInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_INSPECTION.DISCOUNTBYROUTE", 0.85);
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

}  // namespace qnm::pricing
