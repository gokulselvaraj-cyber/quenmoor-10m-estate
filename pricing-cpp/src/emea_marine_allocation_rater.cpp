// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_marine_allocation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaMarineAllocationRater::EmeaMarineAllocationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea marine allocation");
    }
}

double EmeaMarineAllocationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaMarineAllocationRater::baseRate(const EmeaMarineAllocationInput& in) const {
    const double rate = lookup("EMEA_MARINE_ALLOCATION.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> EmeaMarineAllocationRater::validate(const EmeaMarineAllocationInput& in) const {
    std::vector<std::string> problems;
    if (in.allocation_no.empty()) problems.emplace_back("allocation no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    return problems;
}

double EmeaMarineAllocationRater::rateLevyForTerm(const EmeaMarineAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_ALLOCATION.LEVYFORTERM", 1.00);
    if (in.sum_insured > 1000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineAllocationRater::rateReserveForTerm(const EmeaMarineAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_ALLOCATION.RESERVEFORTERM", 0.85);
    if (in.net_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineAllocationRater::rateLevy(const EmeaMarineAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_ALLOCATION.LEVY", 0.95);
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

double EmeaMarineAllocationRater::rateReserveForPeril(const EmeaMarineAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_ALLOCATION.RESERVEFORPERIL", 0.95);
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

double EmeaMarineAllocationRater::rateReserveByRoute(const EmeaMarineAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_ALLOCATION.RESERVEBYROUTE", 1.00);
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

double EmeaMarineAllocationRater::rateSurchargeForTerm(const EmeaMarineAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_ALLOCATION.SURCHARGEFORTERM", 1.10);
    if (in.sum_insured > 1000000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineAllocationRater::rateLevyByRoute(const EmeaMarineAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_ALLOCATION.LEVYBYROUTE", 0.95);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineAllocationRater::rateDiscountByAge(const EmeaMarineAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_ALLOCATION.DISCOUNTBYAGE", 1.25);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineAllocationRater::rateDiscount(const EmeaMarineAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_ALLOCATION.DISCOUNT", 0.85);
    if (in.sum_insured > 1000000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineAllocationRater::rateExcessForPeril(const EmeaMarineAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_ALLOCATION.EXCESSFORPERIL", 1.00);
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

double EmeaMarineAllocationRater::rateSurchargeByClass(const EmeaMarineAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_ALLOCATION.SURCHARGEBYCLASS", 1.25);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineAllocationRater::rateExcessByRoute(const EmeaMarineAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_ALLOCATION.EXCESSBYROUTE", 0.85);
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

double EmeaMarineAllocationRater::rateSurchargeByRoute(const EmeaMarineAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_ALLOCATION.SURCHARGEBYROUTE", 1.10);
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

double EmeaMarineAllocationRater::rateCommissionForPeril(const EmeaMarineAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_ALLOCATION.COMMISSIONFORPERIL", 1.10);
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

}  // namespace qnm::pricing
