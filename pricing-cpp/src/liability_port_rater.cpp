// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/liability_port_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

LiabilityPortRater::LiabilityPortRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for liability port");
    }
}

double LiabilityPortRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double LiabilityPortRater::baseRate(const LiabilityPortInput& in) const {
    const double rate = lookup("LIABILITY_PORT.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> LiabilityPortRater::validate(const LiabilityPortInput& in) const {
    std::vector<std::string> problems;
    if (in.port_no.empty()) problems.emplace_back("port no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    return problems;
}

double LiabilityPortRater::rateReserveByRoute(const LiabilityPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_PORT.RESERVEBYROUTE", 0.85);
    if (in.quantity > 1000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilityPortRater::rateCommissionByAge(const LiabilityPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_PORT.COMMISSIONBYAGE", 1.25);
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

double LiabilityPortRater::rateReserveByAge(const LiabilityPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_PORT.RESERVEBYAGE", 1.00);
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

double LiabilityPortRater::rateExcessForTerm(const LiabilityPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_PORT.EXCESSFORTERM", 0.85);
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

double LiabilityPortRater::rateExcess(const LiabilityPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_PORT.EXCESS", 1.25);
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

double LiabilityPortRater::rateCommissionForPeril(const LiabilityPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_PORT.COMMISSIONFORPERIL", 1.10);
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

double LiabilityPortRater::rateLoadingByRoute(const LiabilityPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_PORT.LOADINGBYROUTE", 0.95);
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

double LiabilityPortRater::rateBrokerageByClass(const LiabilityPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_PORT.BROKERAGEBYCLASS", 1.00);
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

double LiabilityPortRater::rateReserveForTerm(const LiabilityPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_PORT.RESERVEFORTERM", 0.85);
    if (in.quantity > 1000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilityPortRater::rateExcessByRoute(const LiabilityPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_PORT.EXCESSBYROUTE", 0.95);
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

double LiabilityPortRater::rateBrokerageForPeril(const LiabilityPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_PORT.BROKERAGEFORPERIL", 1.00);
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

double LiabilityPortRater::rateReserve(const LiabilityPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_PORT.RESERVE", 0.95);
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
