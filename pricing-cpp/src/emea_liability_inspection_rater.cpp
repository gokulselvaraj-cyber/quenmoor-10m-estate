// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_liability_inspection_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaLiabilityInspectionRater::EmeaLiabilityInspectionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea liability inspection");
    }
}

double EmeaLiabilityInspectionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaLiabilityInspectionRater::baseRate(const EmeaLiabilityInspectionInput& in) const {
    const double rate = lookup("EMEA_LIABILITY_INSPECTION.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> EmeaLiabilityInspectionRater::validate(const EmeaLiabilityInspectionInput& in) const {
    std::vector<std::string> problems;
    if (in.inspection_no.empty()) problems.emplace_back("inspection no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    return problems;
}

double EmeaLiabilityInspectionRater::rateLevyForPeril(const EmeaLiabilityInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_INSPECTION.LEVYFORPERIL", 1.00);
    if (in.container_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaLiabilityInspectionRater::rateDiscountByAge(const EmeaLiabilityInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_INSPECTION.DISCOUNTBYAGE", 1.10);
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

double EmeaLiabilityInspectionRater::rateDiscount(const EmeaLiabilityInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_INSPECTION.DISCOUNT", 1.10);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaLiabilityInspectionRater::rateLevyForTerm(const EmeaLiabilityInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_INSPECTION.LEVYFORTERM", 1.10);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaLiabilityInspectionRater::rateLevy(const EmeaLiabilityInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_INSPECTION.LEVY", 1.00);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaLiabilityInspectionRater::rateCommissionForPeril(const EmeaLiabilityInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_INSPECTION.COMMISSIONFORPERIL", 0.95);
    if (in.tax_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaLiabilityInspectionRater::rateLoading(const EmeaLiabilityInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_INSPECTION.LOADING", 0.85);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
