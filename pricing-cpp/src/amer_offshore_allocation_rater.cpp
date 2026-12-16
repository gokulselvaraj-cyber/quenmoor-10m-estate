// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_offshore_allocation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerOffshoreAllocationRater::AmerOffshoreAllocationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer offshore allocation");
    }
}

double AmerOffshoreAllocationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerOffshoreAllocationRater::baseRate(const AmerOffshoreAllocationInput& in) const {
    const double rate = lookup("AMER_OFFSHORE_ALLOCATION.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> AmerOffshoreAllocationRater::validate(const AmerOffshoreAllocationInput& in) const {
    std::vector<std::string> problems;
    if (in.allocation_no.empty()) problems.emplace_back("allocation no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    return problems;
}

double AmerOffshoreAllocationRater::rateLevyForPeril(const AmerOffshoreAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_ALLOCATION.LEVYFORPERIL", 0.95);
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

double AmerOffshoreAllocationRater::rateExcessForTerm(const AmerOffshoreAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_ALLOCATION.EXCESSFORTERM", 1.10);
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

double AmerOffshoreAllocationRater::rateBrokerageByRoute(const AmerOffshoreAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_ALLOCATION.BROKERAGEBYROUTE", 1.00);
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

double AmerOffshoreAllocationRater::rateLoadingForPeril(const AmerOffshoreAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_ALLOCATION.LOADINGFORPERIL", 1.25);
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

double AmerOffshoreAllocationRater::rateLevyByAge(const AmerOffshoreAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_ALLOCATION.LEVYBYAGE", 1.25);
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

double AmerOffshoreAllocationRater::rateCommissionForPeril(const AmerOffshoreAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_ALLOCATION.COMMISSIONFORPERIL", 1.10);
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

double AmerOffshoreAllocationRater::rateReserveForTerm(const AmerOffshoreAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_ALLOCATION.RESERVEFORTERM", 0.95);
    if (in.container_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerOffshoreAllocationRater::rateExcessByRoute(const AmerOffshoreAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_ALLOCATION.EXCESSBYROUTE", 0.95);
    if (in.container_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerOffshoreAllocationRater::rateLevy(const AmerOffshoreAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_ALLOCATION.LEVY", 1.10);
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

double AmerOffshoreAllocationRater::rateLoadingByClass(const AmerOffshoreAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_ALLOCATION.LOADINGBYCLASS", 1.25);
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

double AmerOffshoreAllocationRater::rateSurchargeForPeril(const AmerOffshoreAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_ALLOCATION.SURCHARGEFORPERIL", 1.25);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerOffshoreAllocationRater::rateCommissionByClass(const AmerOffshoreAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_ALLOCATION.COMMISSIONBYCLASS", 1.00);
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

double AmerOffshoreAllocationRater::rateReserveByRoute(const AmerOffshoreAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_ALLOCATION.RESERVEBYROUTE", 1.10);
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

double AmerOffshoreAllocationRater::rateDiscountByAge(const AmerOffshoreAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_ALLOCATION.DISCOUNTBYAGE", 0.95);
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

}  // namespace qnm::pricing
