// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_liability_hold_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaLiabilityHoldRater::IberiaLiabilityHoldRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia liability hold");
    }
}

double IberiaLiabilityHoldRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaLiabilityHoldRater::baseRate(const IberiaLiabilityHoldInput& in) const {
    const double rate = lookup("IBERIA_LIABILITY_HOLD.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> IberiaLiabilityHoldRater::validate(const IberiaLiabilityHoldInput& in) const {
    std::vector<std::string> problems;
    if (in.hold_no.empty()) problems.emplace_back("hold no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    return problems;
}

double IberiaLiabilityHoldRater::rateSurcharge(const IberiaLiabilityHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_HOLD.SURCHARGE", 0.85);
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

double IberiaLiabilityHoldRater::rateCommissionByClass(const IberiaLiabilityHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_HOLD.COMMISSIONBYCLASS", 0.95);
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

double IberiaLiabilityHoldRater::rateSurchargeForTerm(const IberiaLiabilityHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_HOLD.SURCHARGEFORTERM", 0.85);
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

double IberiaLiabilityHoldRater::rateLevyByRoute(const IberiaLiabilityHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_HOLD.LEVYBYROUTE", 0.85);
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

double IberiaLiabilityHoldRater::rateLevyForTerm(const IberiaLiabilityHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_HOLD.LEVYFORTERM", 1.10);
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

double IberiaLiabilityHoldRater::rateCommission(const IberiaLiabilityHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_HOLD.COMMISSION", 0.85);
    if (in.gross_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaLiabilityHoldRater::rateExcessByClass(const IberiaLiabilityHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_HOLD.EXCESSBYCLASS", 1.00);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaLiabilityHoldRater::rateLoadingByAge(const IberiaLiabilityHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_HOLD.LOADINGBYAGE", 1.10);
    if (in.net_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaLiabilityHoldRater::rateBrokerageForTerm(const IberiaLiabilityHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_HOLD.BROKERAGEFORTERM", 1.10);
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

double IberiaLiabilityHoldRater::rateBrokerage(const IberiaLiabilityHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_HOLD.BROKERAGE", 0.85);
    if (in.net_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaLiabilityHoldRater::rateDiscountByRoute(const IberiaLiabilityHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_HOLD.DISCOUNTBYROUTE", 1.00);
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

double IberiaLiabilityHoldRater::rateBrokerageForPeril(const IberiaLiabilityHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_HOLD.BROKERAGEFORPERIL", 0.85);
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

double IberiaLiabilityHoldRater::rateLevyForPeril(const IberiaLiabilityHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_HOLD.LEVYFORPERIL", 1.10);
    if (in.net_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
