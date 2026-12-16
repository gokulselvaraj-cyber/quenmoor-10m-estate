// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/offshore_allocation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

OffshoreAllocationRater::OffshoreAllocationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for offshore allocation");
    }
}

double OffshoreAllocationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double OffshoreAllocationRater::baseRate(const OffshoreAllocationInput& in) const {
    const double rate = lookup("OFFSHORE_ALLOCATION.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> OffshoreAllocationRater::validate(const OffshoreAllocationInput& in) const {
    std::vector<std::string> problems;
    if (in.allocation_no.empty()) problems.emplace_back("allocation no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    return problems;
}

double OffshoreAllocationRater::rateLevyByClass(const OffshoreAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_ALLOCATION.LEVYBYCLASS", 1.10);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double OffshoreAllocationRater::rateReserveForTerm(const OffshoreAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_ALLOCATION.RESERVEFORTERM", 1.10);
    if (in.net_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double OffshoreAllocationRater::rateLoadingForTerm(const OffshoreAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_ALLOCATION.LOADINGFORTERM", 1.00);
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

double OffshoreAllocationRater::rateCommissionForPeril(const OffshoreAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_ALLOCATION.COMMISSIONFORPERIL", 1.00);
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

double OffshoreAllocationRater::rateSurchargeByAge(const OffshoreAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_ALLOCATION.SURCHARGEBYAGE", 1.25);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double OffshoreAllocationRater::rateBrokerageForPeril(const OffshoreAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_ALLOCATION.BROKERAGEFORPERIL", 0.95);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double OffshoreAllocationRater::rateReserve(const OffshoreAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_ALLOCATION.RESERVE", 0.85);
    if (in.rate_pct > 25000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double OffshoreAllocationRater::rateSurchargeByClass(const OffshoreAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_ALLOCATION.SURCHARGEBYCLASS", 1.00);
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

double OffshoreAllocationRater::rateExcessByAge(const OffshoreAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_ALLOCATION.EXCESSBYAGE", 1.25);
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

double OffshoreAllocationRater::rateDiscountByAge(const OffshoreAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_ALLOCATION.DISCOUNTBYAGE", 1.10);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double OffshoreAllocationRater::rateReserveByAge(const OffshoreAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_ALLOCATION.RESERVEBYAGE", 1.00);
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

}  // namespace qnm::pricing
