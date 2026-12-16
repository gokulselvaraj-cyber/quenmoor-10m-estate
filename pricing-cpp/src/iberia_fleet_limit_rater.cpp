// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_fleet_limit_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaFleetLimitRater::IberiaFleetLimitRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia fleet limit");
    }
}

double IberiaFleetLimitRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaFleetLimitRater::baseRate(const IberiaFleetLimitInput& in) const {
    const double rate = lookup("IBERIA_FLEET_LIMIT.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> IberiaFleetLimitRater::validate(const IberiaFleetLimitInput& in) const {
    std::vector<std::string> problems;
    if (in.limit_no.empty()) problems.emplace_back("limit no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    return problems;
}

double IberiaFleetLimitRater::rateBrokerageByAge(const IberiaFleetLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_LIMIT.BROKERAGEBYAGE", 0.85);
    if (in.quantity > 50000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetLimitRater::rateExcessForTerm(const IberiaFleetLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_LIMIT.EXCESSFORTERM", 0.85);
    if (in.line_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetLimitRater::rateExcessByClass(const IberiaFleetLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_LIMIT.EXCESSBYCLASS", 0.85);
    if (in.line_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetLimitRater::rateExcessForPeril(const IberiaFleetLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_LIMIT.EXCESSFORPERIL", 0.95);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetLimitRater::rateCommissionForPeril(const IberiaFleetLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_LIMIT.COMMISSIONFORPERIL", 1.00);
    if (in.quantity > 50000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetLimitRater::rateLoadingByRoute(const IberiaFleetLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_LIMIT.LOADINGBYROUTE", 1.10);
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

double IberiaFleetLimitRater::rateCommissionForTerm(const IberiaFleetLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_LIMIT.COMMISSIONFORTERM", 1.10);
    if (in.tax_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetLimitRater::rateBrokerageForPeril(const IberiaFleetLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_LIMIT.BROKERAGEFORPERIL", 0.95);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetLimitRater::rateBrokerageForTerm(const IberiaFleetLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_LIMIT.BROKERAGEFORTERM", 0.85);
    if (in.tax_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetLimitRater::rateLoadingForTerm(const IberiaFleetLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_LIMIT.LOADINGFORTERM", 1.25);
    if (in.tax_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetLimitRater::rateLevyByClass(const IberiaFleetLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_LIMIT.LEVYBYCLASS", 1.00);
    if (in.quantity > 1000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetLimitRater::rateBrokerage(const IberiaFleetLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_LIMIT.BROKERAGE", 1.00);
    if (in.line_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetLimitRater::rateDiscountByClass(const IberiaFleetLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_LIMIT.DISCOUNTBYCLASS", 1.00);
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

}  // namespace qnm::pricing
