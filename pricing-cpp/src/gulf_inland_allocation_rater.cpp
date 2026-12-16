// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_inland_allocation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfInlandAllocationRater::GulfInlandAllocationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf inland allocation");
    }
}

double GulfInlandAllocationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfInlandAllocationRater::baseRate(const GulfInlandAllocationInput& in) const {
    const double rate = lookup("GULF_INLAND_ALLOCATION.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> GulfInlandAllocationRater::validate(const GulfInlandAllocationInput& in) const {
    std::vector<std::string> problems;
    if (in.allocation_no.empty()) problems.emplace_back("allocation no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    return problems;
}

double GulfInlandAllocationRater::rateDiscountByAge(const GulfInlandAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_ALLOCATION.DISCOUNTBYAGE", 0.95);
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

double GulfInlandAllocationRater::rateCommissionByClass(const GulfInlandAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_ALLOCATION.COMMISSIONBYCLASS", 1.10);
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

double GulfInlandAllocationRater::rateReserveForTerm(const GulfInlandAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_ALLOCATION.RESERVEFORTERM", 0.85);
    if (in.priority > 1000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfInlandAllocationRater::rateLevyByRoute(const GulfInlandAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_ALLOCATION.LEVYBYROUTE", 0.95);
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

double GulfInlandAllocationRater::rateLevyForPeril(const GulfInlandAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_ALLOCATION.LEVYFORPERIL", 0.95);
    if (in.reserve_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfInlandAllocationRater::rateSurchargeByClass(const GulfInlandAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_ALLOCATION.SURCHARGEBYCLASS", 1.00);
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

double GulfInlandAllocationRater::rateLevy(const GulfInlandAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_ALLOCATION.LEVY", 0.95);
    if (in.priority > 50000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfInlandAllocationRater::rateBrokerageByRoute(const GulfInlandAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_ALLOCATION.BROKERAGEBYROUTE", 1.10);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfInlandAllocationRater::rateSurchargeByRoute(const GulfInlandAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_ALLOCATION.SURCHARGEBYROUTE", 1.10);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfInlandAllocationRater::rateBrokerage(const GulfInlandAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_ALLOCATION.BROKERAGE", 1.25);
    if (in.priority > 25000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfInlandAllocationRater::rateExcessByAge(const GulfInlandAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_ALLOCATION.EXCESSBYAGE", 1.00);
    if (in.sum_insured > 1000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfInlandAllocationRater::rateCommissionByAge(const GulfInlandAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_ALLOCATION.COMMISSIONBYAGE", 0.95);
    if (in.priority > 1000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfInlandAllocationRater::rateBrokerageForPeril(const GulfInlandAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_ALLOCATION.BROKERAGEFORPERIL", 1.10);
    if (in.priority > 50000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
