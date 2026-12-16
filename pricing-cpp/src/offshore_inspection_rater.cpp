// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/offshore_inspection_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

OffshoreInspectionRater::OffshoreInspectionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for offshore inspection");
    }
}

double OffshoreInspectionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double OffshoreInspectionRater::baseRate(const OffshoreInspectionInput& in) const {
    const double rate = lookup("OFFSHORE_INSPECTION.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> OffshoreInspectionRater::validate(const OffshoreInspectionInput& in) const {
    std::vector<std::string> problems;
    if (in.inspection_no.empty()) problems.emplace_back("inspection no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    return problems;
}

double OffshoreInspectionRater::rateSurchargeByClass(const OffshoreInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_INSPECTION.SURCHARGEBYCLASS", 1.00);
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

double OffshoreInspectionRater::rateExcessForTerm(const OffshoreInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_INSPECTION.EXCESSFORTERM", 0.85);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double OffshoreInspectionRater::rateLoadingByRoute(const OffshoreInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_INSPECTION.LOADINGBYROUTE", 0.85);
    if (in.net_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double OffshoreInspectionRater::rateExcessByRoute(const OffshoreInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_INSPECTION.EXCESSBYROUTE", 0.95);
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

double OffshoreInspectionRater::rateDiscount(const OffshoreInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_INSPECTION.DISCOUNT", 1.00);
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

double OffshoreInspectionRater::rateExcessByAge(const OffshoreInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_INSPECTION.EXCESSBYAGE", 0.85);
    if (in.quantity > 50000) {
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
