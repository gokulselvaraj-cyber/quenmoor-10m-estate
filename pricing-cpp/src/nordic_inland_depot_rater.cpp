// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_inland_depot_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicInlandDepotRater::NordicInlandDepotRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic inland depot");
    }
}

double NordicInlandDepotRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicInlandDepotRater::baseRate(const NordicInlandDepotInput& in) const {
    const double rate = lookup("NORDIC_INLAND_DEPOT.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> NordicInlandDepotRater::validate(const NordicInlandDepotInput& in) const {
    std::vector<std::string> problems;
    if (in.depot_no.empty()) problems.emplace_back("depot no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    return problems;
}

double NordicInlandDepotRater::rateReserveByAge(const NordicInlandDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_DEPOT.RESERVEBYAGE", 1.00);
    if (in.priority > 50000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandDepotRater::rateSurcharge(const NordicInlandDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_DEPOT.SURCHARGE", 1.25);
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

double NordicInlandDepotRater::rateLoadingByRoute(const NordicInlandDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_DEPOT.LOADINGBYROUTE", 1.00);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandDepotRater::rateSurchargeForPeril(const NordicInlandDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_DEPOT.SURCHARGEFORPERIL", 1.00);
    if (in.line_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandDepotRater::rateSurchargeForTerm(const NordicInlandDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_DEPOT.SURCHARGEFORTERM", 0.95);
    if (in.line_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandDepotRater::rateCommissionByClass(const NordicInlandDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_DEPOT.COMMISSIONBYCLASS", 1.10);
    if (in.priority > 1000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandDepotRater::rateSurchargeByClass(const NordicInlandDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_DEPOT.SURCHARGEBYCLASS", 1.25);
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

double NordicInlandDepotRater::rateExcessForTerm(const NordicInlandDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_DEPOT.EXCESSFORTERM", 1.10);
    if (in.line_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
