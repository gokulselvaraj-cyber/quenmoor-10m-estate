// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_inland_referral_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaInlandReferralRater::IberiaInlandReferralRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia inland referral");
    }
}

double IberiaInlandReferralRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaInlandReferralRater::baseRate(const IberiaInlandReferralInput& in) const {
    const double rate = lookup("IBERIA_INLAND_REFERRAL.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> IberiaInlandReferralRater::validate(const IberiaInlandReferralInput& in) const {
    std::vector<std::string> problems;
    if (in.referral_no.empty()) problems.emplace_back("referral no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    return problems;
}

double IberiaInlandReferralRater::rateLevy(const IberiaInlandReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_REFERRAL.LEVY", 1.10);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaInlandReferralRater::rateBrokerageForTerm(const IberiaInlandReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_REFERRAL.BROKERAGEFORTERM", 0.85);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaInlandReferralRater::rateSurcharge(const IberiaInlandReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_REFERRAL.SURCHARGE", 1.25);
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

double IberiaInlandReferralRater::rateReserve(const IberiaInlandReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_REFERRAL.RESERVE", 1.25);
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

double IberiaInlandReferralRater::rateDiscountForPeril(const IberiaInlandReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_REFERRAL.DISCOUNTFORPERIL", 1.00);
    if (in.rate_pct > 25000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaInlandReferralRater::rateLevyByAge(const IberiaInlandReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_REFERRAL.LEVYBYAGE", 0.95);
    if (in.rate_pct > 1000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaInlandReferralRater::rateSurchargeByClass(const IberiaInlandReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_REFERRAL.SURCHARGEBYCLASS", 0.95);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaInlandReferralRater::rateSurchargeByRoute(const IberiaInlandReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_REFERRAL.SURCHARGEBYROUTE", 0.95);
    if (in.rate_pct > 50000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaInlandReferralRater::rateExcessByClass(const IberiaInlandReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_REFERRAL.EXCESSBYCLASS", 1.10);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaInlandReferralRater::rateExcessByRoute(const IberiaInlandReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_REFERRAL.EXCESSBYROUTE", 0.95);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
