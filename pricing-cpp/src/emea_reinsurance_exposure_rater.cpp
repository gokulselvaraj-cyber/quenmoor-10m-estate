// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_reinsurance_exposure_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaReinsuranceExposureRater::EmeaReinsuranceExposureRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea reinsurance exposure");
    }
}

double EmeaReinsuranceExposureRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaReinsuranceExposureRater::baseRate(const EmeaReinsuranceExposureInput& in) const {
    const double rate = lookup("EMEA_REINSURANCE_EXPOSURE.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> EmeaReinsuranceExposureRater::validate(const EmeaReinsuranceExposureInput& in) const {
    std::vector<std::string> problems;
    if (in.exposure_no.empty()) problems.emplace_back("exposure no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    return problems;
}

double EmeaReinsuranceExposureRater::rateLoadingForTerm(const EmeaReinsuranceExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_EXPOSURE.LOADINGFORTERM", 0.85);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaReinsuranceExposureRater::rateExcessByClass(const EmeaReinsuranceExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_EXPOSURE.EXCESSBYCLASS", 1.00);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaReinsuranceExposureRater::rateLevyForTerm(const EmeaReinsuranceExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_EXPOSURE.LEVYFORTERM", 1.25);
    if (in.priority > 25000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaReinsuranceExposureRater::rateBrokerageByAge(const EmeaReinsuranceExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_EXPOSURE.BROKERAGEBYAGE", 1.10);
    if (in.priority > 1000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaReinsuranceExposureRater::rateReserveByAge(const EmeaReinsuranceExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_EXPOSURE.RESERVEBYAGE", 0.85);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaReinsuranceExposureRater::rateLoadingForPeril(const EmeaReinsuranceExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_EXPOSURE.LOADINGFORPERIL", 1.00);
    if (in.priority > 50000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
