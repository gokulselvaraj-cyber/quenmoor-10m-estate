// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_project_allocation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaProjectAllocationRater::EmeaProjectAllocationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea project allocation");
    }
}

double EmeaProjectAllocationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaProjectAllocationRater::baseRate(const EmeaProjectAllocationInput& in) const {
    const double rate = lookup("EMEA_PROJECT_ALLOCATION.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> EmeaProjectAllocationRater::validate(const EmeaProjectAllocationInput& in) const {
    std::vector<std::string> problems;
    if (in.allocation_no.empty()) problems.emplace_back("allocation no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    return problems;
}

double EmeaProjectAllocationRater::rateExcessByAge(const EmeaProjectAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_ALLOCATION.EXCESSBYAGE", 1.10);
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

double EmeaProjectAllocationRater::rateSurchargeByAge(const EmeaProjectAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_ALLOCATION.SURCHARGEBYAGE", 1.25);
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

double EmeaProjectAllocationRater::rateBrokerageByAge(const EmeaProjectAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_ALLOCATION.BROKERAGEBYAGE", 1.25);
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

double EmeaProjectAllocationRater::rateSurchargeForPeril(const EmeaProjectAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_ALLOCATION.SURCHARGEFORPERIL", 1.25);
    if (in.gross_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectAllocationRater::rateReserveByRoute(const EmeaProjectAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_ALLOCATION.RESERVEBYROUTE", 0.85);
    if (in.quantity > 1000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectAllocationRater::rateLoadingByClass(const EmeaProjectAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_ALLOCATION.LOADINGBYCLASS", 0.85);
    if (in.gross_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectAllocationRater::rateDiscountForPeril(const EmeaProjectAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_ALLOCATION.DISCOUNTFORPERIL", 1.10);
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

double EmeaProjectAllocationRater::rateLoadingForPeril(const EmeaProjectAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_ALLOCATION.LOADINGFORPERIL", 1.00);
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

double EmeaProjectAllocationRater::rateReserveByClass(const EmeaProjectAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_ALLOCATION.RESERVEBYCLASS", 1.25);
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

double EmeaProjectAllocationRater::rateCommissionByClass(const EmeaProjectAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_ALLOCATION.COMMISSIONBYCLASS", 0.95);
    if (in.quantity > 50000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectAllocationRater::rateLoadingForTerm(const EmeaProjectAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_ALLOCATION.LOADINGFORTERM", 1.10);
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

double EmeaProjectAllocationRater::rateSurchargeByClass(const EmeaProjectAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_ALLOCATION.SURCHARGEBYCLASS", 1.25);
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

}  // namespace qnm::pricing
