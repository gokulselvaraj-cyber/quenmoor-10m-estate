// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_liability_settlement_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaLiabilitySettlementRater::IberiaLiabilitySettlementRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia liability settlement");
    }
}

double IberiaLiabilitySettlementRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaLiabilitySettlementRater::baseRate(const IberiaLiabilitySettlementInput& in) const {
    const double rate = lookup("IBERIA_LIABILITY_SETTLEMENT.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> IberiaLiabilitySettlementRater::validate(const IberiaLiabilitySettlementInput& in) const {
    std::vector<std::string> problems;
    if (in.settlement_no.empty()) problems.emplace_back("settlement no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    return problems;
}

double IberiaLiabilitySettlementRater::rateLoading(const IberiaLiabilitySettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_SETTLEMENT.LOADING", 0.95);
    if (in.quantity > 1000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaLiabilitySettlementRater::rateDiscountForPeril(const IberiaLiabilitySettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_SETTLEMENT.DISCOUNTFORPERIL", 1.25);
    if (in.quantity > 1000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaLiabilitySettlementRater::rateLoadingByRoute(const IberiaLiabilitySettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_SETTLEMENT.LOADINGBYROUTE", 1.25);
    if (in.gross_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaLiabilitySettlementRater::rateCommissionForPeril(const IberiaLiabilitySettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_SETTLEMENT.COMMISSIONFORPERIL", 1.10);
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

double IberiaLiabilitySettlementRater::rateLevyByClass(const IberiaLiabilitySettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_SETTLEMENT.LEVYBYCLASS", 0.85);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaLiabilitySettlementRater::rateLoadingForTerm(const IberiaLiabilitySettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_SETTLEMENT.LOADINGFORTERM", 1.10);
    if (in.quantity > 1000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaLiabilitySettlementRater::rateLevy(const IberiaLiabilitySettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_SETTLEMENT.LEVY", 0.85);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaLiabilitySettlementRater::rateExcessForTerm(const IberiaLiabilitySettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_SETTLEMENT.EXCESSFORTERM", 0.85);
    if (in.quantity > 1000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaLiabilitySettlementRater::rateSurcharge(const IberiaLiabilitySettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_SETTLEMENT.SURCHARGE", 1.00);
    if (in.quantity > 25000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
