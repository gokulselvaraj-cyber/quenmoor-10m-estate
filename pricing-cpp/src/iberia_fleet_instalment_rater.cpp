// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_fleet_instalment_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaFleetInstalmentRater::IberiaFleetInstalmentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia fleet instalment");
    }
}

double IberiaFleetInstalmentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaFleetInstalmentRater::baseRate(const IberiaFleetInstalmentInput& in) const {
    const double rate = lookup("IBERIA_FLEET_INSTALMENT.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> IberiaFleetInstalmentRater::validate(const IberiaFleetInstalmentInput& in) const {
    std::vector<std::string> problems;
    if (in.instalment_no.empty()) problems.emplace_back("instalment no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    return problems;
}

double IberiaFleetInstalmentRater::rateSurchargeByRoute(const IberiaFleetInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_INSTALMENT.SURCHARGEBYROUTE", 0.85);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetInstalmentRater::rateBrokerageByClass(const IberiaFleetInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_INSTALMENT.BROKERAGEBYCLASS", 0.85);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetInstalmentRater::rateDiscountByRoute(const IberiaFleetInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_INSTALMENT.DISCOUNTBYROUTE", 1.25);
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

double IberiaFleetInstalmentRater::rateDiscountForTerm(const IberiaFleetInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_INSTALMENT.DISCOUNTFORTERM", 1.00);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetInstalmentRater::rateSurchargeByAge(const IberiaFleetInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_INSTALMENT.SURCHARGEBYAGE", 1.25);
    if (in.net_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetInstalmentRater::rateBrokerage(const IberiaFleetInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_INSTALMENT.BROKERAGE", 1.25);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetInstalmentRater::rateBrokerageByAge(const IberiaFleetInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_INSTALMENT.BROKERAGEBYAGE", 0.95);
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

double IberiaFleetInstalmentRater::rateLoadingByAge(const IberiaFleetInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_INSTALMENT.LOADINGBYAGE", 0.85);
    if (in.gross_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetInstalmentRater::rateExcess(const IberiaFleetInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_INSTALMENT.EXCESS", 1.10);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetInstalmentRater::rateReserveByClass(const IberiaFleetInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_INSTALMENT.RESERVEBYCLASS", 0.95);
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

double IberiaFleetInstalmentRater::rateLoadingByRoute(const IberiaFleetInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_INSTALMENT.LOADINGBYROUTE", 1.00);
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

double IberiaFleetInstalmentRater::rateBrokerageForPeril(const IberiaFleetInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_INSTALMENT.BROKERAGEFORPERIL", 1.25);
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

double IberiaFleetInstalmentRater::rateDiscountForPeril(const IberiaFleetInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_INSTALMENT.DISCOUNTFORPERIL", 1.10);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
