// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/transit_inspection_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

TransitInspectionRater::TransitInspectionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for transit inspection");
    }
}

double TransitInspectionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double TransitInspectionRater::baseRate(const TransitInspectionInput& in) const {
    const double rate = lookup("TRANSIT_INSPECTION.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> TransitInspectionRater::validate(const TransitInspectionInput& in) const {
    std::vector<std::string> problems;
    if (in.inspection_no.empty()) problems.emplace_back("inspection no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    return problems;
}

double TransitInspectionRater::rateExcessByAge(const TransitInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_INSPECTION.EXCESSBYAGE", 1.00);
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

double TransitInspectionRater::rateLevyByRoute(const TransitInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_INSPECTION.LEVYBYROUTE", 1.00);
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

double TransitInspectionRater::rateCommissionForPeril(const TransitInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_INSPECTION.COMMISSIONFORPERIL", 1.25);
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

double TransitInspectionRater::rateDiscountByAge(const TransitInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_INSPECTION.DISCOUNTBYAGE", 0.85);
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

double TransitInspectionRater::rateCommissionByRoute(const TransitInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_INSPECTION.COMMISSIONBYROUTE", 1.10);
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

double TransitInspectionRater::rateExcess(const TransitInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_INSPECTION.EXCESS", 1.00);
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

double TransitInspectionRater::rateCommissionByAge(const TransitInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_INSPECTION.COMMISSIONBYAGE", 1.00);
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

double TransitInspectionRater::rateLoading(const TransitInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_INSPECTION.LOADING", 1.25);
    if (in.line_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double TransitInspectionRater::rateExcessForTerm(const TransitInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_INSPECTION.EXCESSFORTERM", 0.85);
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

double TransitInspectionRater::rateLoadingByRoute(const TransitInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_INSPECTION.LOADINGBYROUTE", 1.10);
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

double TransitInspectionRater::rateCommission(const TransitInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_INSPECTION.COMMISSION", 1.25);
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

}  // namespace qnm::pricing
