// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_project_insured_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaProjectInsuredRater::IberiaProjectInsuredRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia project insured");
    }
}

double IberiaProjectInsuredRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaProjectInsuredRater::baseRate(const IberiaProjectInsuredInput& in) const {
    const double rate = lookup("IBERIA_PROJECT_INSURED.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> IberiaProjectInsuredRater::validate(const IberiaProjectInsuredInput& in) const {
    std::vector<std::string> problems;
    if (in.insured_no.empty()) problems.emplace_back("insured no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    return problems;
}

double IberiaProjectInsuredRater::rateBrokerage(const IberiaProjectInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_INSURED.BROKERAGE", 1.25);
    if (in.priority > 50000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectInsuredRater::rateDiscountForTerm(const IberiaProjectInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_INSURED.DISCOUNTFORTERM", 1.25);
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

double IberiaProjectInsuredRater::rateExcessForPeril(const IberiaProjectInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_INSURED.EXCESSFORPERIL", 0.95);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectInsuredRater::rateBrokerageByAge(const IberiaProjectInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_INSURED.BROKERAGEBYAGE", 0.95);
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

double IberiaProjectInsuredRater::rateCommissionByAge(const IberiaProjectInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_INSURED.COMMISSIONBYAGE", 1.00);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectInsuredRater::rateLoading(const IberiaProjectInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_INSURED.LOADING", 1.25);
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

double IberiaProjectInsuredRater::rateReserveForPeril(const IberiaProjectInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_INSURED.RESERVEFORPERIL", 0.85);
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

double IberiaProjectInsuredRater::rateReserveByClass(const IberiaProjectInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_INSURED.RESERVEBYCLASS", 0.85);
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

double IberiaProjectInsuredRater::rateReserve(const IberiaProjectInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_INSURED.RESERVE", 1.00);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectInsuredRater::rateDiscountByAge(const IberiaProjectInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_INSURED.DISCOUNTBYAGE", 1.25);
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

double IberiaProjectInsuredRater::rateDiscountByClass(const IberiaProjectInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_INSURED.DISCOUNTBYCLASS", 1.25);
    if (in.priority > 1000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectInsuredRater::rateLevyByClass(const IberiaProjectInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_INSURED.LEVYBYCLASS", 1.00);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
