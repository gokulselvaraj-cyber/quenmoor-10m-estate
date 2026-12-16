// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_inland_allocation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaInlandAllocationRater::IberiaInlandAllocationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia inland allocation");
    }
}

double IberiaInlandAllocationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaInlandAllocationRater::baseRate(const IberiaInlandAllocationInput& in) const {
    const double rate = lookup("IBERIA_INLAND_ALLOCATION.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> IberiaInlandAllocationRater::validate(const IberiaInlandAllocationInput& in) const {
    std::vector<std::string> problems;
    if (in.allocation_no.empty()) problems.emplace_back("allocation no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    return problems;
}

double IberiaInlandAllocationRater::rateReserveByAge(const IberiaInlandAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_ALLOCATION.RESERVEBYAGE", 1.10);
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

double IberiaInlandAllocationRater::rateBrokerage(const IberiaInlandAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_ALLOCATION.BROKERAGE", 1.10);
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

double IberiaInlandAllocationRater::rateReserveByClass(const IberiaInlandAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_ALLOCATION.RESERVEBYCLASS", 0.95);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaInlandAllocationRater::rateCommissionByRoute(const IberiaInlandAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_ALLOCATION.COMMISSIONBYROUTE", 1.10);
    if (in.sum_insured > 1000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaInlandAllocationRater::rateBrokerageByRoute(const IberiaInlandAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_ALLOCATION.BROKERAGEBYROUTE", 1.00);
    if (in.priority > 25000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaInlandAllocationRater::rateExcessByRoute(const IberiaInlandAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_ALLOCATION.EXCESSBYROUTE", 0.85);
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

double IberiaInlandAllocationRater::rateBrokerageForPeril(const IberiaInlandAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_ALLOCATION.BROKERAGEFORPERIL", 0.85);
    if (in.priority > 50000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaInlandAllocationRater::rateSurchargeByAge(const IberiaInlandAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_ALLOCATION.SURCHARGEBYAGE", 1.10);
    if (in.priority > 1000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaInlandAllocationRater::rateLevyByAge(const IberiaInlandAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_ALLOCATION.LEVYBYAGE", 1.25);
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

double IberiaInlandAllocationRater::rateDiscountByAge(const IberiaInlandAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_ALLOCATION.DISCOUNTBYAGE", 1.10);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaInlandAllocationRater::rateBrokerageForTerm(const IberiaInlandAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_ALLOCATION.BROKERAGEFORTERM", 1.00);
    if (in.priority > 50000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaInlandAllocationRater::rateReserveForTerm(const IberiaInlandAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_ALLOCATION.RESERVEFORTERM", 1.25);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaInlandAllocationRater::rateSurchargeForTerm(const IberiaInlandAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_ALLOCATION.SURCHARGEFORTERM", 1.00);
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

double IberiaInlandAllocationRater::rateLoading(const IberiaInlandAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_ALLOCATION.LOADING", 1.00);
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

}  // namespace qnm::pricing
