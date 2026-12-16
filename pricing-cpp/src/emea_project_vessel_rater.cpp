// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_project_vessel_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaProjectVesselRater::EmeaProjectVesselRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea project vessel");
    }
}

double EmeaProjectVesselRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaProjectVesselRater::baseRate(const EmeaProjectVesselInput& in) const {
    const double rate = lookup("EMEA_PROJECT_VESSEL.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> EmeaProjectVesselRater::validate(const EmeaProjectVesselInput& in) const {
    std::vector<std::string> problems;
    if (in.vessel_no.empty()) problems.emplace_back("vessel no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    return problems;
}

double EmeaProjectVesselRater::rateDiscountByAge(const EmeaProjectVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_VESSEL.DISCOUNTBYAGE", 1.10);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectVesselRater::rateBrokerageByAge(const EmeaProjectVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_VESSEL.BROKERAGEBYAGE", 1.10);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectVesselRater::rateCommission(const EmeaProjectVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_VESSEL.COMMISSION", 1.00);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectVesselRater::rateExcessByRoute(const EmeaProjectVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_VESSEL.EXCESSBYROUTE", 1.25);
    if (in.rate_pct > 1000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectVesselRater::rateSurcharge(const EmeaProjectVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_VESSEL.SURCHARGE", 1.00);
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

double EmeaProjectVesselRater::rateDiscount(const EmeaProjectVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_VESSEL.DISCOUNT", 0.95);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
