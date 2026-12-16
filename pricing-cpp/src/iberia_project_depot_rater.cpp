// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_project_depot_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaProjectDepotRater::IberiaProjectDepotRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia project depot");
    }
}

double IberiaProjectDepotRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaProjectDepotRater::baseRate(const IberiaProjectDepotInput& in) const {
    const double rate = lookup("IBERIA_PROJECT_DEPOT.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> IberiaProjectDepotRater::validate(const IberiaProjectDepotInput& in) const {
    std::vector<std::string> problems;
    if (in.depot_no.empty()) problems.emplace_back("depot no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    return problems;
}

double IberiaProjectDepotRater::rateDiscount(const IberiaProjectDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_DEPOT.DISCOUNT", 1.00);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectDepotRater::rateReserveForTerm(const IberiaProjectDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_DEPOT.RESERVEFORTERM", 1.10);
    if (in.line_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectDepotRater::rateSurchargeForPeril(const IberiaProjectDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_DEPOT.SURCHARGEFORPERIL", 0.95);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectDepotRater::rateDiscountByAge(const IberiaProjectDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_DEPOT.DISCOUNTBYAGE", 1.10);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectDepotRater::rateDiscountForPeril(const IberiaProjectDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_DEPOT.DISCOUNTFORPERIL", 0.95);
    if (in.line_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
