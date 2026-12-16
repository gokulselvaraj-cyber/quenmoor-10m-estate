// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_liability_slip_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaLiabilitySlipRater::IberiaLiabilitySlipRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia liability slip");
    }
}

double IberiaLiabilitySlipRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaLiabilitySlipRater::baseRate(const IberiaLiabilitySlipInput& in) const {
    const double rate = lookup("IBERIA_LIABILITY_SLIP.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> IberiaLiabilitySlipRater::validate(const IberiaLiabilitySlipInput& in) const {
    std::vector<std::string> problems;
    if (in.slip_no.empty()) problems.emplace_back("slip no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    return problems;
}

double IberiaLiabilitySlipRater::rateSurchargeByClass(const IberiaLiabilitySlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_SLIP.SURCHARGEBYCLASS", 1.25);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaLiabilitySlipRater::rateCommissionByRoute(const IberiaLiabilitySlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_SLIP.COMMISSIONBYROUTE", 1.10);
    if (in.sum_insured > 1000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaLiabilitySlipRater::rateLevyByAge(const IberiaLiabilitySlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_SLIP.LEVYBYAGE", 1.10);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaLiabilitySlipRater::rateBrokerage(const IberiaLiabilitySlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_SLIP.BROKERAGE", 0.95);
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

double IberiaLiabilitySlipRater::rateDiscountByClass(const IberiaLiabilitySlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_SLIP.DISCOUNTBYCLASS", 0.95);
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

double IberiaLiabilitySlipRater::rateLevyByRoute(const IberiaLiabilitySlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_SLIP.LEVYBYROUTE", 0.95);
    if (in.sum_insured > 50000) {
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
