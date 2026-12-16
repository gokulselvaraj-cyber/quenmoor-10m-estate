// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_broker_vessel_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaBrokerVesselRater::EmeaBrokerVesselRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea broker vessel");
    }
}

double EmeaBrokerVesselRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaBrokerVesselRater::baseRate(const EmeaBrokerVesselInput& in) const {
    const double rate = lookup("EMEA_BROKER_VESSEL.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.exposure_amount)) * rate;
}

std::vector<std::string> EmeaBrokerVesselRater::validate(const EmeaBrokerVesselInput& in) const {
    std::vector<std::string> problems;
    if (in.vessel_no.empty()) problems.emplace_back("vessel no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    return problems;
}

double EmeaBrokerVesselRater::rateLevyForTerm(const EmeaBrokerVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_VESSEL.LEVYFORTERM", 0.95);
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

double EmeaBrokerVesselRater::rateExcess(const EmeaBrokerVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_VESSEL.EXCESS", 0.85);
    if (in.exposure_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerVesselRater::rateSurchargeByAge(const EmeaBrokerVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_VESSEL.SURCHARGEBYAGE", 1.25);
    if (in.exposure_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerVesselRater::rateSurchargeByRoute(const EmeaBrokerVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_VESSEL.SURCHARGEBYROUTE", 1.25);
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

double EmeaBrokerVesselRater::rateSurchargeByClass(const EmeaBrokerVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_VESSEL.SURCHARGEBYCLASS", 1.25);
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

}  // namespace qnm::pricing
