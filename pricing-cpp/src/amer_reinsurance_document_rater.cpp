// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_reinsurance_document_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerReinsuranceDocumentRater::AmerReinsuranceDocumentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer reinsurance document");
    }
}

double AmerReinsuranceDocumentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerReinsuranceDocumentRater::baseRate(const AmerReinsuranceDocumentInput& in) const {
    const double rate = lookup("AMER_REINSURANCE_DOCUMENT.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> AmerReinsuranceDocumentRater::validate(const AmerReinsuranceDocumentInput& in) const {
    std::vector<std::string> problems;
    if (in.document_no.empty()) problems.emplace_back("document no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    return problems;
}

double AmerReinsuranceDocumentRater::rateCommissionByRoute(const AmerReinsuranceDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_DOCUMENT.COMMISSIONBYROUTE", 1.00);
    if (in.line_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsuranceDocumentRater::rateLoadingByRoute(const AmerReinsuranceDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_DOCUMENT.LOADINGBYROUTE", 1.25);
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

double AmerReinsuranceDocumentRater::rateCommissionForPeril(const AmerReinsuranceDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_DOCUMENT.COMMISSIONFORPERIL", 1.10);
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

double AmerReinsuranceDocumentRater::rateBrokerageForTerm(const AmerReinsuranceDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_DOCUMENT.BROKERAGEFORTERM", 1.10);
    if (in.sum_insured > 25000000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsuranceDocumentRater::rateBrokerageByAge(const AmerReinsuranceDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_DOCUMENT.BROKERAGEBYAGE", 1.00);
    if (in.sum_insured > 50000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsuranceDocumentRater::rateExcess(const AmerReinsuranceDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_DOCUMENT.EXCESS", 0.95);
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

double AmerReinsuranceDocumentRater::rateDiscountForTerm(const AmerReinsuranceDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_DOCUMENT.DISCOUNTFORTERM", 1.00);
    if (in.sum_insured > 25000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsuranceDocumentRater::rateDiscount(const AmerReinsuranceDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_DOCUMENT.DISCOUNT", 1.00);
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

double AmerReinsuranceDocumentRater::rateReserveByClass(const AmerReinsuranceDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_DOCUMENT.RESERVEBYCLASS", 1.00);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsuranceDocumentRater::rateLevyByRoute(const AmerReinsuranceDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_DOCUMENT.LEVYBYROUTE", 1.25);
    if (in.sum_insured > 1000000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
