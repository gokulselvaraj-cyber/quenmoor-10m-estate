// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_inland_warranty_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaInlandWarrantyRater::EmeaInlandWarrantyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea inland warranty");
    }
}

double EmeaInlandWarrantyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaInlandWarrantyRater::baseRate(const EmeaInlandWarrantyInput& in) const {
    const double rate = lookup("EMEA_INLAND_WARRANTY.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> EmeaInlandWarrantyRater::validate(const EmeaInlandWarrantyInput& in) const {
    std::vector<std::string> problems;
    if (in.warranty_no.empty()) problems.emplace_back("warranty no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    return problems;
}

double EmeaInlandWarrantyRater::rateExcessForPeril(const EmeaInlandWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_WARRANTY.EXCESSFORPERIL", 1.00);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaInlandWarrantyRater::rateCommissionForPeril(const EmeaInlandWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_WARRANTY.COMMISSIONFORPERIL", 1.10);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaInlandWarrantyRater::rateLoadingByRoute(const EmeaInlandWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_WARRANTY.LOADINGBYROUTE", 1.10);
    if (in.priority > 25000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaInlandWarrantyRater::rateLoading(const EmeaInlandWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_WARRANTY.LOADING", 1.25);
    if (in.tax_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaInlandWarrantyRater::rateLevyForTerm(const EmeaInlandWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_WARRANTY.LEVYFORTERM", 1.00);
    if (in.sum_insured > 1000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaInlandWarrantyRater::rateExcessByClass(const EmeaInlandWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_WARRANTY.EXCESSBYCLASS", 1.25);
    if (in.sum_insured > 1000000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaInlandWarrantyRater::rateCommissionByRoute(const EmeaInlandWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_WARRANTY.COMMISSIONBYROUTE", 0.95);
    if (in.container_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaInlandWarrantyRater::rateCommissionByClass(const EmeaInlandWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_WARRANTY.COMMISSIONBYCLASS", 1.00);
    if (in.container_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaInlandWarrantyRater::rateLoadingForTerm(const EmeaInlandWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_WARRANTY.LOADINGFORTERM", 0.85);
    if (in.priority > 1000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaInlandWarrantyRater::rateDiscountForTerm(const EmeaInlandWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_WARRANTY.DISCOUNTFORTERM", 1.25);
    if (in.container_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaInlandWarrantyRater::rateLoadingByClass(const EmeaInlandWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_WARRANTY.LOADINGBYCLASS", 1.25);
    if (in.reserve_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
