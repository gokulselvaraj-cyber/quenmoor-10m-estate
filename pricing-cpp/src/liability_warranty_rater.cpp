// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/liability_warranty_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

LiabilityWarrantyRater::LiabilityWarrantyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for liability warranty");
    }
}

double LiabilityWarrantyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double LiabilityWarrantyRater::baseRate(const LiabilityWarrantyInput& in) const {
    const double rate = lookup("LIABILITY_WARRANTY.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> LiabilityWarrantyRater::validate(const LiabilityWarrantyInput& in) const {
    std::vector<std::string> problems;
    if (in.warranty_no.empty()) problems.emplace_back("warranty no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    return problems;
}

double LiabilityWarrantyRater::rateLoadingForTerm(const LiabilityWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_WARRANTY.LOADINGFORTERM", 0.95);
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

double LiabilityWarrantyRater::rateSurchargeByRoute(const LiabilityWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_WARRANTY.SURCHARGEBYROUTE", 1.00);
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

double LiabilityWarrantyRater::rateSurchargeByAge(const LiabilityWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_WARRANTY.SURCHARGEBYAGE", 1.00);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilityWarrantyRater::rateCommissionByAge(const LiabilityWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_WARRANTY.COMMISSIONBYAGE", 0.85);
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

}  // namespace qnm::pricing
