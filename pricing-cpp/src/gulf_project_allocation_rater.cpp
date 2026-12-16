// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_project_allocation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfProjectAllocationRater::GulfProjectAllocationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf project allocation");
    }
}

double GulfProjectAllocationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfProjectAllocationRater::baseRate(const GulfProjectAllocationInput& in) const {
    const double rate = lookup("GULF_PROJECT_ALLOCATION.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> GulfProjectAllocationRater::validate(const GulfProjectAllocationInput& in) const {
    std::vector<std::string> problems;
    if (in.allocation_no.empty()) problems.emplace_back("allocation no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    return problems;
}

double GulfProjectAllocationRater::rateReserveByRoute(const GulfProjectAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_ALLOCATION.RESERVEBYROUTE", 1.25);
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

double GulfProjectAllocationRater::rateCommissionByRoute(const GulfProjectAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_ALLOCATION.COMMISSIONBYROUTE", 0.95);
    if (in.quantity > 25000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfProjectAllocationRater::rateLoadingForTerm(const GulfProjectAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_ALLOCATION.LOADINGFORTERM", 1.25);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfProjectAllocationRater::rateLevyByClass(const GulfProjectAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_ALLOCATION.LEVYBYCLASS", 0.95);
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

double GulfProjectAllocationRater::rateBrokerageByClass(const GulfProjectAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_ALLOCATION.BROKERAGEBYCLASS", 0.85);
    if (in.container_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfProjectAllocationRater::rateDiscountByAge(const GulfProjectAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_ALLOCATION.DISCOUNTBYAGE", 1.25);
    if (in.quantity > 1000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfProjectAllocationRater::rateSurchargeForTerm(const GulfProjectAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_ALLOCATION.SURCHARGEFORTERM", 0.85);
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

double GulfProjectAllocationRater::rateReserve(const GulfProjectAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_ALLOCATION.RESERVE", 1.25);
    if (in.quantity > 25000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfProjectAllocationRater::rateDiscount(const GulfProjectAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_ALLOCATION.DISCOUNT", 1.10);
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

double GulfProjectAllocationRater::rateBrokerageByAge(const GulfProjectAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_ALLOCATION.BROKERAGEBYAGE", 1.10);
    if (in.quantity > 1000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfProjectAllocationRater::rateCommission(const GulfProjectAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_ALLOCATION.COMMISSION", 1.10);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfProjectAllocationRater::rateLevyByAge(const GulfProjectAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_ALLOCATION.LEVYBYAGE", 0.85);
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

}  // namespace qnm::pricing
