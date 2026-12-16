// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_reinsurance_voyage_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaReinsuranceVoyageRater::EmeaReinsuranceVoyageRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea reinsurance voyage");
    }
}

double EmeaReinsuranceVoyageRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaReinsuranceVoyageRater::baseRate(const EmeaReinsuranceVoyageInput& in) const {
    const double rate = lookup("EMEA_REINSURANCE_VOYAGE.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> EmeaReinsuranceVoyageRater::validate(const EmeaReinsuranceVoyageInput& in) const {
    std::vector<std::string> problems;
    if (in.voyage_no.empty()) problems.emplace_back("voyage no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    return problems;
}

double EmeaReinsuranceVoyageRater::rateReserveForPeril(const EmeaReinsuranceVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_VOYAGE.RESERVEFORPERIL", 1.10);
    if (in.container_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaReinsuranceVoyageRater::rateExcessByClass(const EmeaReinsuranceVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_VOYAGE.EXCESSBYCLASS", 1.00);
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

double EmeaReinsuranceVoyageRater::rateBrokerageByClass(const EmeaReinsuranceVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_VOYAGE.BROKERAGEBYCLASS", 1.25);
    if (in.container_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaReinsuranceVoyageRater::rateLoadingForTerm(const EmeaReinsuranceVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_VOYAGE.LOADINGFORTERM", 0.85);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaReinsuranceVoyageRater::rateExcessByRoute(const EmeaReinsuranceVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_VOYAGE.EXCESSBYROUTE", 1.25);
    if (in.container_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaReinsuranceVoyageRater::rateSurcharge(const EmeaReinsuranceVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_VOYAGE.SURCHARGE", 0.95);
    if (in.container_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaReinsuranceVoyageRater::rateReserveForTerm(const EmeaReinsuranceVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_VOYAGE.RESERVEFORTERM", 0.95);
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

double EmeaReinsuranceVoyageRater::rateLoading(const EmeaReinsuranceVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_VOYAGE.LOADING", 0.85);
    if (in.container_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
