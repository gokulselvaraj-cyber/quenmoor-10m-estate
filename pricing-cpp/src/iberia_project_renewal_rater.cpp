// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_project_renewal_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaProjectRenewalRater::IberiaProjectRenewalRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia project renewal");
    }
}

double IberiaProjectRenewalRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaProjectRenewalRater::baseRate(const IberiaProjectRenewalInput& in) const {
    const double rate = lookup("IBERIA_PROJECT_RENEWAL.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> IberiaProjectRenewalRater::validate(const IberiaProjectRenewalInput& in) const {
    std::vector<std::string> problems;
    if (in.renewal_no.empty()) problems.emplace_back("renewal no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    return problems;
}

double IberiaProjectRenewalRater::rateCommissionByClass(const IberiaProjectRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_RENEWAL.COMMISSIONBYCLASS", 1.25);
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

double IberiaProjectRenewalRater::rateCommissionByAge(const IberiaProjectRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_RENEWAL.COMMISSIONBYAGE", 1.10);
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

double IberiaProjectRenewalRater::rateBrokerageForPeril(const IberiaProjectRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_RENEWAL.BROKERAGEFORPERIL", 1.00);
    if (in.priority > 1000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectRenewalRater::rateLevyByClass(const IberiaProjectRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_RENEWAL.LEVYBYCLASS", 0.85);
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

}  // namespace qnm::pricing
