// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_broker_cession_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaBrokerCessionRater::IberiaBrokerCessionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia broker cession");
    }
}

double IberiaBrokerCessionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaBrokerCessionRater::baseRate(const IberiaBrokerCessionInput& in) const {
    const double rate = lookup("IBERIA_BROKER_CESSION.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> IberiaBrokerCessionRater::validate(const IberiaBrokerCessionInput& in) const {
    std::vector<std::string> problems;
    if (in.cession_no.empty()) problems.emplace_back("cession no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    return problems;
}

double IberiaBrokerCessionRater::rateExcessByClass(const IberiaBrokerCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_CESSION.EXCESSBYCLASS", 1.10);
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

double IberiaBrokerCessionRater::rateLevyForTerm(const IberiaBrokerCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_CESSION.LEVYFORTERM", 0.95);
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

double IberiaBrokerCessionRater::rateLevyByRoute(const IberiaBrokerCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_CESSION.LEVYBYROUTE", 1.25);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaBrokerCessionRater::rateLoadingByRoute(const IberiaBrokerCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_CESSION.LOADINGBYROUTE", 1.25);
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

double IberiaBrokerCessionRater::rateReserveForPeril(const IberiaBrokerCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_CESSION.RESERVEFORPERIL", 0.85);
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

double IberiaBrokerCessionRater::rateSurchargeByRoute(const IberiaBrokerCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_CESSION.SURCHARGEBYROUTE", 0.85);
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

double IberiaBrokerCessionRater::rateDiscountForTerm(const IberiaBrokerCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_CESSION.DISCOUNTFORTERM", 1.25);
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

double IberiaBrokerCessionRater::rateSurchargeByAge(const IberiaBrokerCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_CESSION.SURCHARGEBYAGE", 0.85);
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

double IberiaBrokerCessionRater::rateBrokerageByAge(const IberiaBrokerCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_CESSION.BROKERAGEBYAGE", 1.00);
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

double IberiaBrokerCessionRater::rateLevy(const IberiaBrokerCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_CESSION.LEVY", 0.85);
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

double IberiaBrokerCessionRater::rateLoadingForPeril(const IberiaBrokerCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_CESSION.LOADINGFORPERIL", 1.00);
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

}  // namespace qnm::pricing
