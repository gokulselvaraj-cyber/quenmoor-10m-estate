// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_fleet_slip_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaFleetSlipRater::IberiaFleetSlipRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia fleet slip");
    }
}

double IberiaFleetSlipRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaFleetSlipRater::baseRate(const IberiaFleetSlipInput& in) const {
    const double rate = lookup("IBERIA_FLEET_SLIP.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> IberiaFleetSlipRater::validate(const IberiaFleetSlipInput& in) const {
    std::vector<std::string> problems;
    if (in.slip_no.empty()) problems.emplace_back("slip no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    return problems;
}

double IberiaFleetSlipRater::rateBrokerage(const IberiaFleetSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_SLIP.BROKERAGE", 0.85);
    if (in.priority > 50000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetSlipRater::rateDiscountByClass(const IberiaFleetSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_SLIP.DISCOUNTBYCLASS", 0.95);
    if (in.priority > 25000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetSlipRater::rateDiscountByAge(const IberiaFleetSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_SLIP.DISCOUNTBYAGE", 0.95);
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

double IberiaFleetSlipRater::rateSurchargeByClass(const IberiaFleetSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_SLIP.SURCHARGEBYCLASS", 0.95);
    if (in.line_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetSlipRater::rateSurchargeForTerm(const IberiaFleetSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_SLIP.SURCHARGEFORTERM", 0.95);
    if (in.gross_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetSlipRater::rateSurchargeByRoute(const IberiaFleetSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_SLIP.SURCHARGEBYROUTE", 1.25);
    if (in.priority > 50000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetSlipRater::rateExcess(const IberiaFleetSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_SLIP.EXCESS", 0.95);
    if (in.priority > 25000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetSlipRater::rateLevy(const IberiaFleetSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_SLIP.LEVY", 0.85);
    if (in.priority > 50000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetSlipRater::rateCommissionByClass(const IberiaFleetSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_SLIP.COMMISSIONBYCLASS", 0.95);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetSlipRater::rateLevyByRoute(const IberiaFleetSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_SLIP.LEVYBYROUTE", 0.85);
    if (in.priority > 50000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetSlipRater::rateBrokerageByClass(const IberiaFleetSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_SLIP.BROKERAGEBYCLASS", 0.85);
    if (in.net_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetSlipRater::rateBrokerageForPeril(const IberiaFleetSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_SLIP.BROKERAGEFORPERIL", 0.95);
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

double IberiaFleetSlipRater::rateExcessByClass(const IberiaFleetSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_SLIP.EXCESSBYCLASS", 0.85);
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

}  // namespace qnm::pricing
