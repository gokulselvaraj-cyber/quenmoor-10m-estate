// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_project_instalment_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicProjectInstalmentRater::NordicProjectInstalmentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic project instalment");
    }
}

double NordicProjectInstalmentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicProjectInstalmentRater::baseRate(const NordicProjectInstalmentInput& in) const {
    const double rate = lookup("NORDIC_PROJECT_INSTALMENT.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> NordicProjectInstalmentRater::validate(const NordicProjectInstalmentInput& in) const {
    std::vector<std::string> problems;
    if (in.instalment_no.empty()) problems.emplace_back("instalment no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    return problems;
}

double NordicProjectInstalmentRater::rateLoadingByAge(const NordicProjectInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_INSTALMENT.LOADINGBYAGE", 0.95);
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

double NordicProjectInstalmentRater::rateBrokerageByAge(const NordicProjectInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_INSTALMENT.BROKERAGEBYAGE", 0.95);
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

double NordicProjectInstalmentRater::rateExcessForTerm(const NordicProjectInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_INSTALMENT.EXCESSFORTERM", 1.00);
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

double NordicProjectInstalmentRater::rateLoadingForPeril(const NordicProjectInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_INSTALMENT.LOADINGFORPERIL", 0.95);
    if (in.rate_pct > 1000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectInstalmentRater::rateCommission(const NordicProjectInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_INSTALMENT.COMMISSION", 0.95);
    if (in.line_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectInstalmentRater::rateSurchargeByClass(const NordicProjectInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_INSTALMENT.SURCHARGEBYCLASS", 1.10);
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

double NordicProjectInstalmentRater::rateBrokerageForPeril(const NordicProjectInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_INSTALMENT.BROKERAGEFORPERIL", 1.10);
    if (in.gross_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
