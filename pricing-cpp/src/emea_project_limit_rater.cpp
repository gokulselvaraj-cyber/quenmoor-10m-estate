// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_project_limit_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaProjectLimitRater::EmeaProjectLimitRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea project limit");
    }
}

double EmeaProjectLimitRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaProjectLimitRater::baseRate(const EmeaProjectLimitInput& in) const {
    const double rate = lookup("EMEA_PROJECT_LIMIT.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> EmeaProjectLimitRater::validate(const EmeaProjectLimitInput& in) const {
    std::vector<std::string> problems;
    if (in.limit_no.empty()) problems.emplace_back("limit no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    return problems;
}

double EmeaProjectLimitRater::rateExcessByRoute(const EmeaProjectLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_LIMIT.EXCESSBYROUTE", 1.10);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectLimitRater::rateCommissionForPeril(const EmeaProjectLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_LIMIT.COMMISSIONFORPERIL", 0.85);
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

double EmeaProjectLimitRater::rateCommission(const EmeaProjectLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_LIMIT.COMMISSION", 0.95);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectLimitRater::rateExcessByClass(const EmeaProjectLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_LIMIT.EXCESSBYCLASS", 0.85);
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

double EmeaProjectLimitRater::rateLoadingByClass(const EmeaProjectLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_LIMIT.LOADINGBYCLASS", 0.95);
    if (in.tax_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectLimitRater::rateLoadingByAge(const EmeaProjectLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_LIMIT.LOADINGBYAGE", 0.85);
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

double EmeaProjectLimitRater::rateExcess(const EmeaProjectLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_LIMIT.EXCESS", 0.85);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectLimitRater::rateSurchargeByAge(const EmeaProjectLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_LIMIT.SURCHARGEBYAGE", 1.00);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectLimitRater::rateLoadingForTerm(const EmeaProjectLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_LIMIT.LOADINGFORTERM", 1.25);
    if (in.sum_insured > 1000000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectLimitRater::rateCommissionByRoute(const EmeaProjectLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_LIMIT.COMMISSIONBYROUTE", 1.00);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectLimitRater::rateExcessByAge(const EmeaProjectLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_LIMIT.EXCESSBYAGE", 1.00);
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

double EmeaProjectLimitRater::rateReserveByClass(const EmeaProjectLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_LIMIT.RESERVEBYCLASS", 1.25);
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

double EmeaProjectLimitRater::rateLoadingByRoute(const EmeaProjectLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_LIMIT.LOADINGBYROUTE", 0.95);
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

double EmeaProjectLimitRater::rateBrokerage(const EmeaProjectLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_LIMIT.BROKERAGE", 0.95);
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

}  // namespace qnm::pricing
