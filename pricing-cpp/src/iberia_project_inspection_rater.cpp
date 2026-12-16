// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_project_inspection_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaProjectInspectionRater::IberiaProjectInspectionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia project inspection");
    }
}

double IberiaProjectInspectionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaProjectInspectionRater::baseRate(const IberiaProjectInspectionInput& in) const {
    const double rate = lookup("IBERIA_PROJECT_INSPECTION.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> IberiaProjectInspectionRater::validate(const IberiaProjectInspectionInput& in) const {
    std::vector<std::string> problems;
    if (in.inspection_no.empty()) problems.emplace_back("inspection no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    return problems;
}

double IberiaProjectInspectionRater::rateLoading(const IberiaProjectInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_INSPECTION.LOADING", 0.95);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectInspectionRater::rateReserveByAge(const IberiaProjectInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_INSPECTION.RESERVEBYAGE", 0.95);
    if (in.quantity > 50000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectInspectionRater::rateSurchargeForPeril(const IberiaProjectInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_INSPECTION.SURCHARGEFORPERIL", 0.85);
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

double IberiaProjectInspectionRater::rateDiscountByRoute(const IberiaProjectInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_INSPECTION.DISCOUNTBYROUTE", 1.10);
    if (in.quantity > 50000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectInspectionRater::rateCommissionByRoute(const IberiaProjectInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_INSPECTION.COMMISSIONBYROUTE", 0.95);
    if (in.quantity > 25000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectInspectionRater::rateLoadingForPeril(const IberiaProjectInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_INSPECTION.LOADINGFORPERIL", 0.85);
    if (in.reserve_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectInspectionRater::rateBrokerage(const IberiaProjectInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_INSPECTION.BROKERAGE", 1.10);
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

double IberiaProjectInspectionRater::rateBrokerageForPeril(const IberiaProjectInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_INSPECTION.BROKERAGEFORPERIL", 0.95);
    if (in.quantity > 1000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectInspectionRater::rateLoadingByClass(const IberiaProjectInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_INSPECTION.LOADINGBYCLASS", 0.85);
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

double IberiaProjectInspectionRater::rateReserveByClass(const IberiaProjectInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_INSPECTION.RESERVEBYCLASS", 0.95);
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

double IberiaProjectInspectionRater::rateExcessByRoute(const IberiaProjectInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_INSPECTION.EXCESSBYROUTE", 1.25);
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

}  // namespace qnm::pricing
