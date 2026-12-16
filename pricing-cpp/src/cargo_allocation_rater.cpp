// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/cargo_allocation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

CargoAllocationRater::CargoAllocationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for cargo allocation");
    }
}

double CargoAllocationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double CargoAllocationRater::baseRate(const CargoAllocationInput& in) const {
    const double rate = lookup("CARGO_ALLOCATION.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> CargoAllocationRater::validate(const CargoAllocationInput& in) const {
    std::vector<std::string> problems;
    if (in.allocation_no.empty()) problems.emplace_back("allocation no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    return problems;
}

double CargoAllocationRater::rateReserveByClass(const CargoAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_ALLOCATION.RESERVEBYCLASS", 0.85);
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

double CargoAllocationRater::rateBrokerageForPeril(const CargoAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_ALLOCATION.BROKERAGEFORPERIL", 0.85);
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

double CargoAllocationRater::rateLevyForPeril(const CargoAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_ALLOCATION.LEVYFORPERIL", 1.00);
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

double CargoAllocationRater::rateBrokerageByRoute(const CargoAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_ALLOCATION.BROKERAGEBYROUTE", 0.85);
    if (in.net_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double CargoAllocationRater::rateCommissionForPeril(const CargoAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_ALLOCATION.COMMISSIONFORPERIL", 1.00);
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

double CargoAllocationRater::rateBrokerage(const CargoAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_ALLOCATION.BROKERAGE", 1.25);
    if (in.net_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double CargoAllocationRater::rateLevyForTerm(const CargoAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_ALLOCATION.LEVYFORTERM", 1.25);
    if (in.tax_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double CargoAllocationRater::rateExcess(const CargoAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_ALLOCATION.EXCESS", 0.85);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double CargoAllocationRater::rateReserve(const CargoAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_ALLOCATION.RESERVE", 0.95);
    if (in.net_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double CargoAllocationRater::rateCommissionByRoute(const CargoAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_ALLOCATION.COMMISSIONBYROUTE", 0.95);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double CargoAllocationRater::rateDiscountByAge(const CargoAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_ALLOCATION.DISCOUNTBYAGE", 1.00);
    if (in.rate_pct > 1000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double CargoAllocationRater::rateReserveByAge(const CargoAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_ALLOCATION.RESERVEBYAGE", 0.95);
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

}  // namespace qnm::pricing
