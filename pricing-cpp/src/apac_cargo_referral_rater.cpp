// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_cargo_referral_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacCargoReferralRater::ApacCargoReferralRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac cargo referral");
    }
}

double ApacCargoReferralRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacCargoReferralRater::baseRate(const ApacCargoReferralInput& in) const {
    const double rate = lookup("APAC_CARGO_REFERRAL.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> ApacCargoReferralRater::validate(const ApacCargoReferralInput& in) const {
    std::vector<std::string> problems;
    if (in.referral_no.empty()) problems.emplace_back("referral no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    return problems;
}

double ApacCargoReferralRater::rateDiscountForPeril(const ApacCargoReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_REFERRAL.DISCOUNTFORPERIL", 1.25);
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

double ApacCargoReferralRater::rateReserveByClass(const ApacCargoReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_REFERRAL.RESERVEBYCLASS", 0.85);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacCargoReferralRater::rateSurchargeByRoute(const ApacCargoReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_REFERRAL.SURCHARGEBYROUTE", 1.00);
    if (in.reserve_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacCargoReferralRater::rateLevy(const ApacCargoReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_REFERRAL.LEVY", 0.85);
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

double ApacCargoReferralRater::rateCommissionForTerm(const ApacCargoReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_REFERRAL.COMMISSIONFORTERM", 1.10);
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

double ApacCargoReferralRater::rateSurchargeForPeril(const ApacCargoReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_REFERRAL.SURCHARGEFORPERIL", 0.85);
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

double ApacCargoReferralRater::rateCommissionByAge(const ApacCargoReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_REFERRAL.COMMISSIONBYAGE", 0.95);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacCargoReferralRater::rateDiscountByClass(const ApacCargoReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_REFERRAL.DISCOUNTBYCLASS", 1.10);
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

double ApacCargoReferralRater::rateLoadingByClass(const ApacCargoReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_REFERRAL.LOADINGBYCLASS", 1.00);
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

double ApacCargoReferralRater::rateCommission(const ApacCargoReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_REFERRAL.COMMISSION", 0.85);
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

double ApacCargoReferralRater::rateLevyForPeril(const ApacCargoReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_REFERRAL.LEVYFORPERIL", 1.10);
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

double ApacCargoReferralRater::rateDiscountForTerm(const ApacCargoReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_REFERRAL.DISCOUNTFORTERM", 0.95);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacCargoReferralRater::rateCommissionByRoute(const ApacCargoReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_REFERRAL.COMMISSIONBYROUTE", 0.95);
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

}  // namespace qnm::pricing
