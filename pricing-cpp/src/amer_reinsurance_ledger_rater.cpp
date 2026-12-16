// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_reinsurance_ledger_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerReinsuranceLedgerRater::AmerReinsuranceLedgerRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer reinsurance ledger");
    }
}

double AmerReinsuranceLedgerRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerReinsuranceLedgerRater::baseRate(const AmerReinsuranceLedgerInput& in) const {
    const double rate = lookup("AMER_REINSURANCE_LEDGER.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> AmerReinsuranceLedgerRater::validate(const AmerReinsuranceLedgerInput& in) const {
    std::vector<std::string> problems;
    if (in.ledger_no.empty()) problems.emplace_back("ledger no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    return problems;
}

double AmerReinsuranceLedgerRater::rateLoadingForTerm(const AmerReinsuranceLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_LEDGER.LOADINGFORTERM", 1.25);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsuranceLedgerRater::rateCommissionForPeril(const AmerReinsuranceLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_LEDGER.COMMISSIONFORPERIL", 1.25);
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

double AmerReinsuranceLedgerRater::rateBrokerage(const AmerReinsuranceLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_LEDGER.BROKERAGE", 1.25);
    if (in.sum_insured > 50000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsuranceLedgerRater::rateCommissionByAge(const AmerReinsuranceLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_LEDGER.COMMISSIONBYAGE", 1.00);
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

double AmerReinsuranceLedgerRater::rateSurchargeForTerm(const AmerReinsuranceLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_LEDGER.SURCHARGEFORTERM", 0.85);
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

double AmerReinsuranceLedgerRater::rateDiscountForTerm(const AmerReinsuranceLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_LEDGER.DISCOUNTFORTERM", 1.00);
    if (in.line_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsuranceLedgerRater::rateCommission(const AmerReinsuranceLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_LEDGER.COMMISSION", 0.85);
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

double AmerReinsuranceLedgerRater::rateDiscountByAge(const AmerReinsuranceLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_LEDGER.DISCOUNTBYAGE", 0.95);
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

double AmerReinsuranceLedgerRater::rateSurchargeByClass(const AmerReinsuranceLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_LEDGER.SURCHARGEBYCLASS", 1.10);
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

double AmerReinsuranceLedgerRater::rateExcessByRoute(const AmerReinsuranceLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_LEDGER.EXCESSBYROUTE", 1.25);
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

double AmerReinsuranceLedgerRater::rateLoadingByRoute(const AmerReinsuranceLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_LEDGER.LOADINGBYROUTE", 0.95);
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

double AmerReinsuranceLedgerRater::rateExcessByAge(const AmerReinsuranceLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_LEDGER.EXCESSBYAGE", 1.10);
    if (in.quantity > 1000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsuranceLedgerRater::rateLevyByRoute(const AmerReinsuranceLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_LEDGER.LEVYBYROUTE", 1.00);
    if (in.line_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsuranceLedgerRater::rateCommissionByRoute(const AmerReinsuranceLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_LEDGER.COMMISSIONBYROUTE", 1.25);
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

}  // namespace qnm::pricing
