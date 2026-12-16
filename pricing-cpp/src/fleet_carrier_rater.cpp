// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/fleet_carrier_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

FleetCarrierRater::FleetCarrierRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for fleet carrier");
    }
}

double FleetCarrierRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double FleetCarrierRater::baseRate(const FleetCarrierInput& in) const {
    const double rate = lookup("FLEET_CARRIER.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> FleetCarrierRater::validate(const FleetCarrierInput& in) const {
    std::vector<std::string> problems;
    if (in.carrier_no.empty()) problems.emplace_back("carrier no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    return problems;
}

double FleetCarrierRater::rateDiscountForTerm(const FleetCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_CARRIER.DISCOUNTFORTERM", 0.95);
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

double FleetCarrierRater::rateLevyByAge(const FleetCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_CARRIER.LEVYBYAGE", 0.95);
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

double FleetCarrierRater::rateCommissionByClass(const FleetCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_CARRIER.COMMISSIONBYCLASS", 1.25);
    if (in.quantity > 25000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double FleetCarrierRater::rateSurchargeByClass(const FleetCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_CARRIER.SURCHARGEBYCLASS", 1.10);
    if (in.rate_pct > 50000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double FleetCarrierRater::rateReserveForPeril(const FleetCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_CARRIER.RESERVEFORPERIL", 0.95);
    if (in.sum_insured > 1000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double FleetCarrierRater::rateLoadingByClass(const FleetCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_CARRIER.LOADINGBYCLASS", 0.95);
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

double FleetCarrierRater::rateLevyForTerm(const FleetCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_CARRIER.LEVYFORTERM", 1.10);
    if (in.rate_pct > 50000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double FleetCarrierRater::rateLevyByClass(const FleetCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_CARRIER.LEVYBYCLASS", 1.10);
    if (in.quantity > 1000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double FleetCarrierRater::rateReserveByRoute(const FleetCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_CARRIER.RESERVEBYROUTE", 1.25);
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

double FleetCarrierRater::rateBrokerageForPeril(const FleetCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_CARRIER.BROKERAGEFORPERIL", 1.00);
    if (in.sum_insured > 25000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
