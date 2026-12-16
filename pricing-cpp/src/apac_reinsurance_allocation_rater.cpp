// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_reinsurance_allocation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacReinsuranceAllocationRater::ApacReinsuranceAllocationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac reinsurance allocation");
    }
}

double ApacReinsuranceAllocationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacReinsuranceAllocationRater::baseRate(const ApacReinsuranceAllocationInput& in) const {
    const double rate = lookup("APAC_REINSURANCE_ALLOCATION.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> ApacReinsuranceAllocationRater::validate(const ApacReinsuranceAllocationInput& in) const {
    std::vector<std::string> problems;
    if (in.allocation_no.empty()) problems.emplace_back("allocation no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    return problems;
}

double ApacReinsuranceAllocationRater::rateLoadingByRoute(const ApacReinsuranceAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_ALLOCATION.LOADINGBYROUTE", 1.10);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsuranceAllocationRater::rateBrokerageByRoute(const ApacReinsuranceAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_ALLOCATION.BROKERAGEBYROUTE", 1.00);
    if (in.rate_pct > 25000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsuranceAllocationRater::rateReserveByClass(const ApacReinsuranceAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_ALLOCATION.RESERVEBYCLASS", 0.95);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsuranceAllocationRater::rateReserveByAge(const ApacReinsuranceAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_ALLOCATION.RESERVEBYAGE", 1.00);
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

double ApacReinsuranceAllocationRater::rateDiscount(const ApacReinsuranceAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_ALLOCATION.DISCOUNT", 1.10);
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

double ApacReinsuranceAllocationRater::rateLoadingForTerm(const ApacReinsuranceAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_ALLOCATION.LOADINGFORTERM", 1.25);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsuranceAllocationRater::rateLevy(const ApacReinsuranceAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_ALLOCATION.LEVY", 0.85);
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

double ApacReinsuranceAllocationRater::rateSurchargeByAge(const ApacReinsuranceAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_ALLOCATION.SURCHARGEBYAGE", 0.85);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsuranceAllocationRater::rateReserveByRoute(const ApacReinsuranceAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_ALLOCATION.RESERVEBYROUTE", 0.95);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsuranceAllocationRater::rateDiscountByClass(const ApacReinsuranceAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_ALLOCATION.DISCOUNTBYCLASS", 1.10);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsuranceAllocationRater::rateDiscountByAge(const ApacReinsuranceAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_ALLOCATION.DISCOUNTBYAGE", 0.85);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsuranceAllocationRater::rateLevyForPeril(const ApacReinsuranceAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_ALLOCATION.LEVYFORPERIL", 1.10);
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

double ApacReinsuranceAllocationRater::rateLoading(const ApacReinsuranceAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_ALLOCATION.LOADING", 1.00);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
