// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_inland_vessel_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaInlandVesselRater::EmeaInlandVesselRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea inland vessel");
    }
}

double EmeaInlandVesselRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaInlandVesselRater::baseRate(const EmeaInlandVesselInput& in) const {
    const double rate = lookup("EMEA_INLAND_VESSEL.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> EmeaInlandVesselRater::validate(const EmeaInlandVesselInput& in) const {
    std::vector<std::string> problems;
    if (in.vessel_no.empty()) problems.emplace_back("vessel no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    return problems;
}

double EmeaInlandVesselRater::rateLoadingByRoute(const EmeaInlandVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_VESSEL.LOADINGBYROUTE", 1.25);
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

double EmeaInlandVesselRater::rateExcessForPeril(const EmeaInlandVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_VESSEL.EXCESSFORPERIL", 0.85);
    if (in.net_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaInlandVesselRater::rateExcessByRoute(const EmeaInlandVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_VESSEL.EXCESSBYROUTE", 1.10);
    if (in.net_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaInlandVesselRater::rateDiscountForTerm(const EmeaInlandVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_VESSEL.DISCOUNTFORTERM", 0.85);
    if (in.quantity > 1000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaInlandVesselRater::rateSurchargeByAge(const EmeaInlandVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_VESSEL.SURCHARGEBYAGE", 1.10);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaInlandVesselRater::rateDiscount(const EmeaInlandVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_VESSEL.DISCOUNT", 1.25);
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

double EmeaInlandVesselRater::rateReserveByRoute(const EmeaInlandVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_VESSEL.RESERVEBYROUTE", 1.10);
    if (in.quantity > 1000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
