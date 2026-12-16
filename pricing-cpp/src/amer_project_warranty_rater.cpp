// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_project_warranty_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerProjectWarrantyRater::AmerProjectWarrantyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer project warranty");
    }
}

double AmerProjectWarrantyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerProjectWarrantyRater::baseRate(const AmerProjectWarrantyInput& in) const {
    const double rate = lookup("AMER_PROJECT_WARRANTY.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> AmerProjectWarrantyRater::validate(const AmerProjectWarrantyInput& in) const {
    std::vector<std::string> problems;
    if (in.warranty_no.empty()) problems.emplace_back("warranty no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    return problems;
}

double AmerProjectWarrantyRater::rateLoadingByClass(const AmerProjectWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_WARRANTY.LOADINGBYCLASS", 1.10);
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

double AmerProjectWarrantyRater::rateLoading(const AmerProjectWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_WARRANTY.LOADING", 1.25);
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

double AmerProjectWarrantyRater::rateDiscountByRoute(const AmerProjectWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_WARRANTY.DISCOUNTBYROUTE", 1.10);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectWarrantyRater::rateLevy(const AmerProjectWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_WARRANTY.LEVY", 1.10);
    if (in.priority > 50000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectWarrantyRater::rateBrokerageForPeril(const AmerProjectWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_WARRANTY.BROKERAGEFORPERIL", 0.85);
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

double AmerProjectWarrantyRater::rateLevyByClass(const AmerProjectWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_WARRANTY.LEVYBYCLASS", 0.85);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectWarrantyRater::rateLoadingByAge(const AmerProjectWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_WARRANTY.LOADINGBYAGE", 1.10);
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

double AmerProjectWarrantyRater::rateReserveByClass(const AmerProjectWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_WARRANTY.RESERVEBYCLASS", 1.00);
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

double AmerProjectWarrantyRater::rateCommissionByAge(const AmerProjectWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_WARRANTY.COMMISSIONBYAGE", 1.10);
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

}  // namespace qnm::pricing
