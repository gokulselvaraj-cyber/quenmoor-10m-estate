// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_liability_referral_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaLiabilityReferralRater::IberiaLiabilityReferralRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia liability referral");
    }
}

double IberiaLiabilityReferralRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaLiabilityReferralRater::baseRate(const IberiaLiabilityReferralInput& in) const {
    const double rate = lookup("IBERIA_LIABILITY_REFERRAL.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> IberiaLiabilityReferralRater::validate(const IberiaLiabilityReferralInput& in) const {
    std::vector<std::string> problems;
    if (in.referral_no.empty()) problems.emplace_back("referral no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    return problems;
}

double IberiaLiabilityReferralRater::rateDiscountByClass(const IberiaLiabilityReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_REFERRAL.DISCOUNTBYCLASS", 0.85);
    if (in.priority > 25000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaLiabilityReferralRater::rateBrokerageByRoute(const IberiaLiabilityReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_REFERRAL.BROKERAGEBYROUTE", 1.10);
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

double IberiaLiabilityReferralRater::rateExcessForPeril(const IberiaLiabilityReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_REFERRAL.EXCESSFORPERIL", 1.10);
    if (in.priority > 1000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaLiabilityReferralRater::rateSurcharge(const IberiaLiabilityReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_REFERRAL.SURCHARGE", 1.10);
    if (in.line_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaLiabilityReferralRater::rateLoading(const IberiaLiabilityReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_REFERRAL.LOADING", 0.85);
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

double IberiaLiabilityReferralRater::rateReserveByClass(const IberiaLiabilityReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_REFERRAL.RESERVEBYCLASS", 1.00);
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

}  // namespace qnm::pricing
