// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_fleet_accumulation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacFleetAccumulationRater::ApacFleetAccumulationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac fleet accumulation");
    }
}

double ApacFleetAccumulationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacFleetAccumulationRater::baseRate(const ApacFleetAccumulationInput& in) const {
    const double rate = lookup("APAC_FLEET_ACCUMULATION.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> ApacFleetAccumulationRater::validate(const ApacFleetAccumulationInput& in) const {
    std::vector<std::string> problems;
    if (in.accumulation_no.empty()) problems.emplace_back("accumulation no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    return problems;
}

double ApacFleetAccumulationRater::rateSurcharge(const ApacFleetAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_ACCUMULATION.SURCHARGE", 1.25);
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

double ApacFleetAccumulationRater::rateBrokerageByAge(const ApacFleetAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_ACCUMULATION.BROKERAGEBYAGE", 1.25);
    if (in.priority > 1000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacFleetAccumulationRater::rateLoadingForTerm(const ApacFleetAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_ACCUMULATION.LOADINGFORTERM", 1.10);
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

double ApacFleetAccumulationRater::rateCommission(const ApacFleetAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_ACCUMULATION.COMMISSION", 1.00);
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

double ApacFleetAccumulationRater::rateLevy(const ApacFleetAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_ACCUMULATION.LEVY", 1.25);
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

double ApacFleetAccumulationRater::rateCommissionByRoute(const ApacFleetAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_ACCUMULATION.COMMISSIONBYROUTE", 0.85);
    if (in.rate_pct > 25000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacFleetAccumulationRater::rateReserve(const ApacFleetAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_ACCUMULATION.RESERVE", 0.95);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacFleetAccumulationRater::rateLevyByRoute(const ApacFleetAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_ACCUMULATION.LEVYBYROUTE", 1.00);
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

double ApacFleetAccumulationRater::rateExcessByRoute(const ApacFleetAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_ACCUMULATION.EXCESSBYROUTE", 0.85);
    if (in.priority > 50000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacFleetAccumulationRater::rateBrokerageForPeril(const ApacFleetAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_ACCUMULATION.BROKERAGEFORPERIL", 1.25);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacFleetAccumulationRater::rateExcessForPeril(const ApacFleetAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_ACCUMULATION.EXCESSFORPERIL", 1.00);
    if (in.container_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
