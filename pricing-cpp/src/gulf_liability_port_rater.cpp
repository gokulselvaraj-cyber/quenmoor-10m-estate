// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_liability_port_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfLiabilityPortRater::GulfLiabilityPortRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf liability port");
    }
}

double GulfLiabilityPortRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfLiabilityPortRater::baseRate(const GulfLiabilityPortInput& in) const {
    const double rate = lookup("GULF_LIABILITY_PORT.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> GulfLiabilityPortRater::validate(const GulfLiabilityPortInput& in) const {
    std::vector<std::string> problems;
    if (in.port_no.empty()) problems.emplace_back("port no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    return problems;
}

double GulfLiabilityPortRater::rateBrokerage(const GulfLiabilityPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_LIABILITY_PORT.BROKERAGE", 0.95);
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

double GulfLiabilityPortRater::rateCommissionByRoute(const GulfLiabilityPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_LIABILITY_PORT.COMMISSIONBYROUTE", 1.25);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfLiabilityPortRater::rateExcessByClass(const GulfLiabilityPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_LIABILITY_PORT.EXCESSBYCLASS", 0.85);
    if (in.line_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfLiabilityPortRater::rateLoadingForTerm(const GulfLiabilityPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_LIABILITY_PORT.LOADINGFORTERM", 1.00);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfLiabilityPortRater::rateLoadingByClass(const GulfLiabilityPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_LIABILITY_PORT.LOADINGBYCLASS", 1.25);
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

double GulfLiabilityPortRater::rateReserveByAge(const GulfLiabilityPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_LIABILITY_PORT.RESERVEBYAGE", 1.10);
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

double GulfLiabilityPortRater::rateLoadingByAge(const GulfLiabilityPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_LIABILITY_PORT.LOADINGBYAGE", 1.00);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfLiabilityPortRater::rateDiscountByClass(const GulfLiabilityPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_LIABILITY_PORT.DISCOUNTBYCLASS", 1.00);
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

double GulfLiabilityPortRater::rateReserveForPeril(const GulfLiabilityPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_LIABILITY_PORT.RESERVEFORPERIL", 1.10);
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

double GulfLiabilityPortRater::rateSurchargeByRoute(const GulfLiabilityPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_LIABILITY_PORT.SURCHARGEBYROUTE", 1.25);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfLiabilityPortRater::rateBrokerageByRoute(const GulfLiabilityPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_LIABILITY_PORT.BROKERAGEBYROUTE", 1.10);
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

}  // namespace qnm::pricing
