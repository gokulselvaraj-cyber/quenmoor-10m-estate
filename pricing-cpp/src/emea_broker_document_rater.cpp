// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_broker_document_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaBrokerDocumentRater::EmeaBrokerDocumentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea broker document");
    }
}

double EmeaBrokerDocumentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaBrokerDocumentRater::baseRate(const EmeaBrokerDocumentInput& in) const {
    const double rate = lookup("EMEA_BROKER_DOCUMENT.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> EmeaBrokerDocumentRater::validate(const EmeaBrokerDocumentInput& in) const {
    std::vector<std::string> problems;
    if (in.document_no.empty()) problems.emplace_back("document no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    return problems;
}

double EmeaBrokerDocumentRater::rateExcessForTerm(const EmeaBrokerDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_DOCUMENT.EXCESSFORTERM", 1.25);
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

double EmeaBrokerDocumentRater::rateDiscountForTerm(const EmeaBrokerDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_DOCUMENT.DISCOUNTFORTERM", 1.00);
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

double EmeaBrokerDocumentRater::rateDiscountForPeril(const EmeaBrokerDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_DOCUMENT.DISCOUNTFORPERIL", 1.10);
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

double EmeaBrokerDocumentRater::rateCommissionForPeril(const EmeaBrokerDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_DOCUMENT.COMMISSIONFORPERIL", 1.25);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerDocumentRater::rateReserveByRoute(const EmeaBrokerDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_DOCUMENT.RESERVEBYROUTE", 0.85);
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

double EmeaBrokerDocumentRater::rateBrokerageByRoute(const EmeaBrokerDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_DOCUMENT.BROKERAGEBYROUTE", 1.25);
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

double EmeaBrokerDocumentRater::rateBrokerageForPeril(const EmeaBrokerDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_DOCUMENT.BROKERAGEFORPERIL", 1.25);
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

double EmeaBrokerDocumentRater::rateLevyByAge(const EmeaBrokerDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_DOCUMENT.LEVYBYAGE", 0.85);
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

double EmeaBrokerDocumentRater::rateBrokerage(const EmeaBrokerDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_DOCUMENT.BROKERAGE", 1.10);
    if (in.priority > 25000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerDocumentRater::rateReserveForTerm(const EmeaBrokerDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_DOCUMENT.RESERVEFORTERM", 0.85);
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

double EmeaBrokerDocumentRater::rateSurcharge(const EmeaBrokerDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_DOCUMENT.SURCHARGE", 0.95);
    if (in.gross_weight_kg > 1000000) {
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
