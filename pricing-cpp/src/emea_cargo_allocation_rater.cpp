// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_cargo_allocation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaCargoAllocationRater::EmeaCargoAllocationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea cargo allocation");
    }
}

double EmeaCargoAllocationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaCargoAllocationRater::baseRate(const EmeaCargoAllocationInput& in) const {
    const double rate = lookup("EMEA_CARGO_ALLOCATION.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> EmeaCargoAllocationRater::validate(const EmeaCargoAllocationInput& in) const {
    std::vector<std::string> problems;
    if (in.allocation_no.empty()) problems.emplace_back("allocation no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    return problems;
}

double EmeaCargoAllocationRater::rateLoadingByClass(const EmeaCargoAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_ALLOCATION.LOADINGBYCLASS", 1.00);
    if (in.rate_pct > 1000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaCargoAllocationRater::rateCommissionByClass(const EmeaCargoAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_ALLOCATION.COMMISSIONBYCLASS", 0.95);
    if (in.sum_insured > 1000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaCargoAllocationRater::rateLoadingForTerm(const EmeaCargoAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_ALLOCATION.LOADINGFORTERM", 1.10);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaCargoAllocationRater::rateSurchargeForPeril(const EmeaCargoAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_ALLOCATION.SURCHARGEFORPERIL", 1.25);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaCargoAllocationRater::rateCommissionByAge(const EmeaCargoAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_ALLOCATION.COMMISSIONBYAGE", 0.95);
    if (in.sum_insured > 25000000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaCargoAllocationRater::rateDiscountForPeril(const EmeaCargoAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_ALLOCATION.DISCOUNTFORPERIL", 0.95);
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

double EmeaCargoAllocationRater::rateLevyByRoute(const EmeaCargoAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_ALLOCATION.LEVYBYROUTE", 0.95);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaCargoAllocationRater::rateExcessByClass(const EmeaCargoAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_ALLOCATION.EXCESSBYCLASS", 1.00);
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

double EmeaCargoAllocationRater::rateLoadingByRoute(const EmeaCargoAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_ALLOCATION.LOADINGBYROUTE", 1.25);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
