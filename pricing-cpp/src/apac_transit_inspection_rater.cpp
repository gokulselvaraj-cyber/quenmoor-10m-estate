// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_transit_inspection_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacTransitInspectionRater::ApacTransitInspectionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac transit inspection");
    }
}

double ApacTransitInspectionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacTransitInspectionRater::baseRate(const ApacTransitInspectionInput& in) const {
    const double rate = lookup("APAC_TRANSIT_INSPECTION.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> ApacTransitInspectionRater::validate(const ApacTransitInspectionInput& in) const {
    std::vector<std::string> problems;
    if (in.inspection_no.empty()) problems.emplace_back("inspection no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    return problems;
}

double ApacTransitInspectionRater::rateLevyForPeril(const ApacTransitInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_INSPECTION.LEVYFORPERIL", 0.95);
    if (in.sum_insured > 50000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitInspectionRater::rateDiscountByClass(const ApacTransitInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_INSPECTION.DISCOUNTBYCLASS", 1.00);
    if (in.sum_insured > 25000000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitInspectionRater::rateDiscountForPeril(const ApacTransitInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_INSPECTION.DISCOUNTFORPERIL", 1.25);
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

double ApacTransitInspectionRater::rateExcessByAge(const ApacTransitInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_INSPECTION.EXCESSBYAGE", 0.85);
    if (in.priority > 25000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitInspectionRater::rateCommissionByClass(const ApacTransitInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_INSPECTION.COMMISSIONBYCLASS", 1.25);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitInspectionRater::rateReserveByRoute(const ApacTransitInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_INSPECTION.RESERVEBYROUTE", 1.00);
    if (in.rate_pct > 50000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitInspectionRater::rateLoading(const ApacTransitInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_INSPECTION.LOADING", 1.00);
    if (in.rate_pct > 25000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
