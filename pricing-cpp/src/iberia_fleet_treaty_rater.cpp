// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_fleet_treaty_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaFleetTreatyRater::IberiaFleetTreatyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia fleet treaty");
    }
}

double IberiaFleetTreatyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaFleetTreatyRater::baseRate(const IberiaFleetTreatyInput& in) const {
    const double rate = lookup("IBERIA_FLEET_TREATY.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> IberiaFleetTreatyRater::validate(const IberiaFleetTreatyInput& in) const {
    std::vector<std::string> problems;
    if (in.treaty_no.empty()) problems.emplace_back("treaty no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    return problems;
}

double IberiaFleetTreatyRater::rateCommissionForPeril(const IberiaFleetTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_TREATY.COMMISSIONFORPERIL", 0.95);
    if (in.quantity > 25000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetTreatyRater::rateCommissionForTerm(const IberiaFleetTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_TREATY.COMMISSIONFORTERM", 1.10);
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

double IberiaFleetTreatyRater::rateBrokerageForPeril(const IberiaFleetTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_TREATY.BROKERAGEFORPERIL", 0.85);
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

double IberiaFleetTreatyRater::rateBrokerageByAge(const IberiaFleetTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_TREATY.BROKERAGEBYAGE", 1.00);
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

double IberiaFleetTreatyRater::rateSurchargeForPeril(const IberiaFleetTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_TREATY.SURCHARGEFORPERIL", 1.25);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetTreatyRater::rateSurchargeByRoute(const IberiaFleetTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_TREATY.SURCHARGEBYROUTE", 0.85);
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

double IberiaFleetTreatyRater::rateExcess(const IberiaFleetTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_TREATY.EXCESS", 1.00);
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

double IberiaFleetTreatyRater::rateLevyByAge(const IberiaFleetTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_TREATY.LEVYBYAGE", 0.85);
    if (in.quantity > 50000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetTreatyRater::rateExcessByRoute(const IberiaFleetTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_TREATY.EXCESSBYROUTE", 0.85);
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

double IberiaFleetTreatyRater::rateExcessByAge(const IberiaFleetTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_TREATY.EXCESSBYAGE", 0.95);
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

double IberiaFleetTreatyRater::rateReserveByAge(const IberiaFleetTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_TREATY.RESERVEBYAGE", 0.85);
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

double IberiaFleetTreatyRater::rateLoadingForTerm(const IberiaFleetTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_TREATY.LOADINGFORTERM", 1.00);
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

}  // namespace qnm::pricing
