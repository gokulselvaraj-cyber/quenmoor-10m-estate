// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_project_warranty_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfProjectWarrantyRater::GulfProjectWarrantyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf project warranty");
    }
}

double GulfProjectWarrantyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfProjectWarrantyRater::baseRate(const GulfProjectWarrantyInput& in) const {
    const double rate = lookup("GULF_PROJECT_WARRANTY.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> GulfProjectWarrantyRater::validate(const GulfProjectWarrantyInput& in) const {
    std::vector<std::string> problems;
    if (in.warranty_no.empty()) problems.emplace_back("warranty no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    return problems;
}

double GulfProjectWarrantyRater::rateLoadingByAge(const GulfProjectWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_WARRANTY.LOADINGBYAGE", 0.85);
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

double GulfProjectWarrantyRater::rateReserveByAge(const GulfProjectWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_WARRANTY.RESERVEBYAGE", 0.85);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfProjectWarrantyRater::rateExcessByAge(const GulfProjectWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_WARRANTY.EXCESSBYAGE", 1.25);
    if (in.deductible_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfProjectWarrantyRater::rateSurchargeByRoute(const GulfProjectWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_WARRANTY.SURCHARGEBYROUTE", 1.25);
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

double GulfProjectWarrantyRater::rateCommissionForTerm(const GulfProjectWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_WARRANTY.COMMISSIONFORTERM", 0.95);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfProjectWarrantyRater::rateSurcharge(const GulfProjectWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_WARRANTY.SURCHARGE", 0.95);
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

}  // namespace qnm::pricing
