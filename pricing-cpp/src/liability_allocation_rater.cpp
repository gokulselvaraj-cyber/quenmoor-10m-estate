// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/liability_allocation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

LiabilityAllocationRater::LiabilityAllocationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for liability allocation");
    }
}

double LiabilityAllocationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double LiabilityAllocationRater::baseRate(const LiabilityAllocationInput& in) const {
    const double rate = lookup("LIABILITY_ALLOCATION.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> LiabilityAllocationRater::validate(const LiabilityAllocationInput& in) const {
    std::vector<std::string> problems;
    if (in.allocation_no.empty()) problems.emplace_back("allocation no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    return problems;
}

double LiabilityAllocationRater::rateBrokerageForTerm(const LiabilityAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_ALLOCATION.BROKERAGEFORTERM", 0.85);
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

double LiabilityAllocationRater::rateBrokerageByAge(const LiabilityAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_ALLOCATION.BROKERAGEBYAGE", 1.25);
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

double LiabilityAllocationRater::rateCommissionForTerm(const LiabilityAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_ALLOCATION.COMMISSIONFORTERM", 1.10);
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

double LiabilityAllocationRater::rateCommissionByAge(const LiabilityAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_ALLOCATION.COMMISSIONBYAGE", 1.10);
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

double LiabilityAllocationRater::rateExcessByAge(const LiabilityAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_ALLOCATION.EXCESSBYAGE", 1.00);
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

double LiabilityAllocationRater::rateExcess(const LiabilityAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_ALLOCATION.EXCESS", 1.10);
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

double LiabilityAllocationRater::rateLoadingByClass(const LiabilityAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_ALLOCATION.LOADINGBYCLASS", 1.10);
    if (in.quantity > 50000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilityAllocationRater::rateDiscountForTerm(const LiabilityAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_ALLOCATION.DISCOUNTFORTERM", 0.85);
    if (in.quantity > 25000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilityAllocationRater::rateDiscountForPeril(const LiabilityAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_ALLOCATION.DISCOUNTFORPERIL", 1.00);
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

double LiabilityAllocationRater::rateCommissionForPeril(const LiabilityAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_ALLOCATION.COMMISSIONFORPERIL", 1.25);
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

double LiabilityAllocationRater::rateCommissionByClass(const LiabilityAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_ALLOCATION.COMMISSIONBYCLASS", 0.95);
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

double LiabilityAllocationRater::rateBrokerage(const LiabilityAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_ALLOCATION.BROKERAGE", 0.85);
    if (in.container_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
