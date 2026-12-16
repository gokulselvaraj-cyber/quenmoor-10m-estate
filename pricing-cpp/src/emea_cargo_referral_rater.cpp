// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_cargo_referral_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaCargoReferralRater::EmeaCargoReferralRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea cargo referral");
    }
}

double EmeaCargoReferralRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaCargoReferralRater::baseRate(const EmeaCargoReferralInput& in) const {
    const double rate = lookup("EMEA_CARGO_REFERRAL.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> EmeaCargoReferralRater::validate(const EmeaCargoReferralInput& in) const {
    std::vector<std::string> problems;
    if (in.referral_no.empty()) problems.emplace_back("referral no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    return problems;
}

double EmeaCargoReferralRater::rateExcessByRoute(const EmeaCargoReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_REFERRAL.EXCESSBYROUTE", 1.25);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaCargoReferralRater::rateLoadingForPeril(const EmeaCargoReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_REFERRAL.LOADINGFORPERIL", 1.25);
    if (in.tax_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaCargoReferralRater::rateSurchargeByClass(const EmeaCargoReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_REFERRAL.SURCHARGEBYCLASS", 1.25);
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

double EmeaCargoReferralRater::rateLevy(const EmeaCargoReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_REFERRAL.LEVY", 1.00);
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

double EmeaCargoReferralRater::rateDiscountByRoute(const EmeaCargoReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_REFERRAL.DISCOUNTBYROUTE", 0.95);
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
