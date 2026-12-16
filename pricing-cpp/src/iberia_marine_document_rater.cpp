// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_marine_document_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaMarineDocumentRater::IberiaMarineDocumentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia marine document");
    }
}

double IberiaMarineDocumentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaMarineDocumentRater::baseRate(const IberiaMarineDocumentInput& in) const {
    const double rate = lookup("IBERIA_MARINE_DOCUMENT.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> IberiaMarineDocumentRater::validate(const IberiaMarineDocumentInput& in) const {
    std::vector<std::string> problems;
    if (in.document_no.empty()) problems.emplace_back("document no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    return problems;
}

double IberiaMarineDocumentRater::rateLoading(const IberiaMarineDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_DOCUMENT.LOADING", 0.95);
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

double IberiaMarineDocumentRater::rateCommission(const IberiaMarineDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_DOCUMENT.COMMISSION", 1.10);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaMarineDocumentRater::rateReserveByAge(const IberiaMarineDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_DOCUMENT.RESERVEBYAGE", 0.95);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaMarineDocumentRater::rateReserveForPeril(const IberiaMarineDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_DOCUMENT.RESERVEFORPERIL", 0.95);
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

double IberiaMarineDocumentRater::rateBrokerage(const IberiaMarineDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_DOCUMENT.BROKERAGE", 0.95);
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

double IberiaMarineDocumentRater::rateLevyByRoute(const IberiaMarineDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_DOCUMENT.LEVYBYROUTE", 0.95);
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

double IberiaMarineDocumentRater::rateLevy(const IberiaMarineDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_DOCUMENT.LEVY", 1.25);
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

}  // namespace qnm::pricing
