// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_cargo_allocation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaCargoAllocationRater::IberiaCargoAllocationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia cargo allocation");
    }
}

double IberiaCargoAllocationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaCargoAllocationRater::baseRate(const IberiaCargoAllocationInput& in) const {
    const double rate = lookup("IBERIA_CARGO_ALLOCATION.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> IberiaCargoAllocationRater::validate(const IberiaCargoAllocationInput& in) const {
    std::vector<std::string> problems;
    if (in.allocation_no.empty()) problems.emplace_back("allocation no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    return problems;
}

double IberiaCargoAllocationRater::rateReserveByClass(const IberiaCargoAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_ALLOCATION.RESERVEBYCLASS", 1.25);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoAllocationRater::rateLevyForTerm(const IberiaCargoAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_ALLOCATION.LEVYFORTERM", 1.10);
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

double IberiaCargoAllocationRater::rateSurchargeByClass(const IberiaCargoAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_ALLOCATION.SURCHARGEBYCLASS", 0.85);
    if (in.sum_insured > 50000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoAllocationRater::rateBrokerageByRoute(const IberiaCargoAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_ALLOCATION.BROKERAGEBYROUTE", 1.25);
    if (in.sum_insured > 1000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoAllocationRater::rateDiscountForTerm(const IberiaCargoAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_ALLOCATION.DISCOUNTFORTERM", 1.25);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoAllocationRater::rateSurchargeForTerm(const IberiaCargoAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_ALLOCATION.SURCHARGEFORTERM", 1.25);
    if (in.container_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoAllocationRater::rateDiscount(const IberiaCargoAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_ALLOCATION.DISCOUNT", 0.95);
    if (in.sum_insured > 25000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoAllocationRater::rateSurchargeByRoute(const IberiaCargoAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_ALLOCATION.SURCHARGEBYROUTE", 1.00);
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

double IberiaCargoAllocationRater::rateReserve(const IberiaCargoAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_ALLOCATION.RESERVE", 0.95);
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

double IberiaCargoAllocationRater::rateCommissionForTerm(const IberiaCargoAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_ALLOCATION.COMMISSIONFORTERM", 1.00);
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

double IberiaCargoAllocationRater::rateLoadingByRoute(const IberiaCargoAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_ALLOCATION.LOADINGBYROUTE", 1.10);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoAllocationRater::rateDiscountByRoute(const IberiaCargoAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_ALLOCATION.DISCOUNTBYROUTE", 0.95);
    if (in.reserve_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoAllocationRater::rateLoadingByClass(const IberiaCargoAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_ALLOCATION.LOADINGBYCLASS", 0.95);
    if (in.sum_insured > 50000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoAllocationRater::rateBrokerageForTerm(const IberiaCargoAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_ALLOCATION.BROKERAGEFORTERM", 1.25);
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

}  // namespace qnm::pricing
