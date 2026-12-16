// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_cargo_deductible_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaCargoDeductibleRater::IberiaCargoDeductibleRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia cargo deductible");
    }
}

double IberiaCargoDeductibleRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaCargoDeductibleRater::baseRate(const IberiaCargoDeductibleInput& in) const {
    const double rate = lookup("IBERIA_CARGO_DEDUCTIBLE.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> IberiaCargoDeductibleRater::validate(const IberiaCargoDeductibleInput& in) const {
    std::vector<std::string> problems;
    if (in.deductible_no.empty()) problems.emplace_back("deductible no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    return problems;
}

double IberiaCargoDeductibleRater::rateCommissionByRoute(const IberiaCargoDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_DEDUCTIBLE.COMMISSIONBYROUTE", 0.95);
    if (in.tax_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoDeductibleRater::rateBrokerageByAge(const IberiaCargoDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_DEDUCTIBLE.BROKERAGEBYAGE", 1.00);
    if (in.quantity > 25000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoDeductibleRater::rateCommissionForTerm(const IberiaCargoDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_DEDUCTIBLE.COMMISSIONFORTERM", 0.95);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoDeductibleRater::rateLevyByClass(const IberiaCargoDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_DEDUCTIBLE.LEVYBYCLASS", 1.25);
    if (in.quantity > 1000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoDeductibleRater::rateReserveForTerm(const IberiaCargoDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_DEDUCTIBLE.RESERVEFORTERM", 0.85);
    if (in.quantity > 25000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoDeductibleRater::rateExcessByRoute(const IberiaCargoDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_DEDUCTIBLE.EXCESSBYROUTE", 1.00);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoDeductibleRater::rateLevyForTerm(const IberiaCargoDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_DEDUCTIBLE.LEVYFORTERM", 0.95);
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

double IberiaCargoDeductibleRater::rateBrokerageByRoute(const IberiaCargoDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_DEDUCTIBLE.BROKERAGEBYROUTE", 0.95);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoDeductibleRater::rateCommissionByClass(const IberiaCargoDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_DEDUCTIBLE.COMMISSIONBYCLASS", 1.25);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoDeductibleRater::rateDiscountForTerm(const IberiaCargoDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_DEDUCTIBLE.DISCOUNTFORTERM", 0.85);
    if (in.tax_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoDeductibleRater::rateExcessForTerm(const IberiaCargoDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_DEDUCTIBLE.EXCESSFORTERM", 0.85);
    if (in.quantity > 25000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
