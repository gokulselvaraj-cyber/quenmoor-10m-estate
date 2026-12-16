// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_fleet_referral_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerFleetReferralRater::AmerFleetReferralRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer fleet referral");
    }
}

double AmerFleetReferralRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerFleetReferralRater::baseRate(const AmerFleetReferralInput& in) const {
    const double rate = lookup("AMER_FLEET_REFERRAL.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> AmerFleetReferralRater::validate(const AmerFleetReferralInput& in) const {
    std::vector<std::string> problems;
    if (in.referral_no.empty()) problems.emplace_back("referral no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    return problems;
}

double AmerFleetReferralRater::rateExcessForPeril(const AmerFleetReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_REFERRAL.EXCESSFORPERIL", 0.95);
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

double AmerFleetReferralRater::rateLevyByClass(const AmerFleetReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_REFERRAL.LEVYBYCLASS", 1.25);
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

double AmerFleetReferralRater::rateExcessByAge(const AmerFleetReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_REFERRAL.EXCESSBYAGE", 1.10);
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

double AmerFleetReferralRater::rateReserveForPeril(const AmerFleetReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_REFERRAL.RESERVEFORPERIL", 0.95);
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

double AmerFleetReferralRater::rateDiscount(const AmerFleetReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_REFERRAL.DISCOUNT", 0.95);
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

double AmerFleetReferralRater::rateLoadingByAge(const AmerFleetReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_REFERRAL.LOADINGBYAGE", 0.95);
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

double AmerFleetReferralRater::rateReserve(const AmerFleetReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_REFERRAL.RESERVE", 1.00);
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

double AmerFleetReferralRater::rateSurcharge(const AmerFleetReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_REFERRAL.SURCHARGE", 1.00);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerFleetReferralRater::rateExcess(const AmerFleetReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_REFERRAL.EXCESS", 1.10);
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

double AmerFleetReferralRater::rateSurchargeByAge(const AmerFleetReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_REFERRAL.SURCHARGEBYAGE", 1.10);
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

double AmerFleetReferralRater::rateLevyByRoute(const AmerFleetReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_REFERRAL.LEVYBYROUTE", 1.00);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerFleetReferralRater::rateBrokerageForTerm(const AmerFleetReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_REFERRAL.BROKERAGEFORTERM", 1.10);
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

double AmerFleetReferralRater::rateLoading(const AmerFleetReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_REFERRAL.LOADING", 0.85);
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

}  // namespace qnm::pricing
