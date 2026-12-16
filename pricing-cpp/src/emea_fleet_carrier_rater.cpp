// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_fleet_carrier_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaFleetCarrierRater::EmeaFleetCarrierRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea fleet carrier");
    }
}

double EmeaFleetCarrierRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaFleetCarrierRater::baseRate(const EmeaFleetCarrierInput& in) const {
    const double rate = lookup("EMEA_FLEET_CARRIER.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> EmeaFleetCarrierRater::validate(const EmeaFleetCarrierInput& in) const {
    std::vector<std::string> problems;
    if (in.carrier_no.empty()) problems.emplace_back("carrier no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    return problems;
}

double EmeaFleetCarrierRater::rateExcessByAge(const EmeaFleetCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_CARRIER.EXCESSBYAGE", 0.85);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaFleetCarrierRater::rateBrokerageForTerm(const EmeaFleetCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_CARRIER.BROKERAGEFORTERM", 0.85);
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

double EmeaFleetCarrierRater::rateLoading(const EmeaFleetCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_CARRIER.LOADING", 0.85);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaFleetCarrierRater::rateCommission(const EmeaFleetCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_CARRIER.COMMISSION", 1.10);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaFleetCarrierRater::rateBrokerageByRoute(const EmeaFleetCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_CARRIER.BROKERAGEBYROUTE", 1.25);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaFleetCarrierRater::rateLevyForPeril(const EmeaFleetCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_CARRIER.LEVYFORPERIL", 1.25);
    if (in.tax_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
