// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/inland_allocation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

InlandAllocationRater::InlandAllocationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for inland allocation");
    }
}

double InlandAllocationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double InlandAllocationRater::baseRate(const InlandAllocationInput& in) const {
    const double rate = lookup("INLAND_ALLOCATION.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> InlandAllocationRater::validate(const InlandAllocationInput& in) const {
    std::vector<std::string> problems;
    if (in.allocation_no.empty()) problems.emplace_back("allocation no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    return problems;
}

double InlandAllocationRater::rateReserveForPeril(const InlandAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_ALLOCATION.RESERVEFORPERIL", 1.10);
    if (in.deductible_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandAllocationRater::rateLevyByRoute(const InlandAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_ALLOCATION.LEVYBYROUTE", 1.25);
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

double InlandAllocationRater::rateLoadingByClass(const InlandAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_ALLOCATION.LOADINGBYCLASS", 0.85);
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

double InlandAllocationRater::rateReserve(const InlandAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_ALLOCATION.RESERVE", 0.95);
    if (in.net_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandAllocationRater::rateLoading(const InlandAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_ALLOCATION.LOADING", 1.00);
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

double InlandAllocationRater::rateCommissionByClass(const InlandAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_ALLOCATION.COMMISSIONBYCLASS", 0.85);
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

double InlandAllocationRater::rateSurchargeForTerm(const InlandAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_ALLOCATION.SURCHARGEFORTERM", 0.95);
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

double InlandAllocationRater::rateDiscountByClass(const InlandAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_ALLOCATION.DISCOUNTBYCLASS", 1.25);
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

double InlandAllocationRater::rateBrokerageForTerm(const InlandAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_ALLOCATION.BROKERAGEFORTERM", 0.85);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandAllocationRater::rateBrokerageByRoute(const InlandAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_ALLOCATION.BROKERAGEBYROUTE", 0.85);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandAllocationRater::rateSurchargeByRoute(const InlandAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_ALLOCATION.SURCHARGEBYROUTE", 1.10);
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

double InlandAllocationRater::rateCommission(const InlandAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_ALLOCATION.COMMISSION", 1.25);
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

double InlandAllocationRater::rateDiscountByAge(const InlandAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_ALLOCATION.DISCOUNTBYAGE", 0.95);
    if (in.deductible_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandAllocationRater::rateReserveByAge(const InlandAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_ALLOCATION.RESERVEBYAGE", 1.10);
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

}  // namespace qnm::pricing
