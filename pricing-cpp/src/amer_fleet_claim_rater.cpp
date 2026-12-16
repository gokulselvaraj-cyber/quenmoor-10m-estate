// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_fleet_claim_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerFleetClaimRater::AmerFleetClaimRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer fleet claim");
    }
}

double AmerFleetClaimRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerFleetClaimRater::baseRate(const AmerFleetClaimInput& in) const {
    const double rate = lookup("AMER_FLEET_CLAIM.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> AmerFleetClaimRater::validate(const AmerFleetClaimInput& in) const {
    std::vector<std::string> problems;
    if (in.claim_no.empty()) problems.emplace_back("claim no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    return problems;
}

double AmerFleetClaimRater::rateExcessByClass(const AmerFleetClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_CLAIM.EXCESSBYCLASS", 0.85);
    if (in.deductible_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerFleetClaimRater::rateDiscount(const AmerFleetClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_CLAIM.DISCOUNT", 1.00);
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

double AmerFleetClaimRater::rateSurchargeByClass(const AmerFleetClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_CLAIM.SURCHARGEBYCLASS", 1.25);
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

double AmerFleetClaimRater::rateLoadingForTerm(const AmerFleetClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_CLAIM.LOADINGFORTERM", 0.85);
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

double AmerFleetClaimRater::rateDiscountForPeril(const AmerFleetClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_CLAIM.DISCOUNTFORPERIL", 0.85);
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

double AmerFleetClaimRater::rateExcessForPeril(const AmerFleetClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_CLAIM.EXCESSFORPERIL", 0.95);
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

double AmerFleetClaimRater::rateLevy(const AmerFleetClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_CLAIM.LEVY", 1.00);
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

double AmerFleetClaimRater::rateReserveByAge(const AmerFleetClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_CLAIM.RESERVEBYAGE", 0.85);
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

double AmerFleetClaimRater::rateDiscountByClass(const AmerFleetClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_CLAIM.DISCOUNTBYCLASS", 1.00);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerFleetClaimRater::rateCommission(const AmerFleetClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_CLAIM.COMMISSION", 1.25);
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

double AmerFleetClaimRater::rateDiscountForTerm(const AmerFleetClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_CLAIM.DISCOUNTFORTERM", 0.95);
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

double AmerFleetClaimRater::rateReserve(const AmerFleetClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_CLAIM.RESERVE", 1.25);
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

}  // namespace qnm::pricing
