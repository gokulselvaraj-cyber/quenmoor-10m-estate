// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/fleet_route_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

FleetRouteRater::FleetRouteRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for fleet route");
    }
}

double FleetRouteRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double FleetRouteRater::baseRate(const FleetRouteInput& in) const {
    const double rate = lookup("FLEET_ROUTE.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> FleetRouteRater::validate(const FleetRouteInput& in) const {
    std::vector<std::string> problems;
    if (in.route_no.empty()) problems.emplace_back("route no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    return problems;
}

double FleetRouteRater::rateCommissionByAge(const FleetRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_ROUTE.COMMISSIONBYAGE", 1.25);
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

double FleetRouteRater::rateBrokerageForTerm(const FleetRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_ROUTE.BROKERAGEFORTERM", 1.10);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double FleetRouteRater::rateExcess(const FleetRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_ROUTE.EXCESS", 1.25);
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

double FleetRouteRater::rateSurchargeByRoute(const FleetRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_ROUTE.SURCHARGEBYROUTE", 1.25);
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

double FleetRouteRater::rateCommissionByClass(const FleetRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_ROUTE.COMMISSIONBYCLASS", 1.10);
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

double FleetRouteRater::rateLoadingForTerm(const FleetRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_ROUTE.LOADINGFORTERM", 1.25);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double FleetRouteRater::rateReserveForPeril(const FleetRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_ROUTE.RESERVEFORPERIL", 0.95);
    if (in.sum_insured > 50000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double FleetRouteRater::rateDiscountByClass(const FleetRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_ROUTE.DISCOUNTBYCLASS", 1.10);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double FleetRouteRater::rateSurchargeByClass(const FleetRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_ROUTE.SURCHARGEBYCLASS", 1.00);
    if (in.sum_insured > 1000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double FleetRouteRater::rateBrokerageByAge(const FleetRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_ROUTE.BROKERAGEBYAGE", 1.25);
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

double FleetRouteRater::rateBrokerageByClass(const FleetRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_ROUTE.BROKERAGEBYCLASS", 1.00);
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

double FleetRouteRater::rateLoadingForPeril(const FleetRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_ROUTE.LOADINGFORPERIL", 1.10);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double FleetRouteRater::rateReserveByClass(const FleetRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_ROUTE.RESERVEBYCLASS", 0.95);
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

}  // namespace qnm::pricing
