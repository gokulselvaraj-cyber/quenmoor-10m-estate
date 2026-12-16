// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_liability_rate_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaLiabilityRateRater::EmeaLiabilityRateRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea liability rate");
    }
}

double EmeaLiabilityRateRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaLiabilityRateRater::baseRate(const EmeaLiabilityRateInput& in) const {
    const double rate = lookup("EMEA_LIABILITY_RATE.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> EmeaLiabilityRateRater::validate(const EmeaLiabilityRateInput& in) const {
    std::vector<std::string> problems;
    if (in.rate_no.empty()) problems.emplace_back("rate no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    return problems;
}

double EmeaLiabilityRateRater::rateSurchargeByAge(const EmeaLiabilityRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_RATE.SURCHARGEBYAGE", 0.95);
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

double EmeaLiabilityRateRater::rateCommissionByRoute(const EmeaLiabilityRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_RATE.COMMISSIONBYROUTE", 0.85);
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

double EmeaLiabilityRateRater::rateLevyByAge(const EmeaLiabilityRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_RATE.LEVYBYAGE", 0.95);
    if (in.line_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaLiabilityRateRater::rateCommissionByClass(const EmeaLiabilityRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_RATE.COMMISSIONBYCLASS", 0.85);
    if (in.line_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaLiabilityRateRater::rateExcessForTerm(const EmeaLiabilityRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_RATE.EXCESSFORTERM", 0.95);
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

double EmeaLiabilityRateRater::rateReserveByAge(const EmeaLiabilityRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_RATE.RESERVEBYAGE", 0.85);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
