// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_inland_bordereau_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicInlandBordereauRater::NordicInlandBordereauRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic inland bordereau");
    }
}

double NordicInlandBordereauRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicInlandBordereauRater::baseRate(const NordicInlandBordereauInput& in) const {
    const double rate = lookup("NORDIC_INLAND_BORDEREAU.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> NordicInlandBordereauRater::validate(const NordicInlandBordereauInput& in) const {
    std::vector<std::string> problems;
    if (in.bordereau_no.empty()) problems.emplace_back("bordereau no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    return problems;
}

double NordicInlandBordereauRater::rateCommission(const NordicInlandBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_BORDEREAU.COMMISSION", 0.85);
    if (in.gross_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandBordereauRater::rateSurchargeForPeril(const NordicInlandBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_BORDEREAU.SURCHARGEFORPERIL", 1.25);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandBordereauRater::rateExcessByAge(const NordicInlandBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_BORDEREAU.EXCESSBYAGE", 1.10);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandBordereauRater::rateDiscountByRoute(const NordicInlandBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_BORDEREAU.DISCOUNTBYROUTE", 0.95);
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

double NordicInlandBordereauRater::rateLoading(const NordicInlandBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_BORDEREAU.LOADING", 0.95);
    if (in.priority > 50000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
