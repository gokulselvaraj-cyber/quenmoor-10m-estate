// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_project_inspection_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerProjectInspectionRater::AmerProjectInspectionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer project inspection");
    }
}

double AmerProjectInspectionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerProjectInspectionRater::baseRate(const AmerProjectInspectionInput& in) const {
    const double rate = lookup("AMER_PROJECT_INSPECTION.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> AmerProjectInspectionRater::validate(const AmerProjectInspectionInput& in) const {
    std::vector<std::string> problems;
    if (in.inspection_no.empty()) problems.emplace_back("inspection no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    return problems;
}

double AmerProjectInspectionRater::rateCommissionByRoute(const AmerProjectInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_INSPECTION.COMMISSIONBYROUTE", 1.25);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectInspectionRater::rateLevyByRoute(const AmerProjectInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_INSPECTION.LEVYBYROUTE", 1.00);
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

double AmerProjectInspectionRater::rateExcessByAge(const AmerProjectInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_INSPECTION.EXCESSBYAGE", 0.95);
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

double AmerProjectInspectionRater::rateReserveByClass(const AmerProjectInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_INSPECTION.RESERVEBYCLASS", 1.00);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectInspectionRater::rateCommissionForTerm(const AmerProjectInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_INSPECTION.COMMISSIONFORTERM", 1.10);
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

double AmerProjectInspectionRater::rateBrokerageForTerm(const AmerProjectInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_INSPECTION.BROKERAGEFORTERM", 1.25);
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

double AmerProjectInspectionRater::rateLevy(const AmerProjectInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_INSPECTION.LEVY", 0.85);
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

double AmerProjectInspectionRater::rateDiscountForPeril(const AmerProjectInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_INSPECTION.DISCOUNTFORPERIL", 1.25);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectInspectionRater::rateLoadingByClass(const AmerProjectInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_INSPECTION.LOADINGBYCLASS", 1.25);
    if (in.rate_pct > 50000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectInspectionRater::rateBrokerageForPeril(const AmerProjectInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_INSPECTION.BROKERAGEFORPERIL", 0.85);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectInspectionRater::rateExcessForPeril(const AmerProjectInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_INSPECTION.EXCESSFORPERIL", 1.25);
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

double AmerProjectInspectionRater::rateBrokerage(const AmerProjectInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_INSPECTION.BROKERAGE", 1.00);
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

}  // namespace qnm::pricing
