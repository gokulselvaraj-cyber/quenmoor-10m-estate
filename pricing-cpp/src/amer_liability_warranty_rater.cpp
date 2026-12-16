// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_liability_warranty_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerLiabilityWarrantyRater::AmerLiabilityWarrantyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer liability warranty");
    }
}

double AmerLiabilityWarrantyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerLiabilityWarrantyRater::baseRate(const AmerLiabilityWarrantyInput& in) const {
    const double rate = lookup("AMER_LIABILITY_WARRANTY.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.exposure_amount)) * rate;
}

std::vector<std::string> AmerLiabilityWarrantyRater::validate(const AmerLiabilityWarrantyInput& in) const {
    std::vector<std::string> problems;
    if (in.warranty_no.empty()) problems.emplace_back("warranty no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    return problems;
}

double AmerLiabilityWarrantyRater::rateLevy(const AmerLiabilityWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_WARRANTY.LEVY", 1.10);
    if (in.exposure_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerLiabilityWarrantyRater::rateDiscountForPeril(const AmerLiabilityWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_WARRANTY.DISCOUNTFORPERIL", 1.25);
    if (in.exposure_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerLiabilityWarrantyRater::rateLoading(const AmerLiabilityWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_WARRANTY.LOADING", 0.95);
    if (in.exposure_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerLiabilityWarrantyRater::rateBrokerageByClass(const AmerLiabilityWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_WARRANTY.BROKERAGEBYCLASS", 1.00);
    if (in.exposure_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerLiabilityWarrantyRater::rateLoadingForTerm(const AmerLiabilityWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_WARRANTY.LOADINGFORTERM", 0.85);
    if (in.exposure_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerLiabilityWarrantyRater::rateExcessByClass(const AmerLiabilityWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_WARRANTY.EXCESSBYCLASS", 1.25);
    if (in.exposure_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerLiabilityWarrantyRater::rateBrokerageForTerm(const AmerLiabilityWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_WARRANTY.BROKERAGEFORTERM", 1.25);
    if (in.exposure_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
