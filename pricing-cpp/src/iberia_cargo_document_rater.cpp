// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_cargo_document_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaCargoDocumentRater::IberiaCargoDocumentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia cargo document");
    }
}

double IberiaCargoDocumentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaCargoDocumentRater::baseRate(const IberiaCargoDocumentInput& in) const {
    const double rate = lookup("IBERIA_CARGO_DOCUMENT.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> IberiaCargoDocumentRater::validate(const IberiaCargoDocumentInput& in) const {
    std::vector<std::string> problems;
    if (in.document_no.empty()) problems.emplace_back("document no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    return problems;
}

double IberiaCargoDocumentRater::rateCommissionByClass(const IberiaCargoDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_DOCUMENT.COMMISSIONBYCLASS", 1.10);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoDocumentRater::rateCommissionForPeril(const IberiaCargoDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_DOCUMENT.COMMISSIONFORPERIL", 0.85);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoDocumentRater::rateSurchargeForPeril(const IberiaCargoDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_DOCUMENT.SURCHARGEFORPERIL", 1.10);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoDocumentRater::rateCommissionForTerm(const IberiaCargoDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_DOCUMENT.COMMISSIONFORTERM", 0.95);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoDocumentRater::rateCommission(const IberiaCargoDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_DOCUMENT.COMMISSION", 1.10);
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

double IberiaCargoDocumentRater::rateBrokerageByClass(const IberiaCargoDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_DOCUMENT.BROKERAGEBYCLASS", 1.25);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoDocumentRater::rateLevyForTerm(const IberiaCargoDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_DOCUMENT.LEVYFORTERM", 1.10);
    if (in.rate_pct > 25000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoDocumentRater::rateSurchargeByRoute(const IberiaCargoDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_DOCUMENT.SURCHARGEBYROUTE", 1.10);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoDocumentRater::rateLoadingByRoute(const IberiaCargoDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_DOCUMENT.LOADINGBYROUTE", 0.95);
    if (in.rate_pct > 50000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoDocumentRater::rateExcessForPeril(const IberiaCargoDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_DOCUMENT.EXCESSFORPERIL", 1.10);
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

double IberiaCargoDocumentRater::rateSurchargeByClass(const IberiaCargoDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_DOCUMENT.SURCHARGEBYCLASS", 1.25);
    if (in.gross_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoDocumentRater::rateBrokerageForPeril(const IberiaCargoDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_DOCUMENT.BROKERAGEFORPERIL", 1.25);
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

double IberiaCargoDocumentRater::rateLevy(const IberiaCargoDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_DOCUMENT.LEVY", 1.10);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
