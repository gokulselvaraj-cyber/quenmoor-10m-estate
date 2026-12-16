// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_broker_route_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaBrokerRouteRater::IberiaBrokerRouteRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia broker route");
    }
}

double IberiaBrokerRouteRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaBrokerRouteRater::baseRate(const IberiaBrokerRouteInput& in) const {
    const double rate = lookup("IBERIA_BROKER_ROUTE.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> IberiaBrokerRouteRater::validate(const IberiaBrokerRouteInput& in) const {
    std::vector<std::string> problems;
    if (in.route_no.empty()) problems.emplace_back("route no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    return problems;
}

double IberiaBrokerRouteRater::rateLoadingForPeril(const IberiaBrokerRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_ROUTE.LOADINGFORPERIL", 1.25);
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

double IberiaBrokerRouteRater::rateExcessByAge(const IberiaBrokerRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_ROUTE.EXCESSBYAGE", 1.00);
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

double IberiaBrokerRouteRater::rateBrokerageForTerm(const IberiaBrokerRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_ROUTE.BROKERAGEFORTERM", 1.00);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaBrokerRouteRater::rateCommissionByRoute(const IberiaBrokerRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_ROUTE.COMMISSIONBYROUTE", 1.00);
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

double IberiaBrokerRouteRater::rateSurchargeForTerm(const IberiaBrokerRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_ROUTE.SURCHARGEFORTERM", 1.25);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaBrokerRouteRater::rateBrokerageByRoute(const IberiaBrokerRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_ROUTE.BROKERAGEBYROUTE", 0.95);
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

double IberiaBrokerRouteRater::rateDiscountByRoute(const IberiaBrokerRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_ROUTE.DISCOUNTBYROUTE", 0.85);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaBrokerRouteRater::rateReserveForTerm(const IberiaBrokerRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_ROUTE.RESERVEFORTERM", 0.95);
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

double IberiaBrokerRouteRater::rateReserveByAge(const IberiaBrokerRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_ROUTE.RESERVEBYAGE", 0.85);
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
