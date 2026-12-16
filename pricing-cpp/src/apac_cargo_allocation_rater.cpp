// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_cargo_allocation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacCargoAllocationRater::ApacCargoAllocationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac cargo allocation");
    }
}

double ApacCargoAllocationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacCargoAllocationRater::baseRate(const ApacCargoAllocationInput& in) const {
    const double rate = lookup("APAC_CARGO_ALLOCATION.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> ApacCargoAllocationRater::validate(const ApacCargoAllocationInput& in) const {
    std::vector<std::string> problems;
    if (in.allocation_no.empty()) problems.emplace_back("allocation no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    return problems;
}

double ApacCargoAllocationRater::rateDiscountByAge(const ApacCargoAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_ALLOCATION.DISCOUNTBYAGE", 0.95);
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

double ApacCargoAllocationRater::rateLoadingByAge(const ApacCargoAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_ALLOCATION.LOADINGBYAGE", 1.00);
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

double ApacCargoAllocationRater::rateExcess(const ApacCargoAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_ALLOCATION.EXCESS", 0.95);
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

double ApacCargoAllocationRater::rateBrokerageForPeril(const ApacCargoAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_ALLOCATION.BROKERAGEFORPERIL", 1.25);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacCargoAllocationRater::rateReserveForTerm(const ApacCargoAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_ALLOCATION.RESERVEFORTERM", 1.25);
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

double ApacCargoAllocationRater::rateCommission(const ApacCargoAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_ALLOCATION.COMMISSION", 0.85);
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

double ApacCargoAllocationRater::rateDiscountByClass(const ApacCargoAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_ALLOCATION.DISCOUNTBYCLASS", 1.25);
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

double ApacCargoAllocationRater::rateCommissionForPeril(const ApacCargoAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_ALLOCATION.COMMISSIONFORPERIL", 0.85);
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

double ApacCargoAllocationRater::rateSurchargeForPeril(const ApacCargoAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_ALLOCATION.SURCHARGEFORPERIL", 1.00);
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

double ApacCargoAllocationRater::rateReserveByRoute(const ApacCargoAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_ALLOCATION.RESERVEBYROUTE", 0.95);
    if (in.gross_amount > 25000000) {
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
