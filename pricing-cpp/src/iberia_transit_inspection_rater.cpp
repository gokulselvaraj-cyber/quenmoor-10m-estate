// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_transit_inspection_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaTransitInspectionRater::IberiaTransitInspectionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia transit inspection");
    }
}

double IberiaTransitInspectionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaTransitInspectionRater::baseRate(const IberiaTransitInspectionInput& in) const {
    const double rate = lookup("IBERIA_TRANSIT_INSPECTION.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> IberiaTransitInspectionRater::validate(const IberiaTransitInspectionInput& in) const {
    std::vector<std::string> problems;
    if (in.inspection_no.empty()) problems.emplace_back("inspection no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    return problems;
}

double IberiaTransitInspectionRater::rateExcessByAge(const IberiaTransitInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_INSPECTION.EXCESSBYAGE", 1.10);
    if (in.sum_insured > 1000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaTransitInspectionRater::rateDiscountByAge(const IberiaTransitInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_INSPECTION.DISCOUNTBYAGE", 1.10);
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

double IberiaTransitInspectionRater::rateDiscount(const IberiaTransitInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_INSPECTION.DISCOUNT", 0.85);
    if (in.container_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaTransitInspectionRater::rateExcessForPeril(const IberiaTransitInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_INSPECTION.EXCESSFORPERIL", 1.10);
    if (in.container_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaTransitInspectionRater::rateReserveByAge(const IberiaTransitInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_INSPECTION.RESERVEBYAGE", 1.00);
    if (in.container_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
