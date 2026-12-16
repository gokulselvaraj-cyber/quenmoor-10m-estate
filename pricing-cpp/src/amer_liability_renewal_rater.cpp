// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_liability_renewal_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerLiabilityRenewalRater::AmerLiabilityRenewalRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer liability renewal");
    }
}

double AmerLiabilityRenewalRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerLiabilityRenewalRater::baseRate(const AmerLiabilityRenewalInput& in) const {
    const double rate = lookup("AMER_LIABILITY_RENEWAL.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> AmerLiabilityRenewalRater::validate(const AmerLiabilityRenewalInput& in) const {
    std::vector<std::string> problems;
    if (in.renewal_no.empty()) problems.emplace_back("renewal no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    return problems;
}

double AmerLiabilityRenewalRater::rateDiscountByAge(const AmerLiabilityRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_RENEWAL.DISCOUNTBYAGE", 0.85);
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

double AmerLiabilityRenewalRater::rateBrokerageForPeril(const AmerLiabilityRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_RENEWAL.BROKERAGEFORPERIL", 1.10);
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

double AmerLiabilityRenewalRater::rateLevy(const AmerLiabilityRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_RENEWAL.LEVY", 1.25);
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

double AmerLiabilityRenewalRater::rateBrokerageForTerm(const AmerLiabilityRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_RENEWAL.BROKERAGEFORTERM", 0.85);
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

double AmerLiabilityRenewalRater::rateDiscountByRoute(const AmerLiabilityRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_RENEWAL.DISCOUNTBYROUTE", 1.00);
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

double AmerLiabilityRenewalRater::rateLevyByAge(const AmerLiabilityRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_RENEWAL.LEVYBYAGE", 1.25);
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

double AmerLiabilityRenewalRater::rateBrokerageByAge(const AmerLiabilityRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_RENEWAL.BROKERAGEBYAGE", 0.85);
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

double AmerLiabilityRenewalRater::rateCommissionForPeril(const AmerLiabilityRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_RENEWAL.COMMISSIONFORPERIL", 0.95);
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

double AmerLiabilityRenewalRater::rateExcessForTerm(const AmerLiabilityRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_RENEWAL.EXCESSFORTERM", 1.00);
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

double AmerLiabilityRenewalRater::rateReserveByRoute(const AmerLiabilityRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_RENEWAL.RESERVEBYROUTE", 1.10);
    if (in.sum_insured > 50000) {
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
