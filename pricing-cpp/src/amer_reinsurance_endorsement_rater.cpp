// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_reinsurance_endorsement_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerReinsuranceEndorsementRater::AmerReinsuranceEndorsementRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer reinsurance endorsement");
    }
}

double AmerReinsuranceEndorsementRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerReinsuranceEndorsementRater::baseRate(const AmerReinsuranceEndorsementInput& in) const {
    const double rate = lookup("AMER_REINSURANCE_ENDORSEMENT.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> AmerReinsuranceEndorsementRater::validate(const AmerReinsuranceEndorsementInput& in) const {
    std::vector<std::string> problems;
    if (in.endorsement_no.empty()) problems.emplace_back("endorsement no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    return problems;
}

double AmerReinsuranceEndorsementRater::rateSurcharge(const AmerReinsuranceEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_ENDORSEMENT.SURCHARGE", 0.95);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsuranceEndorsementRater::rateSurchargeForTerm(const AmerReinsuranceEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_ENDORSEMENT.SURCHARGEFORTERM", 1.25);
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

double AmerReinsuranceEndorsementRater::rateDiscountByAge(const AmerReinsuranceEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_ENDORSEMENT.DISCOUNTBYAGE", 1.25);
    if (in.container_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsuranceEndorsementRater::rateSurchargeByRoute(const AmerReinsuranceEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_ENDORSEMENT.SURCHARGEBYROUTE", 0.95);
    if (in.priority > 50000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsuranceEndorsementRater::rateCommission(const AmerReinsuranceEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_ENDORSEMENT.COMMISSION", 0.95);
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

double AmerReinsuranceEndorsementRater::rateCommissionByRoute(const AmerReinsuranceEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_ENDORSEMENT.COMMISSIONBYROUTE", 0.85);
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

double AmerReinsuranceEndorsementRater::rateLevyByRoute(const AmerReinsuranceEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_ENDORSEMENT.LEVYBYROUTE", 1.00);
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

double AmerReinsuranceEndorsementRater::rateExcess(const AmerReinsuranceEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_ENDORSEMENT.EXCESS", 0.85);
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

}  // namespace qnm::pricing
