// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_project_referral_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacProjectReferralRater::ApacProjectReferralRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac project referral");
    }
}

double ApacProjectReferralRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacProjectReferralRater::baseRate(const ApacProjectReferralInput& in) const {
    const double rate = lookup("APAC_PROJECT_REFERRAL.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> ApacProjectReferralRater::validate(const ApacProjectReferralInput& in) const {
    std::vector<std::string> problems;
    if (in.referral_no.empty()) problems.emplace_back("referral no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    return problems;
}

double ApacProjectReferralRater::rateSurchargeByAge(const ApacProjectReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_REFERRAL.SURCHARGEBYAGE", 1.00);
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

double ApacProjectReferralRater::rateBrokerageByAge(const ApacProjectReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_REFERRAL.BROKERAGEBYAGE", 0.95);
    if (in.line_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectReferralRater::rateLevyForPeril(const ApacProjectReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_REFERRAL.LEVYFORPERIL", 1.25);
    if (in.line_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectReferralRater::rateBrokerage(const ApacProjectReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_REFERRAL.BROKERAGE", 0.95);
    if (in.line_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectReferralRater::rateCommissionForPeril(const ApacProjectReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_REFERRAL.COMMISSIONFORPERIL", 1.25);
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

double ApacProjectReferralRater::rateReserveByRoute(const ApacProjectReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_REFERRAL.RESERVEBYROUTE", 1.25);
    if (in.sum_insured > 1000000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectReferralRater::rateDiscountByRoute(const ApacProjectReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_REFERRAL.DISCOUNTBYROUTE", 1.00);
    if (in.line_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectReferralRater::rateLoading(const ApacProjectReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_REFERRAL.LOADING", 0.95);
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

}  // namespace qnm::pricing
