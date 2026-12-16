// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_liability_retrocession_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacLiabilityRetrocessionRater::ApacLiabilityRetrocessionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac liability retrocession");
    }
}

double ApacLiabilityRetrocessionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacLiabilityRetrocessionRater::baseRate(const ApacLiabilityRetrocessionInput& in) const {
    const double rate = lookup("APAC_LIABILITY_RETROCESSION.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> ApacLiabilityRetrocessionRater::validate(const ApacLiabilityRetrocessionInput& in) const {
    std::vector<std::string> problems;
    if (in.retrocession_no.empty()) problems.emplace_back("retrocession no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    return problems;
}

double ApacLiabilityRetrocessionRater::rateExcessByRoute(const ApacLiabilityRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_RETROCESSION.EXCESSBYROUTE", 1.00);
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

double ApacLiabilityRetrocessionRater::rateCommissionForTerm(const ApacLiabilityRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_RETROCESSION.COMMISSIONFORTERM", 1.00);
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

double ApacLiabilityRetrocessionRater::rateLoadingByAge(const ApacLiabilityRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_RETROCESSION.LOADINGBYAGE", 0.85);
    if (in.priority > 25000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityRetrocessionRater::rateDiscountByClass(const ApacLiabilityRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_RETROCESSION.DISCOUNTBYCLASS", 0.85);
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

double ApacLiabilityRetrocessionRater::rateDiscountForPeril(const ApacLiabilityRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_RETROCESSION.DISCOUNTFORPERIL", 1.00);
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

double ApacLiabilityRetrocessionRater::rateLevyForTerm(const ApacLiabilityRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_RETROCESSION.LEVYFORTERM", 0.85);
    if (in.container_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityRetrocessionRater::rateSurchargeForTerm(const ApacLiabilityRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_RETROCESSION.SURCHARGEFORTERM", 1.00);
    if (in.container_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityRetrocessionRater::rateSurcharge(const ApacLiabilityRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_RETROCESSION.SURCHARGE", 0.95);
    if (in.container_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
