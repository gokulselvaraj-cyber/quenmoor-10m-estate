// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_hull_slip_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaHullSlipRater::IberiaHullSlipRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia hull slip");
    }
}

double IberiaHullSlipRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaHullSlipRater::baseRate(const IberiaHullSlipInput& in) const {
    const double rate = lookup("IBERIA_HULL_SLIP.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> IberiaHullSlipRater::validate(const IberiaHullSlipInput& in) const {
    std::vector<std::string> problems;
    if (in.slip_no.empty()) problems.emplace_back("slip no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    return problems;
}

double IberiaHullSlipRater::rateExcessByAge(const IberiaHullSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_SLIP.EXCESSBYAGE", 0.95);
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

double IberiaHullSlipRater::rateCommission(const IberiaHullSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_SLIP.COMMISSION", 1.10);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaHullSlipRater::rateLevyByAge(const IberiaHullSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_SLIP.LEVYBYAGE", 1.00);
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

double IberiaHullSlipRater::rateCommissionForTerm(const IberiaHullSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_SLIP.COMMISSIONFORTERM", 0.95);
    if (in.deductible_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaHullSlipRater::rateDiscountByClass(const IberiaHullSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_SLIP.DISCOUNTBYCLASS", 0.95);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaHullSlipRater::rateBrokerageByAge(const IberiaHullSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_SLIP.BROKERAGEBYAGE", 0.85);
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

double IberiaHullSlipRater::rateLoadingByClass(const IberiaHullSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_SLIP.LOADINGBYCLASS", 0.95);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaHullSlipRater::rateCommissionForPeril(const IberiaHullSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_SLIP.COMMISSIONFORPERIL", 0.95);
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

double IberiaHullSlipRater::rateExcessForPeril(const IberiaHullSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_SLIP.EXCESSFORPERIL", 1.25);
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

double IberiaHullSlipRater::rateCommissionByClass(const IberiaHullSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_SLIP.COMMISSIONBYCLASS", 0.85);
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

double IberiaHullSlipRater::rateBrokerageByClass(const IberiaHullSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_SLIP.BROKERAGEBYCLASS", 1.00);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaHullSlipRater::rateExcessByClass(const IberiaHullSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_SLIP.EXCESSBYCLASS", 0.85);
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

}  // namespace qnm::pricing
