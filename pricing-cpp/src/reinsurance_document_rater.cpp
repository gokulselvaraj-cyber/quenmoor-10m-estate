// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/reinsurance_document_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ReinsuranceDocumentRater::ReinsuranceDocumentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for reinsurance document");
    }
}

double ReinsuranceDocumentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ReinsuranceDocumentRater::baseRate(const ReinsuranceDocumentInput& in) const {
    const double rate = lookup("REINSURANCE_DOCUMENT.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> ReinsuranceDocumentRater::validate(const ReinsuranceDocumentInput& in) const {
    std::vector<std::string> problems;
    if (in.document_no.empty()) problems.emplace_back("document no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    return problems;
}

double ReinsuranceDocumentRater::rateDiscountByRoute(const ReinsuranceDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_DOCUMENT.DISCOUNTBYROUTE", 0.85);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ReinsuranceDocumentRater::rateCommissionByClass(const ReinsuranceDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_DOCUMENT.COMMISSIONBYCLASS", 0.85);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ReinsuranceDocumentRater::rateExcessByClass(const ReinsuranceDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_DOCUMENT.EXCESSBYCLASS", 1.25);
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

double ReinsuranceDocumentRater::rateCommissionForPeril(const ReinsuranceDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_DOCUMENT.COMMISSIONFORPERIL", 1.00);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ReinsuranceDocumentRater::rateExcessForPeril(const ReinsuranceDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_DOCUMENT.EXCESSFORPERIL", 1.10);
    if (in.reserve_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ReinsuranceDocumentRater::rateExcessForTerm(const ReinsuranceDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_DOCUMENT.EXCESSFORTERM", 1.25);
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

double ReinsuranceDocumentRater::rateBrokerageForPeril(const ReinsuranceDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_DOCUMENT.BROKERAGEFORPERIL", 0.85);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ReinsuranceDocumentRater::rateReserveForPeril(const ReinsuranceDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_DOCUMENT.RESERVEFORPERIL", 1.25);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ReinsuranceDocumentRater::rateDiscountByClass(const ReinsuranceDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_DOCUMENT.DISCOUNTBYCLASS", 0.85);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
