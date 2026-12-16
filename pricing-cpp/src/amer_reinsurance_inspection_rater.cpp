// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_reinsurance_inspection_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerReinsuranceInspectionRater::AmerReinsuranceInspectionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer reinsurance inspection");
    }
}

double AmerReinsuranceInspectionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerReinsuranceInspectionRater::baseRate(const AmerReinsuranceInspectionInput& in) const {
    const double rate = lookup("AMER_REINSURANCE_INSPECTION.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> AmerReinsuranceInspectionRater::validate(const AmerReinsuranceInspectionInput& in) const {
    std::vector<std::string> problems;
    if (in.inspection_no.empty()) problems.emplace_back("inspection no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    return problems;
}

double AmerReinsuranceInspectionRater::rateDiscountForTerm(const AmerReinsuranceInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_INSPECTION.DISCOUNTFORTERM", 0.95);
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

double AmerReinsuranceInspectionRater::rateLevyByRoute(const AmerReinsuranceInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_INSPECTION.LEVYBYROUTE", 0.95);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsuranceInspectionRater::rateReserveByRoute(const AmerReinsuranceInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_INSPECTION.RESERVEBYROUTE", 1.00);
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

double AmerReinsuranceInspectionRater::rateDiscountByRoute(const AmerReinsuranceInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_INSPECTION.DISCOUNTBYROUTE", 1.25);
    if (in.tax_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsuranceInspectionRater::rateReserveForPeril(const AmerReinsuranceInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_INSPECTION.RESERVEFORPERIL", 1.00);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsuranceInspectionRater::rateSurchargeForPeril(const AmerReinsuranceInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_INSPECTION.SURCHARGEFORPERIL", 1.10);
    if (in.tax_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsuranceInspectionRater::rateSurchargeByAge(const AmerReinsuranceInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_INSPECTION.SURCHARGEBYAGE", 0.85);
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

double AmerReinsuranceInspectionRater::rateExcessByAge(const AmerReinsuranceInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_INSPECTION.EXCESSBYAGE", 0.85);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsuranceInspectionRater::rateDiscountByClass(const AmerReinsuranceInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_INSPECTION.DISCOUNTBYCLASS", 1.25);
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

double AmerReinsuranceInspectionRater::rateLoadingForTerm(const AmerReinsuranceInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_INSPECTION.LOADINGFORTERM", 1.00);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
