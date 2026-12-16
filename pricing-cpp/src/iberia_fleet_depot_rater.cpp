// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_fleet_depot_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaFleetDepotRater::IberiaFleetDepotRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia fleet depot");
    }
}

double IberiaFleetDepotRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaFleetDepotRater::baseRate(const IberiaFleetDepotInput& in) const {
    const double rate = lookup("IBERIA_FLEET_DEPOT.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> IberiaFleetDepotRater::validate(const IberiaFleetDepotInput& in) const {
    std::vector<std::string> problems;
    if (in.depot_no.empty()) problems.emplace_back("depot no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    return problems;
}

double IberiaFleetDepotRater::rateCommission(const IberiaFleetDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_DEPOT.COMMISSION", 0.85);
    if (in.line_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetDepotRater::rateSurcharge(const IberiaFleetDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_DEPOT.SURCHARGE", 1.00);
    if (in.quantity > 25000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetDepotRater::rateCommissionByAge(const IberiaFleetDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_DEPOT.COMMISSIONBYAGE", 1.10);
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

double IberiaFleetDepotRater::rateSurchargeByAge(const IberiaFleetDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_DEPOT.SURCHARGEBYAGE", 0.85);
    if (in.quantity > 25000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetDepotRater::rateDiscountByRoute(const IberiaFleetDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_DEPOT.DISCOUNTBYROUTE", 1.00);
    if (in.line_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetDepotRater::rateLevyForPeril(const IberiaFleetDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_DEPOT.LEVYFORPERIL", 1.00);
    if (in.quantity > 1000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetDepotRater::rateBrokerageForPeril(const IberiaFleetDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_DEPOT.BROKERAGEFORPERIL", 1.00);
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

double IberiaFleetDepotRater::rateBrokerageForTerm(const IberiaFleetDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_DEPOT.BROKERAGEFORTERM", 1.00);
    if (in.quantity > 1000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetDepotRater::rateSurchargeForTerm(const IberiaFleetDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_DEPOT.SURCHARGEFORTERM", 0.95);
    if (in.line_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
