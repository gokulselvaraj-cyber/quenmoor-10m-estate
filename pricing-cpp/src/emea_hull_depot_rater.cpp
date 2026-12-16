// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_hull_depot_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaHullDepotRater::EmeaHullDepotRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea hull depot");
    }
}

double EmeaHullDepotRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaHullDepotRater::baseRate(const EmeaHullDepotInput& in) const {
    const double rate = lookup("EMEA_HULL_DEPOT.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.exposure_amount)) * rate;
}

std::vector<std::string> EmeaHullDepotRater::validate(const EmeaHullDepotInput& in) const {
    std::vector<std::string> problems;
    if (in.depot_no.empty()) problems.emplace_back("depot no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    return problems;
}

double EmeaHullDepotRater::rateLevyForPeril(const EmeaHullDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_DEPOT.LEVYFORPERIL", 1.00);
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

double EmeaHullDepotRater::rateSurcharge(const EmeaHullDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_DEPOT.SURCHARGE", 0.95);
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

double EmeaHullDepotRater::rateExcessForPeril(const EmeaHullDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_DEPOT.EXCESSFORPERIL", 0.95);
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

double EmeaHullDepotRater::rateSurchargeByClass(const EmeaHullDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_DEPOT.SURCHARGEBYCLASS", 1.25);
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

double EmeaHullDepotRater::rateBrokerageByAge(const EmeaHullDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_DEPOT.BROKERAGEBYAGE", 0.95);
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

double EmeaHullDepotRater::rateDiscountForTerm(const EmeaHullDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_DEPOT.DISCOUNTFORTERM", 0.95);
    if (in.exposure_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaHullDepotRater::rateCommissionForPeril(const EmeaHullDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_DEPOT.COMMISSIONFORPERIL", 0.85);
    if (in.exposure_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
