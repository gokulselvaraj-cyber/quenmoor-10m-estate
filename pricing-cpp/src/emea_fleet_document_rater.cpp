// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_fleet_document_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaFleetDocumentRater::EmeaFleetDocumentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea fleet document");
    }
}

double EmeaFleetDocumentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaFleetDocumentRater::baseRate(const EmeaFleetDocumentInput& in) const {
    const double rate = lookup("EMEA_FLEET_DOCUMENT.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> EmeaFleetDocumentRater::validate(const EmeaFleetDocumentInput& in) const {
    std::vector<std::string> problems;
    if (in.document_no.empty()) problems.emplace_back("document no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    return problems;
}

double EmeaFleetDocumentRater::rateCommissionByRoute(const EmeaFleetDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_DOCUMENT.COMMISSIONBYROUTE", 0.95);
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

double EmeaFleetDocumentRater::rateLevyForTerm(const EmeaFleetDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_DOCUMENT.LEVYFORTERM", 0.85);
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

double EmeaFleetDocumentRater::rateExcessByClass(const EmeaFleetDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_DOCUMENT.EXCESSBYCLASS", 1.10);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaFleetDocumentRater::rateLoading(const EmeaFleetDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_DOCUMENT.LOADING", 1.00);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaFleetDocumentRater::rateReserveByAge(const EmeaFleetDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_DOCUMENT.RESERVEBYAGE", 1.00);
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

double EmeaFleetDocumentRater::rateExcessByAge(const EmeaFleetDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_DOCUMENT.EXCESSBYAGE", 0.95);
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

}  // namespace qnm::pricing
