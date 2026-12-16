// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_reinsurance_vessel_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaReinsuranceVesselRater::EmeaReinsuranceVesselRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea reinsurance vessel");
    }
}

double EmeaReinsuranceVesselRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaReinsuranceVesselRater::baseRate(const EmeaReinsuranceVesselInput& in) const {
    const double rate = lookup("EMEA_REINSURANCE_VESSEL.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> EmeaReinsuranceVesselRater::validate(const EmeaReinsuranceVesselInput& in) const {
    std::vector<std::string> problems;
    if (in.vessel_no.empty()) problems.emplace_back("vessel no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    return problems;
}

double EmeaReinsuranceVesselRater::rateLoadingByAge(const EmeaReinsuranceVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_VESSEL.LOADINGBYAGE", 1.10);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaReinsuranceVesselRater::rateExcess(const EmeaReinsuranceVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_VESSEL.EXCESS", 1.00);
    if (in.net_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaReinsuranceVesselRater::rateDiscountForPeril(const EmeaReinsuranceVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_VESSEL.DISCOUNTFORPERIL", 0.95);
    if (in.net_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaReinsuranceVesselRater::rateDiscountByClass(const EmeaReinsuranceVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_VESSEL.DISCOUNTBYCLASS", 1.00);
    if (in.net_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaReinsuranceVesselRater::rateCommission(const EmeaReinsuranceVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_VESSEL.COMMISSION", 0.85);
    if (in.net_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaReinsuranceVesselRater::rateBrokerageByClass(const EmeaReinsuranceVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_VESSEL.BROKERAGEBYCLASS", 0.85);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaReinsuranceVesselRater::rateDiscountForTerm(const EmeaReinsuranceVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_VESSEL.DISCOUNTFORTERM", 1.10);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
