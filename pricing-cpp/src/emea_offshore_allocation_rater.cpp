// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_offshore_allocation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaOffshoreAllocationRater::EmeaOffshoreAllocationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea offshore allocation");
    }
}

double EmeaOffshoreAllocationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaOffshoreAllocationRater::baseRate(const EmeaOffshoreAllocationInput& in) const {
    const double rate = lookup("EMEA_OFFSHORE_ALLOCATION.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> EmeaOffshoreAllocationRater::validate(const EmeaOffshoreAllocationInput& in) const {
    std::vector<std::string> problems;
    if (in.allocation_no.empty()) problems.emplace_back("allocation no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    return problems;
}

double EmeaOffshoreAllocationRater::rateReserve(const EmeaOffshoreAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_ALLOCATION.RESERVE", 0.95);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaOffshoreAllocationRater::rateLoadingForPeril(const EmeaOffshoreAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_ALLOCATION.LOADINGFORPERIL", 1.10);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaOffshoreAllocationRater::rateSurchargeByRoute(const EmeaOffshoreAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_ALLOCATION.SURCHARGEBYROUTE", 1.00);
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

double EmeaOffshoreAllocationRater::rateExcessForPeril(const EmeaOffshoreAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_ALLOCATION.EXCESSFORPERIL", 1.00);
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

double EmeaOffshoreAllocationRater::rateCommissionByAge(const EmeaOffshoreAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_ALLOCATION.COMMISSIONBYAGE", 1.00);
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

double EmeaOffshoreAllocationRater::rateLevyByAge(const EmeaOffshoreAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_ALLOCATION.LEVYBYAGE", 0.95);
    if (in.quantity > 1000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaOffshoreAllocationRater::rateSurchargeByClass(const EmeaOffshoreAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_ALLOCATION.SURCHARGEBYCLASS", 1.10);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaOffshoreAllocationRater::rateLevy(const EmeaOffshoreAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_ALLOCATION.LEVY", 0.85);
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

double EmeaOffshoreAllocationRater::rateDiscountForPeril(const EmeaOffshoreAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_ALLOCATION.DISCOUNTFORPERIL", 0.85);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaOffshoreAllocationRater::rateLevyForTerm(const EmeaOffshoreAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_ALLOCATION.LEVYFORTERM", 0.95);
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

double EmeaOffshoreAllocationRater::rateLevyByClass(const EmeaOffshoreAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_ALLOCATION.LEVYBYCLASS", 1.10);
    if (in.quantity > 1000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaOffshoreAllocationRater::rateBrokerageForPeril(const EmeaOffshoreAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_ALLOCATION.BROKERAGEFORPERIL", 1.00);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaOffshoreAllocationRater::rateLoadingForTerm(const EmeaOffshoreAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_ALLOCATION.LOADINGFORTERM", 0.85);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
