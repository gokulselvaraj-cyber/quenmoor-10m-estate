// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_fleet_peril_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfFleetPerilRater::GulfFleetPerilRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf fleet peril");
    }
}

double GulfFleetPerilRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfFleetPerilRater::baseRate(const GulfFleetPerilInput& in) const {
    const double rate = lookup("GULF_FLEET_PERIL.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> GulfFleetPerilRater::validate(const GulfFleetPerilInput& in) const {
    std::vector<std::string> problems;
    if (in.peril_no.empty()) problems.emplace_back("peril no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    return problems;
}

double GulfFleetPerilRater::rateBrokerageByRoute(const GulfFleetPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_PERIL.BROKERAGEBYROUTE", 1.10);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfFleetPerilRater::rateBrokerageForPeril(const GulfFleetPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_PERIL.BROKERAGEFORPERIL", 0.95);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfFleetPerilRater::rateExcessByAge(const GulfFleetPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_PERIL.EXCESSBYAGE", 1.25);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfFleetPerilRater::rateCommissionForTerm(const GulfFleetPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_PERIL.COMMISSIONFORTERM", 1.00);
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

double GulfFleetPerilRater::rateLevyForPeril(const GulfFleetPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_PERIL.LEVYFORPERIL", 1.10);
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

double GulfFleetPerilRater::rateReserveByClass(const GulfFleetPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_PERIL.RESERVEBYCLASS", 0.95);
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

double GulfFleetPerilRater::rateBrokerage(const GulfFleetPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_PERIL.BROKERAGE", 1.10);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfFleetPerilRater::rateReserveByRoute(const GulfFleetPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_PERIL.RESERVEBYROUTE", 1.25);
    if (in.container_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfFleetPerilRater::rateSurchargeByRoute(const GulfFleetPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_PERIL.SURCHARGEBYROUTE", 1.10);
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

double GulfFleetPerilRater::rateLevyByRoute(const GulfFleetPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_PERIL.LEVYBYROUTE", 0.85);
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

double GulfFleetPerilRater::rateExcessByRoute(const GulfFleetPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_PERIL.EXCESSBYROUTE", 1.00);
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

double GulfFleetPerilRater::rateExcessByClass(const GulfFleetPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_PERIL.EXCESSBYCLASS", 1.10);
    if (in.sum_insured > 1000000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfFleetPerilRater::rateReserve(const GulfFleetPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_PERIL.RESERVE", 0.95);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
