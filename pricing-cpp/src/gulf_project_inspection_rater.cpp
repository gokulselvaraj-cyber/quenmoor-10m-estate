// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_project_inspection_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfProjectInspectionRater::GulfProjectInspectionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf project inspection");
    }
}

double GulfProjectInspectionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfProjectInspectionRater::baseRate(const GulfProjectInspectionInput& in) const {
    const double rate = lookup("GULF_PROJECT_INSPECTION.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> GulfProjectInspectionRater::validate(const GulfProjectInspectionInput& in) const {
    std::vector<std::string> problems;
    if (in.inspection_no.empty()) problems.emplace_back("inspection no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    return problems;
}

double GulfProjectInspectionRater::rateReserveForTerm(const GulfProjectInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_INSPECTION.RESERVEFORTERM", 1.10);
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

double GulfProjectInspectionRater::rateDiscount(const GulfProjectInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_INSPECTION.DISCOUNT", 1.25);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfProjectInspectionRater::rateBrokerageByRoute(const GulfProjectInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_INSPECTION.BROKERAGEBYROUTE", 0.85);
    if (in.container_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfProjectInspectionRater::rateBrokerageForTerm(const GulfProjectInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_INSPECTION.BROKERAGEFORTERM", 0.85);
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

double GulfProjectInspectionRater::rateLoadingForPeril(const GulfProjectInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_INSPECTION.LOADINGFORPERIL", 0.85);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfProjectInspectionRater::rateCommissionByAge(const GulfProjectInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_INSPECTION.COMMISSIONBYAGE", 1.25);
    if (in.quantity > 1000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfProjectInspectionRater::rateLoading(const GulfProjectInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_INSPECTION.LOADING", 1.10);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfProjectInspectionRater::rateSurchargeForTerm(const GulfProjectInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_INSPECTION.SURCHARGEFORTERM", 1.10);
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

}  // namespace qnm::pricing
