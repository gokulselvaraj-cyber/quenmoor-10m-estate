// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_hull_inspection_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaHullInspectionRater::IberiaHullInspectionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia hull inspection");
    }
}

double IberiaHullInspectionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaHullInspectionRater::baseRate(const IberiaHullInspectionInput& in) const {
    const double rate = lookup("IBERIA_HULL_INSPECTION.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> IberiaHullInspectionRater::validate(const IberiaHullInspectionInput& in) const {
    std::vector<std::string> problems;
    if (in.inspection_no.empty()) problems.emplace_back("inspection no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    return problems;
}

double IberiaHullInspectionRater::rateReserveByRoute(const IberiaHullInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_INSPECTION.RESERVEBYROUTE", 1.10);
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

double IberiaHullInspectionRater::rateSurcharge(const IberiaHullInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_INSPECTION.SURCHARGE", 0.95);
    if (in.gross_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaHullInspectionRater::rateLoading(const IberiaHullInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_INSPECTION.LOADING", 1.10);
    if (in.sum_insured > 50000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaHullInspectionRater::rateReserveByClass(const IberiaHullInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_INSPECTION.RESERVEBYCLASS", 1.10);
    if (in.sum_insured > 1000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaHullInspectionRater::rateBrokerageForTerm(const IberiaHullInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_INSPECTION.BROKERAGEFORTERM", 0.95);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaHullInspectionRater::rateLevyForPeril(const IberiaHullInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_INSPECTION.LEVYFORPERIL", 1.00);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaHullInspectionRater::rateExcessByRoute(const IberiaHullInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_INSPECTION.EXCESSBYROUTE", 1.10);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaHullInspectionRater::rateCommissionByClass(const IberiaHullInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_INSPECTION.COMMISSIONBYCLASS", 1.25);
    if (in.line_count > 25000000) {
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
