// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_project_slip_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerProjectSlipRater::AmerProjectSlipRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer project slip");
    }
}

double AmerProjectSlipRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerProjectSlipRater::baseRate(const AmerProjectSlipInput& in) const {
    const double rate = lookup("AMER_PROJECT_SLIP.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> AmerProjectSlipRater::validate(const AmerProjectSlipInput& in) const {
    std::vector<std::string> problems;
    if (in.slip_no.empty()) problems.emplace_back("slip no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    return problems;
}

double AmerProjectSlipRater::rateLevyByAge(const AmerProjectSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_SLIP.LEVYBYAGE", 1.10);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectSlipRater::rateCommission(const AmerProjectSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_SLIP.COMMISSION", 1.10);
    if (in.line_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectSlipRater::rateLoadingForTerm(const AmerProjectSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_SLIP.LOADINGFORTERM", 1.25);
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

double AmerProjectSlipRater::rateLevyForTerm(const AmerProjectSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_SLIP.LEVYFORTERM", 0.95);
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

double AmerProjectSlipRater::rateSurcharge(const AmerProjectSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_SLIP.SURCHARGE", 1.10);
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

double AmerProjectSlipRater::rateBrokerageByAge(const AmerProjectSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_SLIP.BROKERAGEBYAGE", 1.10);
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

double AmerProjectSlipRater::rateDiscountForTerm(const AmerProjectSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_SLIP.DISCOUNTFORTERM", 1.25);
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

double AmerProjectSlipRater::rateExcessForPeril(const AmerProjectSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_SLIP.EXCESSFORPERIL", 1.25);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectSlipRater::rateExcessForTerm(const AmerProjectSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_SLIP.EXCESSFORTERM", 1.10);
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

double AmerProjectSlipRater::rateLevy(const AmerProjectSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_SLIP.LEVY", 1.00);
    if (in.priority > 1000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectSlipRater::rateSurchargeForPeril(const AmerProjectSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_SLIP.SURCHARGEFORPERIL", 1.10);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectSlipRater::rateSurchargeByClass(const AmerProjectSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_SLIP.SURCHARGEBYCLASS", 0.85);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectSlipRater::rateLevyByClass(const AmerProjectSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_SLIP.LEVYBYCLASS", 1.00);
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

}  // namespace qnm::pricing
