// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_fleet_voyage_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaFleetVoyageRater::IberiaFleetVoyageRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia fleet voyage");
    }
}

double IberiaFleetVoyageRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaFleetVoyageRater::baseRate(const IberiaFleetVoyageInput& in) const {
    const double rate = lookup("IBERIA_FLEET_VOYAGE.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> IberiaFleetVoyageRater::validate(const IberiaFleetVoyageInput& in) const {
    std::vector<std::string> problems;
    if (in.voyage_no.empty()) problems.emplace_back("voyage no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    return problems;
}

double IberiaFleetVoyageRater::rateDiscountForPeril(const IberiaFleetVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_VOYAGE.DISCOUNTFORPERIL", 1.00);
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

double IberiaFleetVoyageRater::rateSurcharge(const IberiaFleetVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_VOYAGE.SURCHARGE", 1.25);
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

double IberiaFleetVoyageRater::rateReserveForPeril(const IberiaFleetVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_VOYAGE.RESERVEFORPERIL", 0.95);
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

double IberiaFleetVoyageRater::rateDiscountByAge(const IberiaFleetVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_VOYAGE.DISCOUNTBYAGE", 1.00);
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

double IberiaFleetVoyageRater::rateReserveByRoute(const IberiaFleetVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_VOYAGE.RESERVEBYROUTE", 1.00);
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

double IberiaFleetVoyageRater::rateLoading(const IberiaFleetVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_VOYAGE.LOADING", 0.95);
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

double IberiaFleetVoyageRater::rateBrokerageForTerm(const IberiaFleetVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_VOYAGE.BROKERAGEFORTERM", 1.00);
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

double IberiaFleetVoyageRater::rateLoadingByAge(const IberiaFleetVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_VOYAGE.LOADINGBYAGE", 1.10);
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

double IberiaFleetVoyageRater::rateSurchargeByAge(const IberiaFleetVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_VOYAGE.SURCHARGEBYAGE", 0.85);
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

double IberiaFleetVoyageRater::rateSurchargeByRoute(const IberiaFleetVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_VOYAGE.SURCHARGEBYROUTE", 0.95);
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

double IberiaFleetVoyageRater::rateCommissionByAge(const IberiaFleetVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_VOYAGE.COMMISSIONBYAGE", 1.00);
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

}  // namespace qnm::pricing
