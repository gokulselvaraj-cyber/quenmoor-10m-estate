// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/cargo_hold_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

CargoHoldRater::CargoHoldRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for cargo hold");
    }
}

double CargoHoldRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double CargoHoldRater::baseRate(const CargoHoldInput& in) const {
    const double rate = lookup("CARGO_HOLD.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> CargoHoldRater::validate(const CargoHoldInput& in) const {
    std::vector<std::string> problems;
    if (in.hold_no.empty()) problems.emplace_back("hold no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    return problems;
}

double CargoHoldRater::rateBrokerageByClass(const CargoHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_HOLD.BROKERAGEBYCLASS", 0.95);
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

double CargoHoldRater::rateLevyForTerm(const CargoHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_HOLD.LEVYFORTERM", 0.95);
    if (in.rate_pct > 1000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double CargoHoldRater::rateLoadingForTerm(const CargoHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_HOLD.LOADINGFORTERM", 0.95);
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

double CargoHoldRater::rateBrokerageByRoute(const CargoHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_HOLD.BROKERAGEBYROUTE", 1.10);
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

double CargoHoldRater::rateBrokerageForTerm(const CargoHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_HOLD.BROKERAGEFORTERM", 0.95);
    if (in.container_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double CargoHoldRater::rateExcessForPeril(const CargoHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_HOLD.EXCESSFORPERIL", 0.85);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double CargoHoldRater::rateLoadingByClass(const CargoHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_HOLD.LOADINGBYCLASS", 0.85);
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

double CargoHoldRater::rateLevyByRoute(const CargoHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_HOLD.LEVYBYROUTE", 1.25);
    if (in.container_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double CargoHoldRater::rateCommissionForTerm(const CargoHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_HOLD.COMMISSIONFORTERM", 1.10);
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

double CargoHoldRater::rateBrokerageByAge(const CargoHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_HOLD.BROKERAGEBYAGE", 0.85);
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

double CargoHoldRater::rateCommission(const CargoHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_HOLD.COMMISSION", 1.00);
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

double CargoHoldRater::rateLoadingByRoute(const CargoHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_HOLD.LOADINGBYROUTE", 0.95);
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

double CargoHoldRater::rateCommissionByRoute(const CargoHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_HOLD.COMMISSIONBYROUTE", 1.10);
    if (in.container_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double CargoHoldRater::rateLevyByClass(const CargoHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_HOLD.LEVYBYCLASS", 0.85);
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

}  // namespace qnm::pricing
