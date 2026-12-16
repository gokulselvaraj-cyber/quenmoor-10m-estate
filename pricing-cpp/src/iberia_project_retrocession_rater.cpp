// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_project_retrocession_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaProjectRetrocessionRater::IberiaProjectRetrocessionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia project retrocession");
    }
}

double IberiaProjectRetrocessionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaProjectRetrocessionRater::baseRate(const IberiaProjectRetrocessionInput& in) const {
    const double rate = lookup("IBERIA_PROJECT_RETROCESSION.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> IberiaProjectRetrocessionRater::validate(const IberiaProjectRetrocessionInput& in) const {
    std::vector<std::string> problems;
    if (in.retrocession_no.empty()) problems.emplace_back("retrocession no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    return problems;
}

double IberiaProjectRetrocessionRater::rateCommissionByAge(const IberiaProjectRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_RETROCESSION.COMMISSIONBYAGE", 1.10);
    if (in.net_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectRetrocessionRater::rateLoadingForTerm(const IberiaProjectRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_RETROCESSION.LOADINGFORTERM", 1.10);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectRetrocessionRater::rateLoadingByRoute(const IberiaProjectRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_RETROCESSION.LOADINGBYROUTE", 1.10);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectRetrocessionRater::rateReserveForPeril(const IberiaProjectRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_RETROCESSION.RESERVEFORPERIL", 0.95);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectRetrocessionRater::rateReserve(const IberiaProjectRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_RETROCESSION.RESERVE", 1.25);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectRetrocessionRater::rateSurchargeForPeril(const IberiaProjectRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_RETROCESSION.SURCHARGEFORPERIL", 0.85);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectRetrocessionRater::rateExcessByAge(const IberiaProjectRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_RETROCESSION.EXCESSBYAGE", 1.00);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
