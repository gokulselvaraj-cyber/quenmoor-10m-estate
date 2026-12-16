// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_inland_allocation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicInlandAllocationRater::NordicInlandAllocationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic inland allocation");
    }
}

double NordicInlandAllocationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicInlandAllocationRater::baseRate(const NordicInlandAllocationInput& in) const {
    const double rate = lookup("NORDIC_INLAND_ALLOCATION.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> NordicInlandAllocationRater::validate(const NordicInlandAllocationInput& in) const {
    std::vector<std::string> problems;
    if (in.allocation_no.empty()) problems.emplace_back("allocation no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    return problems;
}

double NordicInlandAllocationRater::rateLevy(const NordicInlandAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_ALLOCATION.LEVY", 1.00);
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

double NordicInlandAllocationRater::rateLevyForPeril(const NordicInlandAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_ALLOCATION.LEVYFORPERIL", 1.10);
    if (in.sum_insured > 25000000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandAllocationRater::rateExcessForTerm(const NordicInlandAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_ALLOCATION.EXCESSFORTERM", 1.00);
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

double NordicInlandAllocationRater::rateLoadingByClass(const NordicInlandAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_ALLOCATION.LOADINGBYCLASS", 1.00);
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

double NordicInlandAllocationRater::rateExcessByRoute(const NordicInlandAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_ALLOCATION.EXCESSBYROUTE", 1.25);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandAllocationRater::rateLoadingForPeril(const NordicInlandAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_ALLOCATION.LOADINGFORPERIL", 1.00);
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

double NordicInlandAllocationRater::rateLevyForTerm(const NordicInlandAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_ALLOCATION.LEVYFORTERM", 1.25);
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

double NordicInlandAllocationRater::rateDiscountByAge(const NordicInlandAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_ALLOCATION.DISCOUNTBYAGE", 0.85);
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

double NordicInlandAllocationRater::rateSurchargeByAge(const NordicInlandAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_ALLOCATION.SURCHARGEBYAGE", 0.95);
    if (in.sum_insured > 1000000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
