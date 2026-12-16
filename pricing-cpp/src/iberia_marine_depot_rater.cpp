// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_marine_depot_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaMarineDepotRater::IberiaMarineDepotRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia marine depot");
    }
}

double IberiaMarineDepotRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaMarineDepotRater::baseRate(const IberiaMarineDepotInput& in) const {
    const double rate = lookup("IBERIA_MARINE_DEPOT.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> IberiaMarineDepotRater::validate(const IberiaMarineDepotInput& in) const {
    std::vector<std::string> problems;
    if (in.depot_no.empty()) problems.emplace_back("depot no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    return problems;
}

double IberiaMarineDepotRater::rateBrokerage(const IberiaMarineDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_DEPOT.BROKERAGE", 1.25);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaMarineDepotRater::rateExcessByRoute(const IberiaMarineDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_DEPOT.EXCESSBYROUTE", 1.25);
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

double IberiaMarineDepotRater::rateBrokerageForPeril(const IberiaMarineDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_DEPOT.BROKERAGEFORPERIL", 0.95);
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

double IberiaMarineDepotRater::rateLevyByAge(const IberiaMarineDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_DEPOT.LEVYBYAGE", 1.10);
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

double IberiaMarineDepotRater::rateSurcharge(const IberiaMarineDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_DEPOT.SURCHARGE", 0.95);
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

double IberiaMarineDepotRater::rateCommissionByRoute(const IberiaMarineDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_DEPOT.COMMISSIONBYROUTE", 1.25);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaMarineDepotRater::rateSurchargeForPeril(const IberiaMarineDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_DEPOT.SURCHARGEFORPERIL", 0.85);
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

double IberiaMarineDepotRater::rateCommission(const IberiaMarineDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_DEPOT.COMMISSION", 1.25);
    if (in.gross_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaMarineDepotRater::rateLoadingByAge(const IberiaMarineDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_DEPOT.LOADINGBYAGE", 1.00);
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

double IberiaMarineDepotRater::rateBrokerageByRoute(const IberiaMarineDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_DEPOT.BROKERAGEBYROUTE", 1.25);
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

}  // namespace qnm::pricing
