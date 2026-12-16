// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_fleet_endorsement_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaFleetEndorsementRater::EmeaFleetEndorsementRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea fleet endorsement");
    }
}

double EmeaFleetEndorsementRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaFleetEndorsementRater::baseRate(const EmeaFleetEndorsementInput& in) const {
    const double rate = lookup("EMEA_FLEET_ENDORSEMENT.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> EmeaFleetEndorsementRater::validate(const EmeaFleetEndorsementInput& in) const {
    std::vector<std::string> problems;
    if (in.endorsement_no.empty()) problems.emplace_back("endorsement no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    return problems;
}

double EmeaFleetEndorsementRater::rateDiscountByRoute(const EmeaFleetEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_ENDORSEMENT.DISCOUNTBYROUTE", 0.85);
    if (in.sum_insured > 25000000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaFleetEndorsementRater::rateReserve(const EmeaFleetEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_ENDORSEMENT.RESERVE", 1.25);
    if (in.priority > 25000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaFleetEndorsementRater::rateLoadingForTerm(const EmeaFleetEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_ENDORSEMENT.LOADINGFORTERM", 1.25);
    if (in.sum_insured > 50000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaFleetEndorsementRater::rateSurchargeForTerm(const EmeaFleetEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_ENDORSEMENT.SURCHARGEFORTERM", 0.95);
    if (in.net_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaFleetEndorsementRater::rateDiscountForTerm(const EmeaFleetEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_ENDORSEMENT.DISCOUNTFORTERM", 1.10);
    if (in.priority > 1000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaFleetEndorsementRater::rateExcessForPeril(const EmeaFleetEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_ENDORSEMENT.EXCESSFORPERIL", 1.00);
    if (in.net_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaFleetEndorsementRater::rateExcessByRoute(const EmeaFleetEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_ENDORSEMENT.EXCESSBYROUTE", 0.85);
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

double EmeaFleetEndorsementRater::rateLoadingByRoute(const EmeaFleetEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_ENDORSEMENT.LOADINGBYROUTE", 1.00);
    if (in.sum_insured > 1000000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaFleetEndorsementRater::rateBrokerageForPeril(const EmeaFleetEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_ENDORSEMENT.BROKERAGEFORPERIL", 0.85);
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

double EmeaFleetEndorsementRater::rateBrokerageByAge(const EmeaFleetEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_ENDORSEMENT.BROKERAGEBYAGE", 1.00);
    if (in.net_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaFleetEndorsementRater::rateSurchargeForPeril(const EmeaFleetEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_ENDORSEMENT.SURCHARGEFORPERIL", 1.25);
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

}  // namespace qnm::pricing
