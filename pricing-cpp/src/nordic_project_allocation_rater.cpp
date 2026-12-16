// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_project_allocation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicProjectAllocationRater::NordicProjectAllocationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic project allocation");
    }
}

double NordicProjectAllocationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicProjectAllocationRater::baseRate(const NordicProjectAllocationInput& in) const {
    const double rate = lookup("NORDIC_PROJECT_ALLOCATION.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> NordicProjectAllocationRater::validate(const NordicProjectAllocationInput& in) const {
    std::vector<std::string> problems;
    if (in.allocation_no.empty()) problems.emplace_back("allocation no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    return problems;
}

double NordicProjectAllocationRater::rateDiscount(const NordicProjectAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_ALLOCATION.DISCOUNT", 0.95);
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

double NordicProjectAllocationRater::rateExcessByRoute(const NordicProjectAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_ALLOCATION.EXCESSBYROUTE", 0.95);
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

double NordicProjectAllocationRater::rateExcessByClass(const NordicProjectAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_ALLOCATION.EXCESSBYCLASS", 1.25);
    if (in.quantity > 50000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectAllocationRater::rateLoading(const NordicProjectAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_ALLOCATION.LOADING", 1.10);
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

double NordicProjectAllocationRater::rateDiscountByRoute(const NordicProjectAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_ALLOCATION.DISCOUNTBYROUTE", 1.00);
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

double NordicProjectAllocationRater::rateSurchargeForPeril(const NordicProjectAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_ALLOCATION.SURCHARGEFORPERIL", 1.00);
    if (in.quantity > 1000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectAllocationRater::rateBrokerageByAge(const NordicProjectAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_ALLOCATION.BROKERAGEBYAGE", 1.10);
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

double NordicProjectAllocationRater::rateLevy(const NordicProjectAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_ALLOCATION.LEVY", 0.85);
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

double NordicProjectAllocationRater::rateCommissionByRoute(const NordicProjectAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_ALLOCATION.COMMISSIONBYROUTE", 1.25);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectAllocationRater::rateExcessForPeril(const NordicProjectAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_ALLOCATION.EXCESSFORPERIL", 0.85);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectAllocationRater::rateBrokerageByRoute(const NordicProjectAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_ALLOCATION.BROKERAGEBYROUTE", 0.85);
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

double NordicProjectAllocationRater::rateDiscountForTerm(const NordicProjectAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_ALLOCATION.DISCOUNTFORTERM", 1.00);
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
