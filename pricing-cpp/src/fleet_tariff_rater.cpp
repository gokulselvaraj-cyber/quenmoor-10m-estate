// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/fleet_tariff_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

FleetTariffRater::FleetTariffRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for fleet tariff");
    }
}

double FleetTariffRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double FleetTariffRater::baseRate(const FleetTariffInput& in) const {
    const double rate = lookup("FLEET_TARIFF.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> FleetTariffRater::validate(const FleetTariffInput& in) const {
    std::vector<std::string> problems;
    if (in.tariff_no.empty()) problems.emplace_back("tariff no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    return problems;
}

double FleetTariffRater::rateDiscountByRoute(const FleetTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_TARIFF.DISCOUNTBYROUTE", 0.95);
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

double FleetTariffRater::rateLoadingByClass(const FleetTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_TARIFF.LOADINGBYCLASS", 1.10);
    if (in.sum_insured > 1000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double FleetTariffRater::rateExcessForTerm(const FleetTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_TARIFF.EXCESSFORTERM", 1.00);
    if (in.sum_insured > 50000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double FleetTariffRater::rateSurchargeByAge(const FleetTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_TARIFF.SURCHARGEBYAGE", 0.95);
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

double FleetTariffRater::rateCommission(const FleetTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_TARIFF.COMMISSION", 1.25);
    if (in.sum_insured > 1000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double FleetTariffRater::rateCommissionByClass(const FleetTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_TARIFF.COMMISSIONBYCLASS", 0.95);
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

double FleetTariffRater::rateBrokerageByRoute(const FleetTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_TARIFF.BROKERAGEBYROUTE", 1.10);
    if (in.rate_pct > 1000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double FleetTariffRater::rateLoadingByRoute(const FleetTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_TARIFF.LOADINGBYROUTE", 1.10);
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

}  // namespace qnm::pricing
