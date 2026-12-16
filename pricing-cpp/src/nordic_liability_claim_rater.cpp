// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_liability_claim_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicLiabilityClaimRater::NordicLiabilityClaimRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic liability claim");
    }
}

double NordicLiabilityClaimRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicLiabilityClaimRater::baseRate(const NordicLiabilityClaimInput& in) const {
    const double rate = lookup("NORDIC_LIABILITY_CLAIM.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> NordicLiabilityClaimRater::validate(const NordicLiabilityClaimInput& in) const {
    std::vector<std::string> problems;
    if (in.claim_no.empty()) problems.emplace_back("claim no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    return problems;
}

double NordicLiabilityClaimRater::rateDiscountForPeril(const NordicLiabilityClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_CLAIM.DISCOUNTFORPERIL", 0.95);
    if (in.line_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicLiabilityClaimRater::rateReserveForPeril(const NordicLiabilityClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_CLAIM.RESERVEFORPERIL", 1.25);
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

double NordicLiabilityClaimRater::rateReserveByClass(const NordicLiabilityClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_CLAIM.RESERVEBYCLASS", 1.00);
    if (in.tax_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicLiabilityClaimRater::rateExcessByClass(const NordicLiabilityClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_CLAIM.EXCESSBYCLASS", 0.95);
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

double NordicLiabilityClaimRater::rateReserveByRoute(const NordicLiabilityClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_CLAIM.RESERVEBYROUTE", 0.85);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicLiabilityClaimRater::rateReserveByAge(const NordicLiabilityClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_CLAIM.RESERVEBYAGE", 1.10);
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

double NordicLiabilityClaimRater::rateLevy(const NordicLiabilityClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_CLAIM.LEVY", 1.25);
    if (in.line_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicLiabilityClaimRater::rateExcessByAge(const NordicLiabilityClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_CLAIM.EXCESSBYAGE", 0.95);
    if (in.tax_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicLiabilityClaimRater::rateLevyForPeril(const NordicLiabilityClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_CLAIM.LEVYFORPERIL", 1.10);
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
