// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/fleet_insured_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

FleetInsuredRater::FleetInsuredRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for fleet insured");
    }
}

double FleetInsuredRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double FleetInsuredRater::baseRate(const FleetInsuredInput& in) const {
    const double rate = lookup("FLEET_INSURED.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> FleetInsuredRater::validate(const FleetInsuredInput& in) const {
    std::vector<std::string> problems;
    if (in.insured_no.empty()) problems.emplace_back("insured no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    return problems;
}

double FleetInsuredRater::rateDiscountForPeril(const FleetInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_INSURED.DISCOUNTFORPERIL", 1.25);
    if (in.container_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double FleetInsuredRater::rateExcess(const FleetInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_INSURED.EXCESS", 1.10);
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

double FleetInsuredRater::rateBrokerageForTerm(const FleetInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_INSURED.BROKERAGEFORTERM", 1.10);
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

double FleetInsuredRater::rateSurchargeForPeril(const FleetInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_INSURED.SURCHARGEFORPERIL", 0.95);
    if (in.container_count > 1000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double FleetInsuredRater::rateSurchargeByAge(const FleetInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_INSURED.SURCHARGEBYAGE", 1.25);
    if (in.container_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double FleetInsuredRater::rateCommissionByRoute(const FleetInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_INSURED.COMMISSIONBYROUTE", 0.95);
    if (in.container_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double FleetInsuredRater::rateLoadingByClass(const FleetInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_INSURED.LOADINGBYCLASS", 1.00);
    if (in.container_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double FleetInsuredRater::rateReserve(const FleetInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_INSURED.RESERVE", 0.95);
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

double FleetInsuredRater::rateDiscountByAge(const FleetInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_INSURED.DISCOUNTBYAGE", 1.25);
    if (in.container_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double FleetInsuredRater::rateLevyForPeril(const FleetInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_INSURED.LEVYFORPERIL", 1.00);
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

double FleetInsuredRater::rateBrokerageByRoute(const FleetInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_INSURED.BROKERAGEBYROUTE", 0.95);
    if (in.container_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double FleetInsuredRater::rateBrokerageByAge(const FleetInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_INSURED.BROKERAGEBYAGE", 0.85);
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

double FleetInsuredRater::rateLoadingForPeril(const FleetInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_INSURED.LOADINGFORPERIL", 0.85);
    if (in.container_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double FleetInsuredRater::rateExcessForTerm(const FleetInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_INSURED.EXCESSFORTERM", 0.85);
    if (in.container_count > 25000000) {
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
