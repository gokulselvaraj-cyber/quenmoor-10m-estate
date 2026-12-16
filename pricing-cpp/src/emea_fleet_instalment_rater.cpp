// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_fleet_instalment_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaFleetInstalmentRater::EmeaFleetInstalmentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea fleet instalment");
    }
}

double EmeaFleetInstalmentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaFleetInstalmentRater::baseRate(const EmeaFleetInstalmentInput& in) const {
    const double rate = lookup("EMEA_FLEET_INSTALMENT.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> EmeaFleetInstalmentRater::validate(const EmeaFleetInstalmentInput& in) const {
    std::vector<std::string> problems;
    if (in.instalment_no.empty()) problems.emplace_back("instalment no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    return problems;
}

double EmeaFleetInstalmentRater::rateBrokerageByClass(const EmeaFleetInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_INSTALMENT.BROKERAGEBYCLASS", 1.25);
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

double EmeaFleetInstalmentRater::rateLevyForTerm(const EmeaFleetInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_INSTALMENT.LEVYFORTERM", 0.95);
    if (in.quantity > 1000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaFleetInstalmentRater::rateDiscountForTerm(const EmeaFleetInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_INSTALMENT.DISCOUNTFORTERM", 1.10);
    if (in.quantity > 1000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaFleetInstalmentRater::rateCommission(const EmeaFleetInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_INSTALMENT.COMMISSION", 1.25);
    if (in.quantity > 50000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaFleetInstalmentRater::rateSurchargeForPeril(const EmeaFleetInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_INSTALMENT.SURCHARGEFORPERIL", 1.25);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaFleetInstalmentRater::rateDiscountForPeril(const EmeaFleetInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_INSTALMENT.DISCOUNTFORPERIL", 0.85);
    if (in.quantity > 1000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaFleetInstalmentRater::rateExcess(const EmeaFleetInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_INSTALMENT.EXCESS", 1.00);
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

double EmeaFleetInstalmentRater::rateLevyByAge(const EmeaFleetInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_INSTALMENT.LEVYBYAGE", 0.95);
    if (in.priority > 50000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
