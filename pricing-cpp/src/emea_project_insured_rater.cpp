// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_project_insured_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaProjectInsuredRater::EmeaProjectInsuredRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea project insured");
    }
}

double EmeaProjectInsuredRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaProjectInsuredRater::baseRate(const EmeaProjectInsuredInput& in) const {
    const double rate = lookup("EMEA_PROJECT_INSURED.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> EmeaProjectInsuredRater::validate(const EmeaProjectInsuredInput& in) const {
    std::vector<std::string> problems;
    if (in.insured_no.empty()) problems.emplace_back("insured no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    return problems;
}

double EmeaProjectInsuredRater::rateLevy(const EmeaProjectInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_INSURED.LEVY", 1.25);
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

double EmeaProjectInsuredRater::rateLoadingByClass(const EmeaProjectInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_INSURED.LOADINGBYCLASS", 1.25);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectInsuredRater::rateExcess(const EmeaProjectInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_INSURED.EXCESS", 1.10);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectInsuredRater::rateExcessByRoute(const EmeaProjectInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_INSURED.EXCESSBYROUTE", 1.00);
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

double EmeaProjectInsuredRater::rateReserveForTerm(const EmeaProjectInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_INSURED.RESERVEFORTERM", 1.10);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectInsuredRater::rateCommissionByRoute(const EmeaProjectInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_INSURED.COMMISSIONBYROUTE", 1.00);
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

double EmeaProjectInsuredRater::rateSurchargeByRoute(const EmeaProjectInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_INSURED.SURCHARGEBYROUTE", 0.85);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectInsuredRater::rateCommissionByClass(const EmeaProjectInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_INSURED.COMMISSIONBYCLASS", 1.25);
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

double EmeaProjectInsuredRater::rateExcessByClass(const EmeaProjectInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_INSURED.EXCESSBYCLASS", 1.10);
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

double EmeaProjectInsuredRater::rateCommissionByAge(const EmeaProjectInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_INSURED.COMMISSIONBYAGE", 0.95);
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

double EmeaProjectInsuredRater::rateSurchargeByAge(const EmeaProjectInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_INSURED.SURCHARGEBYAGE", 1.10);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectInsuredRater::rateDiscountForTerm(const EmeaProjectInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_INSURED.DISCOUNTFORTERM", 1.00);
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

double EmeaProjectInsuredRater::rateCommissionForTerm(const EmeaProjectInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_INSURED.COMMISSIONFORTERM", 0.95);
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

}  // namespace qnm::pricing
