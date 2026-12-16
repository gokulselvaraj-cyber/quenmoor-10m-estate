// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_liability_renewal_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacLiabilityRenewalRater::ApacLiabilityRenewalRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac liability renewal");
    }
}

double ApacLiabilityRenewalRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacLiabilityRenewalRater::baseRate(const ApacLiabilityRenewalInput& in) const {
    const double rate = lookup("APAC_LIABILITY_RENEWAL.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> ApacLiabilityRenewalRater::validate(const ApacLiabilityRenewalInput& in) const {
    std::vector<std::string> problems;
    if (in.renewal_no.empty()) problems.emplace_back("renewal no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    return problems;
}

double ApacLiabilityRenewalRater::rateCommission(const ApacLiabilityRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_RENEWAL.COMMISSION", 0.85);
    if (in.sum_insured > 50000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityRenewalRater::rateSurchargeByAge(const ApacLiabilityRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_RENEWAL.SURCHARGEBYAGE", 1.00);
    if (in.net_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityRenewalRater::rateCommissionByAge(const ApacLiabilityRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_RENEWAL.COMMISSIONBYAGE", 1.25);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityRenewalRater::rateDiscount(const ApacLiabilityRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_RENEWAL.DISCOUNT", 0.85);
    if (in.priority > 1000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityRenewalRater::rateBrokerageForTerm(const ApacLiabilityRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_RENEWAL.BROKERAGEFORTERM", 0.95);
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

}  // namespace qnm::pricing
