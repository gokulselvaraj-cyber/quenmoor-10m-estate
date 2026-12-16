// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/hull_endorsement_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

HullEndorsementRater::HullEndorsementRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for hull endorsement");
    }
}

double HullEndorsementRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double HullEndorsementRater::baseRate(const HullEndorsementInput& in) const {
    const double rate = lookup("HULL_ENDORSEMENT.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> HullEndorsementRater::validate(const HullEndorsementInput& in) const {
    std::vector<std::string> problems;
    if (in.endorsement_no.empty()) problems.emplace_back("endorsement no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    return problems;
}

double HullEndorsementRater::rateLevyForPeril(const HullEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_ENDORSEMENT.LEVYFORPERIL", 1.00);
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

double HullEndorsementRater::rateLoadingForPeril(const HullEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_ENDORSEMENT.LOADINGFORPERIL", 1.25);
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

double HullEndorsementRater::rateLevy(const HullEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_ENDORSEMENT.LEVY", 0.85);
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

double HullEndorsementRater::rateLevyForTerm(const HullEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_ENDORSEMENT.LEVYFORTERM", 0.85);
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

double HullEndorsementRater::rateSurcharge(const HullEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_ENDORSEMENT.SURCHARGE", 1.00);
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

double HullEndorsementRater::rateCommissionByRoute(const HullEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_ENDORSEMENT.COMMISSIONBYROUTE", 0.95);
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

double HullEndorsementRater::rateLoadingByRoute(const HullEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_ENDORSEMENT.LOADINGBYROUTE", 1.25);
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

double HullEndorsementRater::rateDiscountByRoute(const HullEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_ENDORSEMENT.DISCOUNTBYROUTE", 0.95);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double HullEndorsementRater::rateExcessForTerm(const HullEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_ENDORSEMENT.EXCESSFORTERM", 1.10);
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

double HullEndorsementRater::rateExcessByClass(const HullEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_ENDORSEMENT.EXCESSBYCLASS", 0.95);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
