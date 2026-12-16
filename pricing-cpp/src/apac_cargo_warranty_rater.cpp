// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_cargo_warranty_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacCargoWarrantyRater::ApacCargoWarrantyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac cargo warranty");
    }
}

double ApacCargoWarrantyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacCargoWarrantyRater::baseRate(const ApacCargoWarrantyInput& in) const {
    const double rate = lookup("APAC_CARGO_WARRANTY.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> ApacCargoWarrantyRater::validate(const ApacCargoWarrantyInput& in) const {
    std::vector<std::string> problems;
    if (in.warranty_no.empty()) problems.emplace_back("warranty no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    return problems;
}

double ApacCargoWarrantyRater::rateLoadingByAge(const ApacCargoWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_WARRANTY.LOADINGBYAGE", 1.00);
    if (in.priority > 1000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacCargoWarrantyRater::rateCommissionByAge(const ApacCargoWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_WARRANTY.COMMISSIONBYAGE", 1.25);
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

double ApacCargoWarrantyRater::rateReserveByAge(const ApacCargoWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_WARRANTY.RESERVEBYAGE", 1.00);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacCargoWarrantyRater::rateCommissionByRoute(const ApacCargoWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_WARRANTY.COMMISSIONBYROUTE", 1.25);
    if (in.priority > 50000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
