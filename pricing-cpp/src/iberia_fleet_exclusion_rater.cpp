// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_fleet_exclusion_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaFleetExclusionRater::IberiaFleetExclusionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia fleet exclusion");
    }
}

double IberiaFleetExclusionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaFleetExclusionRater::baseRate(const IberiaFleetExclusionInput& in) const {
    const double rate = lookup("IBERIA_FLEET_EXCLUSION.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> IberiaFleetExclusionRater::validate(const IberiaFleetExclusionInput& in) const {
    std::vector<std::string> problems;
    if (in.exclusion_no.empty()) problems.emplace_back("exclusion no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    return problems;
}

double IberiaFleetExclusionRater::rateDiscountByAge(const IberiaFleetExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_EXCLUSION.DISCOUNTBYAGE", 1.25);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetExclusionRater::rateLevy(const IberiaFleetExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_EXCLUSION.LEVY", 1.00);
    if (in.line_count > 1000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetExclusionRater::rateLoadingForTerm(const IberiaFleetExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_EXCLUSION.LOADINGFORTERM", 1.10);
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

double IberiaFleetExclusionRater::rateExcessByClass(const IberiaFleetExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_EXCLUSION.EXCESSBYCLASS", 1.00);
    if (in.line_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetExclusionRater::rateCommission(const IberiaFleetExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_EXCLUSION.COMMISSION", 1.25);
    if (in.line_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetExclusionRater::rateBrokerageByRoute(const IberiaFleetExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_EXCLUSION.BROKERAGEBYROUTE", 0.85);
    if (in.line_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetExclusionRater::rateReserveByAge(const IberiaFleetExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_EXCLUSION.RESERVEBYAGE", 1.10);
    if (in.line_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetExclusionRater::rateBrokerageForPeril(const IberiaFleetExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_EXCLUSION.BROKERAGEFORPERIL", 1.00);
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

double IberiaFleetExclusionRater::rateCommissionByRoute(const IberiaFleetExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_EXCLUSION.COMMISSIONBYROUTE", 1.10);
    if (in.reserve_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetExclusionRater::rateLoadingByAge(const IberiaFleetExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_EXCLUSION.LOADINGBYAGE", 1.10);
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

double IberiaFleetExclusionRater::rateCommissionForPeril(const IberiaFleetExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_EXCLUSION.COMMISSIONFORPERIL", 0.95);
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

}  // namespace qnm::pricing
