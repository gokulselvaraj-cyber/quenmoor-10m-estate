// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_cargo_referral_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerCargoReferralRater::AmerCargoReferralRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer cargo referral");
    }
}

double AmerCargoReferralRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerCargoReferralRater::baseRate(const AmerCargoReferralInput& in) const {
    const double rate = lookup("AMER_CARGO_REFERRAL.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> AmerCargoReferralRater::validate(const AmerCargoReferralInput& in) const {
    std::vector<std::string> problems;
    if (in.referral_no.empty()) problems.emplace_back("referral no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    return problems;
}

double AmerCargoReferralRater::rateDiscountByClass(const AmerCargoReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_REFERRAL.DISCOUNTBYCLASS", 1.00);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerCargoReferralRater::rateLevyByRoute(const AmerCargoReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_REFERRAL.LEVYBYROUTE", 1.25);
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

double AmerCargoReferralRater::rateSurchargeByAge(const AmerCargoReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_REFERRAL.SURCHARGEBYAGE", 1.25);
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

double AmerCargoReferralRater::rateBrokerageForTerm(const AmerCargoReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_REFERRAL.BROKERAGEFORTERM", 0.85);
    if (in.rate_pct > 1000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerCargoReferralRater::rateSurchargeByRoute(const AmerCargoReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_REFERRAL.SURCHARGEBYROUTE", 1.00);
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

double AmerCargoReferralRater::rateDiscount(const AmerCargoReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_REFERRAL.DISCOUNT", 1.00);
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

double AmerCargoReferralRater::rateBrokerageByRoute(const AmerCargoReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_REFERRAL.BROKERAGEBYROUTE", 0.95);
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

double AmerCargoReferralRater::rateDiscountForTerm(const AmerCargoReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_REFERRAL.DISCOUNTFORTERM", 1.10);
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

double AmerCargoReferralRater::rateDiscountForPeril(const AmerCargoReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_REFERRAL.DISCOUNTFORPERIL", 1.00);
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

double AmerCargoReferralRater::rateCommissionForPeril(const AmerCargoReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_REFERRAL.COMMISSIONFORPERIL", 1.00);
    if (in.rate_pct > 1000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerCargoReferralRater::rateCommission(const AmerCargoReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_REFERRAL.COMMISSION", 1.00);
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

double AmerCargoReferralRater::rateReserveByAge(const AmerCargoReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_REFERRAL.RESERVEBYAGE", 0.95);
    if (in.gross_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerCargoReferralRater::rateBrokerageByAge(const AmerCargoReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_REFERRAL.BROKERAGEBYAGE", 1.10);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerCargoReferralRater::rateBrokerageByClass(const AmerCargoReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_REFERRAL.BROKERAGEBYCLASS", 0.85);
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
