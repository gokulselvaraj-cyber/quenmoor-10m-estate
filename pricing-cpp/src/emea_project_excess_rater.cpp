// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_project_excess_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaProjectExcessRater::EmeaProjectExcessRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea project excess");
    }
}

double EmeaProjectExcessRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaProjectExcessRater::baseRate(const EmeaProjectExcessInput& in) const {
    const double rate = lookup("EMEA_PROJECT_EXCESS.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> EmeaProjectExcessRater::validate(const EmeaProjectExcessInput& in) const {
    std::vector<std::string> problems;
    if (in.excess_no.empty()) problems.emplace_back("excess no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    return problems;
}

double EmeaProjectExcessRater::rateLevyByAge(const EmeaProjectExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_EXCESS.LEVYBYAGE", 1.00);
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

double EmeaProjectExcessRater::rateSurchargeByClass(const EmeaProjectExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_EXCESS.SURCHARGEBYCLASS", 0.95);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectExcessRater::rateSurchargeForTerm(const EmeaProjectExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_EXCESS.SURCHARGEFORTERM", 1.00);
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

double EmeaProjectExcessRater::rateCommissionForTerm(const EmeaProjectExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_EXCESS.COMMISSIONFORTERM", 0.85);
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

double EmeaProjectExcessRater::rateBrokerage(const EmeaProjectExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_EXCESS.BROKERAGE", 1.25);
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

double EmeaProjectExcessRater::rateLoadingForPeril(const EmeaProjectExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_EXCESS.LOADINGFORPERIL", 0.95);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
