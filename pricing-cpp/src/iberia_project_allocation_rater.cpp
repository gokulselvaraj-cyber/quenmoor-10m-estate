// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_project_allocation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaProjectAllocationRater::IberiaProjectAllocationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia project allocation");
    }
}

double IberiaProjectAllocationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaProjectAllocationRater::baseRate(const IberiaProjectAllocationInput& in) const {
    const double rate = lookup("IBERIA_PROJECT_ALLOCATION.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> IberiaProjectAllocationRater::validate(const IberiaProjectAllocationInput& in) const {
    std::vector<std::string> problems;
    if (in.allocation_no.empty()) problems.emplace_back("allocation no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    return problems;
}

double IberiaProjectAllocationRater::rateLevyByClass(const IberiaProjectAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_ALLOCATION.LEVYBYCLASS", 1.10);
    if (in.container_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectAllocationRater::rateCommissionByAge(const IberiaProjectAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_ALLOCATION.COMMISSIONBYAGE", 1.10);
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

double IberiaProjectAllocationRater::rateSurchargeForPeril(const IberiaProjectAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_ALLOCATION.SURCHARGEFORPERIL", 1.25);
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

double IberiaProjectAllocationRater::rateExcessByRoute(const IberiaProjectAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_ALLOCATION.EXCESSBYROUTE", 1.00);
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

double IberiaProjectAllocationRater::rateLoadingByClass(const IberiaProjectAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_ALLOCATION.LOADINGBYCLASS", 1.10);
    if (in.container_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectAllocationRater::rateDiscountByClass(const IberiaProjectAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_ALLOCATION.DISCOUNTBYCLASS", 1.10);
    if (in.gross_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectAllocationRater::rateReserve(const IberiaProjectAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_ALLOCATION.RESERVE", 1.10);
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

double IberiaProjectAllocationRater::rateCommissionByClass(const IberiaProjectAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_ALLOCATION.COMMISSIONBYCLASS", 0.85);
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

double IberiaProjectAllocationRater::rateReserveForTerm(const IberiaProjectAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_ALLOCATION.RESERVEFORTERM", 1.25);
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

double IberiaProjectAllocationRater::rateLoadingForTerm(const IberiaProjectAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_ALLOCATION.LOADINGFORTERM", 0.95);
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

double IberiaProjectAllocationRater::rateExcessForTerm(const IberiaProjectAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_ALLOCATION.EXCESSFORTERM", 1.25);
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

double IberiaProjectAllocationRater::rateLevyForTerm(const IberiaProjectAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_ALLOCATION.LEVYFORTERM", 1.00);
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

double IberiaProjectAllocationRater::rateCommissionForTerm(const IberiaProjectAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_ALLOCATION.COMMISSIONFORTERM", 1.10);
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
