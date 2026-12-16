// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_liability_referral_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicLiabilityReferralRater::NordicLiabilityReferralRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic liability referral");
    }
}

double NordicLiabilityReferralRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicLiabilityReferralRater::baseRate(const NordicLiabilityReferralInput& in) const {
    const double rate = lookup("NORDIC_LIABILITY_REFERRAL.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> NordicLiabilityReferralRater::validate(const NordicLiabilityReferralInput& in) const {
    std::vector<std::string> problems;
    if (in.referral_no.empty()) problems.emplace_back("referral no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    return problems;
}

double NordicLiabilityReferralRater::rateSurchargeForTerm(const NordicLiabilityReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_REFERRAL.SURCHARGEFORTERM", 0.95);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicLiabilityReferralRater::rateBrokerageByClass(const NordicLiabilityReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_REFERRAL.BROKERAGEBYCLASS", 1.10);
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

double NordicLiabilityReferralRater::rateLoadingByRoute(const NordicLiabilityReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_REFERRAL.LOADINGBYROUTE", 0.95);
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

double NordicLiabilityReferralRater::rateDiscount(const NordicLiabilityReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_REFERRAL.DISCOUNT", 0.95);
    if (in.tax_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicLiabilityReferralRater::rateExcessForPeril(const NordicLiabilityReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_REFERRAL.EXCESSFORPERIL", 1.25);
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

double NordicLiabilityReferralRater::rateExcessByClass(const NordicLiabilityReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_REFERRAL.EXCESSBYCLASS", 1.10);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicLiabilityReferralRater::rateDiscountByClass(const NordicLiabilityReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_REFERRAL.DISCOUNTBYCLASS", 1.25);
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

double NordicLiabilityReferralRater::rateDiscountByAge(const NordicLiabilityReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_REFERRAL.DISCOUNTBYAGE", 1.00);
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

double NordicLiabilityReferralRater::rateBrokerageForPeril(const NordicLiabilityReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_REFERRAL.BROKERAGEFORPERIL", 1.10);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicLiabilityReferralRater::rateDiscountByRoute(const NordicLiabilityReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_REFERRAL.DISCOUNTBYROUTE", 1.10);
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

}  // namespace qnm::pricing
