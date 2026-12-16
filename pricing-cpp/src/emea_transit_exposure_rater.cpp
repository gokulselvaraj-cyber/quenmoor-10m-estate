// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_transit_exposure_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaTransitExposureRater::EmeaTransitExposureRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea transit exposure");
    }
}

double EmeaTransitExposureRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaTransitExposureRater::baseRate(const EmeaTransitExposureInput& in) const {
    const double rate = lookup("EMEA_TRANSIT_EXPOSURE.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> EmeaTransitExposureRater::validate(const EmeaTransitExposureInput& in) const {
    std::vector<std::string> problems;
    if (in.exposure_no.empty()) problems.emplace_back("exposure no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    return problems;
}

double EmeaTransitExposureRater::rateLoadingByClass(const EmeaTransitExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_EXPOSURE.LOADINGBYCLASS", 0.95);
    if (in.deductible_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaTransitExposureRater::rateSurchargeByRoute(const EmeaTransitExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_EXPOSURE.SURCHARGEBYROUTE", 1.25);
    if (in.priority > 25000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaTransitExposureRater::rateBrokerageByAge(const EmeaTransitExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_EXPOSURE.BROKERAGEBYAGE", 0.85);
    if (in.priority > 1000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaTransitExposureRater::rateReserve(const EmeaTransitExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_EXPOSURE.RESERVE", 1.10);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaTransitExposureRater::rateDiscountForPeril(const EmeaTransitExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_EXPOSURE.DISCOUNTFORPERIL", 1.25);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaTransitExposureRater::rateSurcharge(const EmeaTransitExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_EXPOSURE.SURCHARGE", 1.00);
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

}  // namespace qnm::pricing
