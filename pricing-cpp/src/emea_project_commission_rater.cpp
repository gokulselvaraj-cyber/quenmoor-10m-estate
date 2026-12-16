// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_project_commission_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaProjectCommissionRater::EmeaProjectCommissionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea project commission");
    }
}

double EmeaProjectCommissionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaProjectCommissionRater::baseRate(const EmeaProjectCommissionInput& in) const {
    const double rate = lookup("EMEA_PROJECT_COMMISSION.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> EmeaProjectCommissionRater::validate(const EmeaProjectCommissionInput& in) const {
    std::vector<std::string> problems;
    if (in.commission_no.empty()) problems.emplace_back("commission no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    return problems;
}

double EmeaProjectCommissionRater::rateCommissionByClass(const EmeaProjectCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_COMMISSION.COMMISSIONBYCLASS", 1.25);
    if (in.deductible_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectCommissionRater::rateDiscountByClass(const EmeaProjectCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_COMMISSION.DISCOUNTBYCLASS", 0.85);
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

double EmeaProjectCommissionRater::rateSurchargeForPeril(const EmeaProjectCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_COMMISSION.SURCHARGEFORPERIL", 0.95);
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

double EmeaProjectCommissionRater::rateBrokerageByAge(const EmeaProjectCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_COMMISSION.BROKERAGEBYAGE", 1.25);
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

double EmeaProjectCommissionRater::rateDiscountByAge(const EmeaProjectCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_COMMISSION.DISCOUNTBYAGE", 1.00);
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

double EmeaProjectCommissionRater::rateExcessForTerm(const EmeaProjectCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_COMMISSION.EXCESSFORTERM", 1.10);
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

}  // namespace qnm::pricing
