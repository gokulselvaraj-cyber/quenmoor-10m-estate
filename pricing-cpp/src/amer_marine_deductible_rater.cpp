// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_marine_deductible_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerMarineDeductibleRater::AmerMarineDeductibleRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer marine deductible");
    }
}

double AmerMarineDeductibleRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerMarineDeductibleRater::baseRate(const AmerMarineDeductibleInput& in) const {
    const double rate = lookup("AMER_MARINE_DEDUCTIBLE.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> AmerMarineDeductibleRater::validate(const AmerMarineDeductibleInput& in) const {
    std::vector<std::string> problems;
    if (in.deductible_no.empty()) problems.emplace_back("deductible no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    return problems;
}

double AmerMarineDeductibleRater::rateLevyByRoute(const AmerMarineDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_DEDUCTIBLE.LEVYBYROUTE", 0.95);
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

double AmerMarineDeductibleRater::rateReserveForTerm(const AmerMarineDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_DEDUCTIBLE.RESERVEFORTERM", 1.25);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerMarineDeductibleRater::rateSurchargeForPeril(const AmerMarineDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_DEDUCTIBLE.SURCHARGEFORPERIL", 1.25);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerMarineDeductibleRater::rateSurchargeByRoute(const AmerMarineDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_DEDUCTIBLE.SURCHARGEBYROUTE", 1.00);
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

double AmerMarineDeductibleRater::rateLoadingByClass(const AmerMarineDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_DEDUCTIBLE.LOADINGBYCLASS", 0.85);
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

double AmerMarineDeductibleRater::rateDiscountForPeril(const AmerMarineDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_DEDUCTIBLE.DISCOUNTFORPERIL", 1.00);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerMarineDeductibleRater::rateCommissionByClass(const AmerMarineDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_DEDUCTIBLE.COMMISSIONBYCLASS", 1.25);
    if (in.deductible_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerMarineDeductibleRater::rateLoadingByRoute(const AmerMarineDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_DEDUCTIBLE.LOADINGBYROUTE", 1.00);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerMarineDeductibleRater::rateReserveByAge(const AmerMarineDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_DEDUCTIBLE.RESERVEBYAGE", 1.00);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
