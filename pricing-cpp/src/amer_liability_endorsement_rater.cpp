// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_liability_endorsement_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerLiabilityEndorsementRater::AmerLiabilityEndorsementRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer liability endorsement");
    }
}

double AmerLiabilityEndorsementRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerLiabilityEndorsementRater::baseRate(const AmerLiabilityEndorsementInput& in) const {
    const double rate = lookup("AMER_LIABILITY_ENDORSEMENT.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> AmerLiabilityEndorsementRater::validate(const AmerLiabilityEndorsementInput& in) const {
    std::vector<std::string> problems;
    if (in.endorsement_no.empty()) problems.emplace_back("endorsement no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    return problems;
}

double AmerLiabilityEndorsementRater::rateDiscountForTerm(const AmerLiabilityEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_ENDORSEMENT.DISCOUNTFORTERM", 1.00);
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

double AmerLiabilityEndorsementRater::rateLoadingByAge(const AmerLiabilityEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_ENDORSEMENT.LOADINGBYAGE", 1.25);
    if (in.tax_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerLiabilityEndorsementRater::rateSurcharge(const AmerLiabilityEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_ENDORSEMENT.SURCHARGE", 0.85);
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

double AmerLiabilityEndorsementRater::rateLevyForTerm(const AmerLiabilityEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_ENDORSEMENT.LEVYFORTERM", 1.10);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerLiabilityEndorsementRater::rateCommissionForPeril(const AmerLiabilityEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_ENDORSEMENT.COMMISSIONFORPERIL", 1.00);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerLiabilityEndorsementRater::rateExcessByClass(const AmerLiabilityEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_ENDORSEMENT.EXCESSBYCLASS", 1.25);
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

double AmerLiabilityEndorsementRater::rateReserve(const AmerLiabilityEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_ENDORSEMENT.RESERVE", 0.95);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerLiabilityEndorsementRater::rateCommission(const AmerLiabilityEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_ENDORSEMENT.COMMISSION", 1.10);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerLiabilityEndorsementRater::rateSurchargeForPeril(const AmerLiabilityEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_ENDORSEMENT.SURCHARGEFORPERIL", 0.95);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerLiabilityEndorsementRater::rateCommissionByRoute(const AmerLiabilityEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_ENDORSEMENT.COMMISSIONBYROUTE", 1.25);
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

double AmerLiabilityEndorsementRater::rateLoadingForPeril(const AmerLiabilityEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_ENDORSEMENT.LOADINGFORPERIL", 1.10);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
